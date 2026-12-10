"""由 perf-asm 核对最终 ELF 中 BENCH 指定的计时入口及指令。

说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/util/inspect_binary.py.md。
"""

import argparse

from util.lib.python.perf.disassembly import disassemble_function, symbol_names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("nm")
    parser.add_argument("objdump")
    parser.add_argument("mode", choices=("compiler-auto-vec", "rvv"))
    parser.add_argument("benchmark")
    parser.add_argument("elf")
    args = parser.parse_args()

    if args.benchmark.startswith("count-precomputed-angle"):
        symbol = "normal_plane_count_precomputed_angle"
        dump = disassemble_function(args.objdump, args.elf, symbol)
        print(dump, end="")
        body = dump.split(f"<{symbol}>:", 1)[1]
        if any(name in body for name in ("acos", "sqrt", "getAngle3D", "getAcuteAngle3D")):
            parser.exit(1, "expected given angles in the timed count function\n")
        if args.mode == "rvv" and not all(op in body for op in (
                "vluxseg3ei32.v", "vluxei32.v", "vfmacc.vf", "vmflt.vf", "vcpop.m")):
            parser.exit(1, "expected segmented XYZ loads, indexed weights and angles, and mask count\n")
        return

    symbols = symbol_names(args.nm, args.elf, "--defined-only")
    calls = [symbol for symbol in symbols if "countWithinDistance" in symbol and (
        "SampleConsensusModelNormalPlane" in symbol or "countWithinDistanceRVV" in symbol)]
    assembly = {name: disassemble_function(args.objdump, args.elf, name)
                for name in ("normal_plane_count_call", *calls)}
    for dump in assembly.values():
        print(dump, end="")
    if args.mode == "compiler-auto-vec":
        if any("countWithinDistanceRVV" in name for name in assembly) or not any(
                "<acos@plt>" in dump for dump in assembly.values()):
            parser.exit(1, "expected the ordinary linked count path with double acos\n")
        return

    # GCC may inline the shorter RVV loop into the public entry or the timing wrapper.
    kernels = [dump for name, dump in assembly.items()
               if "countWithinDistanceRVV" in name or "vluxei32.v" in dump]
    if not any(all(op in dump for op in ("vluxseg3ei32.v", "vluxei32.v", "vfsqrt.v",
                                         "vfmacc.vf", "vmflt.vf", "vcpop.m")) and
               ("vfmerge.vfm" in dump or
                any("vfmax.vf" in line and "v0.t" in line for line in dump.splitlines()))
               for dump in kernels):
        parser.exit(1, "expected segmented XYZ loads, indexed normals, angle clamp and mask count\n")
    if any("vfdiv." in dump or "vfclass." in dump for dump in kernels):
        parser.exit(1, "expected the RVV count kernel to use input normal directions directly\n")


if __name__ == "__main__":
    main()
