"""从 make perf-asm 查看公开变换入口及最终 ELF 中的循环。

输入为交叉 nm、objdump、版本、构建模式和程序路径。
文件说明见 doc/mirror/topic/common/transforms/transform-point-cloud/perf/util/inspect_binary.py.md。
"""

import argparse
import re

from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("nm")
    parser.add_argument("objdump")
    parser.add_argument("version", choices=("v0", "v1", "v2", "v3", "v4", "v5", "v6", "pcl"))
    parser.add_argument("mode", choices=("compiler-auto-vec", "rvv"))
    parser.add_argument("elf")
    args = parser.parse_args()
    symbols = symbol_names(args.nm, args.elf, "--defined-only")
    entry_points = [name for name in symbols if "transformPointCloud" in name]
    bodies = [disassemble_function(args.objdump, args.elf, name)
              for name in ("transform_cloud_call", *entry_points)]
    for body in bodies:
        print(body, end="")
    opcodes = set(re.findall(r"^\s*[0-9a-f]+:\s+(?:[0-9a-f]+\s+)+([\w.]+)", "".join(bodies), re.MULTILINE))
    required = {"vsetvli", "vlsseg3e32.v", "vfmacc.vf"}
    if args.version in ("v5", "v6", "pcl"):
        required.add("vssseg4e32.v")
    else:
        required.add("vssseg3e32.v")
    if args.version in ("v2", "v3", "v4"):
        required.add("vsse32.v")
    if args.version in ("v3", "v4", "v5", "v6", "pcl"):
        required.update(("vfmul.vf", "vfadd.vf"))
    if args.mode == "rvv" and (missing := required - opcodes):
        parser.exit(1, f"missing transform instructions: {', '.join(sorted(missing))}\n")
    if args.mode == "compiler-auto-vec" and any("transformPointCloudXYZRVV" in name for name in entry_points):
        parser.exit(1, "found the explicit RVV transform in the ordinary build\n")
    print(f"Transform functions with vector opcodes: {', '.join(sorted(op for op in opcodes if op.startswith('v'))) or 'none'}")


if __name__ == "__main__":
    main()
