"""由主题 Makefile 调用，配置球模型计数的板卡采样、离线复算及导出。

说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/util/workflow.py.md。
"""

from functools import partial
from pathlib import Path
import sys

from presentation import CONFIG, VERSIONS, implementation, load_report_text, plot_calls as plot
from vecorge_console import Cell, Report, Table

from util.lib.python.perf.workflow import BoardWorkflow, ROOT, record_build, record_dependency

TOPIC = "sample_consensus/sphere/count-within-distance"
BENCHMARK = "count"
METHODS = ("compiler-auto-vec", "rvv")


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(sizes) != len(set(sizes)) or any(not 1 <= size <= 2**22 for size in sizes):
        raise ValueError("BOARD_SIZES must list distinct index counts in 1..4194304")
    return sizes


def build_evidence(version, args, run):
    module = Path("sample_consensus/include")
    declaration = module / "pcl/sample_consensus/sac_model_sphere.h"
    implementation = module / "pcl/sample_consensus/impl/sac_model_sphere.hpp"
    rvv_source = args.pcl if version == "pcl" else args.build_dir / "pcl-overlay"
    rvv_includes = () if version == "pcl" else (rvv_source / module,)
    unit = "bench_sphere_count"
    info = record_build(args, run, "bench_count", "count", (unit, "sac_model_sphere"),
                        rvv_include_dirs=rvv_includes)
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit,
                      (args.pcl / declaration, args.pcl / implementation))
    common = args.pcl / "common/include/pcl"
    record_dependency(args.build_dir, run, "rvv", unit, (
        rvv_source / declaration, rvv_source / implementation, common / "rvv_point_traits.h",
        common / "rvv_point_load.h", common / "impl/rvv_point_load.hpp"))
    # 同一 PCL 源码入口可能先后测过不同读法，随采样保存当时的指令。
    asm = (run / "build/count-rvv.asm").read_text(encoding="utf-8")
    load = "vluxseg3ei32.v" if "vluxseg3ei32.v" in asm else "vluxei32.v"
    return dict(info, topic_version=version, xyz_load=load)


def check_outputs(rows):
    counts = {}
    for row in rows:
        size, actual, expected = row["points"], row["inliers"], row["expected_inliers"]
        if (type(actual) is not int or type(expected) is not int or not 0 <= actual <= size or
                actual != expected or actual != counts.setdefault(size, expected)):
            raise ValueError(f"inlier count mismatch at {size} indices, round {row['round']}, {row['method']}")
    return dict(inliers_by_size={str(size): value for size, value in counts.items()})


def call_us(points):
    return points / 1000


def report(summary, context, cfg, *, detail=False):
    board, build = context["board"], context["build"]
    counts = context["inliers_by_size"]
    rows, pairs = [], []
    for group in summary["groups"]:
        size = group["points"]
        medians = group["median_ns_per_point"]
        speedup = group["median_speedup"]["rvv"]
        ratios = [row["speedup"]["rvv"] for row in group["rounds"]]
        tone = "positive" if speedup > 1 else "negative" if speedup < 1 else None
        rows.append((size, counts[str(size)], group["round_count"],
                     *(f"{medians[method] * call_us(size):.6g}" for method in METHODS),
                     Cell(f"{speedup:.5g}x", tone), f"{min(ratios):.5g}x..{max(ratios):.5g}x"))
        if detail:
            for row in group["rounds"]:
                pairs.append((size, row["round"], *(f"{row['ns_per_point'][method] * call_us(size):.6g}"
                               for method in METHODS), f"{row['speedup']['rvv']:.5g}x"))
    tables = [Table(*cfg["summary"], rows, right=tuple(range(7)))]
    if detail:
        tables.append(Table(*cfg["detail"], pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    return Report(cfg["title"], [
        ("run", context["run_id"]),
        ("version", build["topic_version"]),
        ("implementation", implementation(build, cfg)),
        ("board", board["model"]),
        ("CPU / kernel / VLEN", f'{board["cpu"]} / {board["kernel"]} / {board["vlen_bits"]} bits'),
        ("governor start/end", f'{start["governor"]} / {end["governor"]}'),
        ("frequency kHz start/end", f'{start["frequency_khz"]} / {end["frequency_khz"]}'),
        ("compiler", build["compiler"]),
        ("build flags", " ".join(build["flags"])),
        ("PCL revision", build["pcl_revision"]),
        ("sampling", f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup calls per sample'),
    ], tables, cfg["notes"])


if __name__ == "__main__":
    if len(sys.argv) < 3 or sys.argv[1] not in ("v0", *VERSIONS):
        raise SystemExit("expected TOPIC_VERSION followed by a board workflow action")
    version = sys.argv.pop(1)
    workflow = BoardWorkflow(TOPIC, BENCHMARK, CONFIG, "indices", parse_sizes,
                             partial(build_evidence, version), check_outputs,
                             sys.modules[__name__], requires_libraries=True,
                             figure_root=ROOT / "doc" / "topic" / TOPIC / "img",
                             version=version)
    raise SystemExit(workflow.main())
