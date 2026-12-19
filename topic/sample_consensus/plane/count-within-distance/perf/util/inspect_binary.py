"""make perf-asm extracts the public plane count and checks its RVV hot loop."""
import argparse
import re
from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('nm')
    parser.add_argument('objdump')
    parser.add_argument('mode', choices=('compiler-auto-vec', 'rvv'))
    parser.add_argument('elf')
    parser.add_argument('version')
    args = parser.parse_args()
    symbols = [name for name in symbol_names(args.nm, args.elf, '--defined-only')
               if 'countWithinDistance' in name and 'SampleConsensusModelPlane' in name]
    if not symbols:
        parser.exit(1, 'missing compiled plane count implementation\n')
    assembly = '\n'.join(disassemble_function(args.objdump, args.elf, name)
                         for name in ('plane_count_call', *symbols))
    print(assembly, end='')
    if args.mode == 'rvv':
        required = ['vle32.v', 'vlsseg3e32.v', 'vcpop.m', 'vmflt.vf']
        if args.version == 'pcl':
            if not re.search(r'\b(?:vluxei32|vluxseg3ei32)\.v\b', assembly):
                parser.exit(1, 'missing indexed RVV loads in selected PCL source\n')
        else:
            required += ['vluxei32.v'] if args.version in ('v1', 'v2') else ['vluxseg3ei32.v']
        if args.version == 'v1':
            required += ['vfwcvt.f.f.v']
        if args.version in ('v1', 'v2', 'v3'):
            required += ['vfmul', 'vfadd']
        if any(not re.search(r'\b' + re.escape(op) + r'\b', assembly) for op in required):
            parser.exit(1, 'missing expected RVV count or field-load instructions\n')


if __name__ == '__main__':
    main()
