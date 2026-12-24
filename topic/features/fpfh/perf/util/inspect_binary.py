"""用交叉 nm/objdump 检查并导出最终 ELF 中的 FPFH 加权入口。

输入为编译模式和测试或性能程序路径。make verify 核对用例读入的模板定义和未定义引用，
make perf-asm 还将生产分流和热点写入对应模式的反汇编日志。
文件说明见 doc/mirror/topic/features/fpfh/perf/util/inspect_binary.py.md。
"""

import argparse
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[5]
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def select(names, key, *, required):
    matches = [name for name in names if key in name and name.startswith('_Z') and '.' not in name]
    if len(matches) == 1:
        return matches[0]
    if required or matches:
        raise ValueError(f'expected one local symbol for {key}, found {len(matches)}')
    return None


def inspect(args):
    if args.test_headers:
        # 普通入口可能内联，测试可执行文件无需保留独立调用边界。
        expected = {str(args.test_headers / 'pcl/features' / h) for h in ('fpfh.h', 'impl/fpfh.hpp')}
        if not args.dependency:
            raise ValueError('missing test dependencies')
        for dep in args.dependency:
            if not expected.issubset(dep.read_text().split()):
                raise ValueError(f'{dep}: missing selected FPFH headers')
        imports = symbol_names(args.nm, args.binary, '-D', '--undefined-only')
        if any('weightPointSPFHSignature' in name or 'weightFPFH' in name for name in imports):
            raise ValueError('test imports FPFH weighting from a shared library')
        print(f'{args.mode}: weighting compiled from {args.test_headers}')
        return

    names = symbol_names(args.nm, args.binary, '--defined-only')
    entry = select(names, 'weightPointSPFHSignatureE', required=True)
    standard = select(names, 'weightPointSPFHSignatureStandardE', required=args.mode == 'rvv')
    dynamic = symbol_names(args.nm, args.binary, '-D')
    if entry in dynamic or standard in dynamic:
        raise ValueError('expected local weighting entries in the benchmark')
    print(f'{args.mode}: local weightPointSPFHSignature in {args.binary}')
    if not args.objdump:
        return

    helper = select(names, 'weightFPFHSignature33RVV', required=False)
    entry_asm = disassemble_function(args.objdump, args.binary, entry)
    print(entry_asm)
    if standard:
        print(disassemble_function(args.objdump, args.binary, standard))
    if args.mode == 'rvv':
        if args.unified_bins:
            if helper:
                raise ValueError('unexpected fixed-bin weighting helper')
            variable_asm = entry_asm
            for key in ('weightFPFHSignatureVariableRVV', 'accumulateFPFHSegmentRVV',
                        'normalizeFPFHSegmentRVV', 'weightFPFHSegmentRVV'):
                emitted = select(names, key, required=False)
                if emitted:
                    helper_asm = disassemble_function(args.objdump, args.binary, emitted)
                    print(helper_asm)
                    variable_asm += helper_asm
            reductions = ('vfwadd.wv', 'vfredosum.vs') if args.lane_sums else ('vfwredosum.vs',)
            expected = ('vlse32.v', 'vfmul.vf', 'vfadd.vv',
                        'vfwcvt.f.f.v', 'vfncvt.f.f.w', 'vse32.v', *reductions)
            missing = [op for op in expected if not re.search(rf'\b{re.escape(op)}\s', variable_asm)]
            if missing:
                raise ValueError(f'variable-bin path is missing instructions: {", ".join(missing)}')
        else:
            hot = entry_asm
            if helper and helper in entry_asm:
                helper_asm = disassemble_function(args.objdump, args.binary, helper)
                print(helper_asm)
                hot += helper_asm
            expected = ('vlse32.v', 'vfmacc.vf', 'vfmul.vf', 'vse32.v')
            missing = [op for op in expected if not re.search(rf'\b{re.escape(op)}\s', hot)]
            if missing:
                raise ValueError(f'RVV path is missing expected instructions: {", ".join(missing)}')
    elif helper:
        raise ValueError('explicit RVV helper is present in the compiler-auto-vec binary')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--nm', required=True)
    parser.add_argument('--objdump')
    parser.add_argument('--test-headers', type=Path)
    parser.add_argument('--dependency', action='append', type=Path)
    parser.add_argument('--mode', choices=('compiler-auto-vec', 'rvv'), required=True)
    parser.add_argument('--unified-bins', action='store_true')
    parser.add_argument('--lane-sums', action='store_true')
    parser.add_argument('binary')
    args = parser.parse_args()
    try:
        inspect(args)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f'{error}\n')


if __name__ == '__main__':
    main()
