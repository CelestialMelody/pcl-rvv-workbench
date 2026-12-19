"""从 make perf-asm 核对公开配对调用、普通迭代器和向量方程在最终 ELF 中的指令。

输入为交叉 nm、objdump、候选版本、构建模式和程序路径。
文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/inspect_binary.py.md。
"""

import argparse
import re
from pathlib import Path

from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("nm")
    parser.add_argument("objdump")
    parser.add_argument("version")
    parser.add_argument("mode", choices=("compiler-auto-vec", "rvv"))
    parser.add_argument("elf")
    args = parser.parse_args()
    symbols = symbol_names(args.nm, args.elf, "--defined-only")
    ordinary = [name for name in symbols if "estimateRigidTransformation" in name
                and "ConstCloudIterator" in name]
    benchmark = Path(args.elf).name.removeprefix("bench_")
    indexed = benchmark.startswith(("corrs-", "source-indices-", "both-indices-"))
    vector = [name for name in symbols if any(token in name for token in (
        "PointToPlaneLLSFullCloudBlockRVVFusedFormula", "PointToPlaneLLSIndexed",
        "PointToPlaneLLSBlockGroup", "loadPointToPlaneLLSFullReductionVectors",
        "computePointToPlaneLLSReductionVectors", "PointToPlaneLLSRowBlock",
        "retryPointToPlaneLLSIndexed"))]
    ordinary += [name for name in symbols if "accumulatePointToPlaneLLSPair" in name
                 or "solvePointToPlaneLLSOrdinary" in name]
    if args.mode == "compiler-auto-vec" and vector:
        parser.exit(1, "found the explicit RVV equation in the ordinary build\n")
    public = [name for name in symbols if "estimateRigidTransformation" in name
              and "TransformationEstimationPointToPlaneLLS" in name and name not in ordinary
              and name.startswith("_Z")]
    wrapper = "estimate_indexed_pairs" if indexed else "estimate_whole_cloud"
    bodies = dict.fromkeys((wrapper, *ordinary, *public, *vector))
    assembly = {name: disassemble_function(args.objdump, args.elf, name) for name in bodies}
    for body in assembly.values():
        print(body, end="")
    pattern = r"^\s*[0-9a-f]+:\s+(?:[0-9a-f]+\s+)+([\w.]+)"
    vector_opcodes = {
        op for name, body in assembly.items() if name not in ordinary
        for op in re.findall(pattern, body, re.MULTILINE)
    }
    required = {"vlse32.v", "vmfle.vf", "vcpop.m", "vfmacc.vv", "vfredosum.vs"}
    if args.version in ("v3", "v4", "v5", "v6"):
        required.add("vfwmacc.vv")
    if args.version in ("v4", "v5", "v6"):
        required.update({"vfnmsac.vv", "vlsseg3e32.v"})
    # 历史版本的索引公开入口仍调用普通迭代器，只有新版本要求索引加载。
    if indexed and args.version in ("v5", "v6"):
        required.update({"vluxseg3ei32.v", "vle32.v", "vse32.v"})
    if not indexed or args.version in ("v5", "v6"):
        if args.mode == "rvv" and (missing := required - vector_opcodes):
            parser.exit(1, f"missing LLS instructions: {', '.join(sorted(missing))}\n")
    print("Selected public wrapper:", wrapper)
    print("Explicit loop instructions:", ", ".join(sorted(op for op in vector_opcodes if op.startswith("v"))))
    ordinary_opcodes = set(re.findall(pattern, "".join(assembly[name] for name in ordinary),
                                      re.MULTILINE))
    print("Iterator vector instructions:",
          ", ".join(sorted(op for op in ordinary_opcodes if op.startswith("v"))) or "none")


if __name__ == "__main__":
    main()
