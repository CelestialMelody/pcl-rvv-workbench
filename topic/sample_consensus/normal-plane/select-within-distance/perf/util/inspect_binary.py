"""核对 perf-asm 指定的最终 ELF，输出选点入口及其热点反汇编。

由主题 perf/mk/bench.mk 传入交叉 nm、objdump、编译模式和 ELF。
说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/perf/util/inspect_binary.py.md。
"""

import argparse

from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("nm")
    parser.add_argument("objdump")
    parser.add_argument("version", choices=("v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "pcl"))
    parser.add_argument("mode", choices=("compiler-auto-vec", "rvv"))
    parser.add_argument("elf")
    args = parser.parse_args()
    symbols = symbol_names(args.nm, args.elf, "--defined-only")
    selection = [name for name in symbols if "SampleConsensusModelNormalPlane" in name
                 and "selectWithinDistance" in name]
    bodies = [disassemble_function(args.objdump, args.elf, name)
              for name in ("normal_plane_select_call", *selection)]
    for body in bodies:
        print(body, end="")
    if not any("<acos@plt>" in body for body in bodies):
        parser.exit(1, "expected the ordinary double acos in selection\n")

    compare = "vmflt.vf" if args.version in ("v4", "v5", "v6", "v7", "v8", "pcl") else "vmflt.vv"
    operations = ("vluxseg3ei32.v", "vluxei32.v", "vfmacc.vf", compare, "vcpop.m", "vcompress.vm")
    if args.version in ("v2", "v3", "v4", "v5", "v6", "v7", "v8", "pcl"):
        operations += ("vfsqrt.v", "vfwcvt.f.f.v", "vse64.v")
    if args.version == "v2":
        operations += ("vfrdiv.vf",)
    if args.version in ("v3", "v4", "v5", "v6", "v7", "v8", "pcl") and any("vfrdiv.vf" in body for body in bodies):
        parser.exit(1, "unexpected vector reciprocal division in selection\n")
    has_filter = any(all(operation in body for operation in operations) for body in bodies)
    if args.mode == "rvv" and not has_filter:
        parser.exit(1, f"missing RVV selection operations for {args.version}: {', '.join(operations)}\n")
    if args.mode == "rvv" and args.version in ("v6", "v7", "v8", "pcl") and not any(
            body.count("vluxseg3ei32.v") >= 2 for body in bodies):
        parser.exit(1, "missing separate indexed segment loads for coordinates and normals\n")
    if args.mode == "compiler-auto-vec" and (has_filter or any("selectWithinDistanceRVV" in name
                                                              for name in selection)):
        parser.exit(1, "found the explicit RVV filter in the ordinary selection\n")


if __name__ == "__main__":
    main()
