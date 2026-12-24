"""供 make perf-asm 核对最终程序里的球模型入口和计数循环。

输入为交叉 nm、objdump、编译模式、程序路径和预期取点方式，输出为热点反汇编。
说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/util/inspect_binary.py.md。
"""

import argparse
import re

from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("nm")
    parser.add_argument("objdump")
    parser.add_argument("mode", choices=("compiler-auto-vec", "rvv"))
    parser.add_argument("elf")
    parser.add_argument("--indexed-load", choices=("segment", "fields"), required=True)
    parser.add_argument("--lmul", choices=("m1", "m2"))
    args = parser.parse_args()
    symbols = symbol_names(args.nm, args.elf, "--defined-only")
    count_symbols = [symbol for symbol in symbols if "countWithinDistance" in symbol]
    bodies = [disassemble_function(args.objdump, args.elf, name)
              for name in ("sphere_count_call", *count_symbols)]
    assembly = "\n".join(bodies)
    print(assembly, end="")
    if args.mode == "rvv":
        if args.lmul:
            loops = [body for body in bodies if "vluxseg3ei32.v" in body]
            if not loops:
                parser.exit(1, "missing segmented loop\n")
            for body in loops:
                config = None
                loaded = counted = False
                for line in body.splitlines():
                    if re.search(r"\bvset(?:i?vli|vl)\b", line):
                        config = re.search(rf"\be32,\s*{args.lmul}\b", line)
                    if "vluxseg3ei32.v" in line:
                        if not config:
                            parser.exit(1, f"expected e32,{args.lmul} at XYZ load\n")
                        loaded = True
                    if loaded and "vcpop.m" in line:
                        if not config:
                            parser.exit(1, f"expected e32,{args.lmul} at mask count\n")
                        counted = True
                if not counted:
                    parser.exit(1, "missing mask count after XYZ load\n")
        if args.indexed_load == "segment":
            if not re.search(r"\bvluxseg3ei32\.v\b", assembly):
                parser.exit(1, "expected vluxseg3ei32.v for adjacent PointXYZ coordinates\n")
        elif len(re.findall(r"\bvluxei32\.v\b", assembly)) < 3:
            parser.exit(1, "expected three vluxei32.v loads for PointXYZ coordinates\n")
        required = (r"\bvle32\.v\b", r"\bvmfge\.vf\b", r"\bvmfle\.vf\b",
                    r"\bvmand\.mm\b", r"\bvcpop\.m\b")
        if any(not re.search(pattern, assembly) for pattern in required):
            parser.exit(1, "missing indexed load, comparisons or mask count in RVV sphere code\n")


if __name__ == "__main__":
    main()
