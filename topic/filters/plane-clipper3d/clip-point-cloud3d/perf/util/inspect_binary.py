"""从性能 ELF 核对公开裁剪入口、普通判据和实际向量循环。

make perf-asm 传入交叉 nm、objdump、版本、模式和 ELF，保存反汇编。
说明见 doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/perf/util/inspect_binary.py.md。
"""

import argparse
import re

from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("nm")
    parser.add_argument("objdump")
    parser.add_argument("version", choices=("v0", "v1", "v2", "v3", "v4", "pcl"))
    parser.add_argument("mode", choices=("compiler-auto-vec", "rvv"))
    parser.add_argument("elf")
    args = parser.parse_args()

    symbols = symbol_names(args.nm, args.elf, "--defined-only")
    methods = [symbol for symbol in symbols
               if "PlaneClipper3D" in symbol and "PointXYZ" in symbol
               and ("clipPointCloud3D" in symbol or "clipPoint3D" in symbol)
               and "clipPointCloud3DRVV" not in symbol]
    if not any("clipPointCloud3D" in symbol and "clipPointCloud3DStandard" not in symbol
               for symbol in methods):
        parser.exit(1, "missing PlaneClipper3D<PointXYZ> public entry\n")
    helpers = [symbol for symbol in symbols if "clipPointCloud3DRVV" in symbol
               or "clipPointCloud3DSubsetRVV" in symbol]
    bodies = [disassemble_function(args.objdump, args.elf, symbol)
              for symbol in ("clip_point_cloud_call", *methods, *helpers)]
    for body in bodies:
        print(body, end="")

    compaction = ("vmfge.vf", "vid.v", "vadd.vx", "vcompress.vm", "vcpop.m", "vse32.v")
    kernels = [body for body in bodies if all(op in body for op in compaction)]
    if args.mode == "compiler-auto-vec":
        if kernels or helpers:
            parser.exit(1, "explicit RVV clipping present in the ordinary build\n")
        return
    segmented = args.version in ("v3", "v4", "pcl")
    load, count = ("vlsseg3e32.v", 1) if segmented else ("vlse32.v", 3)
    if not any(body.count(load) >= count and re.search(r"\be32,\s*m2\b", body)
               and body.count("vfmacc.vf") >= 2
               for body in kernels):
        parser.exit(1, f"missing {args.version} {load}, plane or compaction instructions\n")

    if args.version in ("v4", "pcl"):
        subset_ops = ("vle32.v", "vluxseg3ei32.v", "vmfge.vf", "vcompress.vm", "vcpop.m", "vse32.v")
        if not any(all(op in body for op in subset_ops) and re.search(r"\be32,\s*m2\b", body)
                   and body.count("vfmacc.vf") >= 2 for body in bodies):
            parser.exit(1, "missing indexed XYZ loads, plane or original-index compaction instructions\n")


if __name__ == "__main__":
    main()
