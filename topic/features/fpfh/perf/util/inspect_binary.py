"""用交叉 nm/objdump 检查并导出最终 ELF 中的 FPFH 加权入口。

输入为编译模式和测试或性能程序路径。make verify 核对本地入口，
make perf-asm 还将生产分流和热点写入对应模式的反汇编日志。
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
    names = symbol_names(args.nm, args.binary, '--defined-only')
    entry = select(names, 'weightPointSPFHSignatureE', required=True)
    standard = select(names, 'weightPointSPFHSignatureStandardE', required=args.mode == 'rvv')
    dynamic = symbol_names(args.nm, args.binary, '-D')
    if entry in dynamic or standard in dynamic:
        raise ValueError('the public entry and Standard must link to the local production object')
    print(f'{args.mode}: local weightPointSPFHSignature in {args.binary}')
    if not args.objdump:
        return

    helper = select(names, 'weightFPFHSignature33RVV', required=False)
    entry_asm = disassemble_function(args.objdump, args.binary, entry)
    print(entry_asm)
    if standard:
        print(disassemble_function(args.objdump, args.binary, standard))
    if args.mode == 'rvv':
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
    parser.add_argument('--mode', choices=('compiler-auto-vec', 'rvv'), required=True)
    parser.add_argument('binary')
    args = parser.parse_args()
    try:
        inspect(args)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f'{error}\n')


if __name__ == '__main__':
    main()
