"""由 make perf-asm TOPIC=common/rvv-math/atan2 验证并输出最终 ELF 中的热函数。"""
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
        suffix, atan2_fmas = KERNELS[method]
        symbol = f'{BENCHMARKS[0]}_{suffix}'
        asm = disassemble(args.objdump, args.elf, symbol)
        print(asm, end='')
        if not has_function(asm, symbol):
            parser.exit(1, f'missing linked function {symbol}\n')
        if method == METHODS[0]:
            if '<atan2f@plt>' not in asm:
                parser.exit(1, f'{symbol}: expected float atan2f call\n')
            continue
        required = ['vsetvli', 'vle32.v', 'vse32.v', 'vfdiv.vv']
        if method == REGISTER and ('vfirst.m' in asm or '<atan2f@plt>' in asm):
            parser.exit(1, 'unexpected batch fallback in register helper')
        if method == 'rvv-split':
            required.append('vfirst.m')
        if any(op not in asm for op in required):
            parser.exit(1, f'{symbol}: expected inlined strip-mined RVV path\n')
        expected = atan2_fmas
        fused = len(re.findall(r'\bvfm(?:acc|add)\.v[vf]\b', asm))
        if fused != expected:
            parser.exit(1, f'{symbol}: expected {expected} vector FMAs, found {fused}\n')


if __name__ == '__main__':
    main()

# 文件说明见 doc/mirror/topic/common/rvv-math/atan2/perf/util/inspect_binary.py.md。
