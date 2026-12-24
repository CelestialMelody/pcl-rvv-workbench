"""由 make perf-asm TOPIC=common/rvv-math/exp 验证并输出最终 ELF 中的热函数。"""
import argparse
from pathlib import Path
import re
import sys

from methods import BENCHMARKS, KERNELS, METHODS, REGISTER, methods_for

ROOT = Path(__file__).resolve().parents[6]
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.disassembly import disassemble, has_function


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('objdump')
    parser.add_argument('benchmark', choices=BENCHMARKS)
    parser.add_argument('mode', choices=('compiler-auto-vec', 'rvv'))
    parser.add_argument('elf')
    args = parser.parse_args()
    selected = methods_for(args.benchmark)
    methods = selected[:1] if args.mode == METHODS[0] else selected[1:]
    for method in methods:
        suffix, exp_fmas = KERNELS[method]
        symbol = f'{BENCHMARKS[0]}_{suffix}'
        asm = disassemble(args.objdump, args.elf, symbol)
        print(asm, end='')
        if not has_function(asm, symbol):
            parser.exit(1, f'missing linked function {symbol}\n')
        if method == METHODS[0]:
            if '<expf@plt>' not in asm:
                parser.exit(1, f'{symbol}: expected float expf call\n')
            continue
        required = ['vsetvli', 'vle32.v', 'vse32.v', 'vsll.vi', 'vfcvt.x.f.v', 'vfmul.vv']
        required += ['e32,m2', 'vfmerge.vfm']
        if method == REGISTER:
            required.extend(['vfirst.m', 'vmsof.m', '<expf@plt>'])
        elif method != 'rvv-clamp':
            required.append('vcpop.m')
        if method in ('rvv-tail', REGISTER):
            required.append('vfadd.vf')
        if any(op not in asm for op in required):
            parser.exit(1, f'{symbol}: expected inlined strip-mined RVV path\n')
        if len(re.findall(r'\bvfnm(?:sub|acc)\.vf', asm)) != 2:
            parser.exit(1, f'{symbol}: expected two fused reductions\n')
        expected = exp_fmas
        fused = len(re.findall(r'\bvfm(?:acc|add)\.v[vf]\b', asm))
        if fused != expected:
            parser.exit(1, f'{symbol}: expected {expected} vector FMAs, found {fused}\n')


if __name__ == '__main__':
    main()

# 文件说明见 doc/mirror/topic/common/rvv-math/exp/perf/util/inspect_binary.py.md。
