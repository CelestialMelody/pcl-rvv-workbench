"""为整云变换配置共用板卡工作流。

从主题 perf/mk/board.mk 读取版本与任务。检查构建、样本和离线汇总，输出报告与图。
文件说明见 doc/mirror/topic/common/transforms/transform-point-cloud/perf/util/workflow.py.md。
"""

from functools import partial
from pathlib import Path
import sys

from vecorge_console import Cell, Report, Table

from util.lib.python.perf.workflow import BoardWorkflow, ROOT, record_build, record_dependency

CONFIG = Path(__file__).resolve().parent.parent / "config"
TITLES = {"copy-all": "Whole-cloud transform with field copy",
          "coordinates-only": "Whole-cloud transform without field copy",
          "in-place": "In-place whole-cloud transform with reset"}
IMPLEMENTATIONS = {
    "v1": "XYZ stores only",
    "v2": "XYZ and homogeneous component stores",
    "v3": "Rotation before translation",
    "v4": "Aligned XYZ and separate homogeneous store",
    "v5": "Segmented XYZ load and four-component store",
    "v6": "Direct load and store of the point coordinate array",
    "pcl": "Whole-cloud matrix transform from PCL source",
}
METHODS = {"compiler-auto-vec": dict(label="Ordinary C++", color="#46576d", marker="o"),
           "rvv": dict(label="Explicit RVV", color="#0072b2", marker="s")}
COORDINATE_TOLERANCE = 2.0e-5


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(sizes) != len(set(sizes)) or any(not 1 <= size <= 2**22 for size in sizes):
        raise ValueError("BOARD_SIZES must list distinct point counts in 1..4194304")
    return sizes


def build_evidence(benchmark, version, args, run):
    common = Path("common/include")
    impl = common / "pcl/common/impl/transforms.hpp"
    candidate_source = args.pcl if version == "pcl" else args.build_dir / "pcl-overlay"
    candidate_includes = () if version == "pcl" else (candidate_source / common,)
    unit = "bench_transform"
    info = record_build(args, run, f"bench_{benchmark}", "transform", (unit,),
                        rvv_include_dirs=candidate_includes)
    public = args.pcl / common / "pcl/common/transforms.h"
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit, (public, args.pcl / impl))
    record_dependency(args.build_dir, run, "rvv", unit, (public, candidate_source / impl, *(
        args.pcl / common / "pcl" / name for name in (
            "rvv_point_traits.h", "rvv_point_load.h", "rvv_point_store.h",
            "impl/rvv_point_load.hpp", "impl/rvv_point_store.hpp"))))
    info["topic_version"] = version
    return info


def check_outputs(rows):
    errors = {}
    for row in rows:
        error = row["max_abs_coordinate_error"]
        if (type(row["checked_points"]) is not int or row["checked_points"] != row["points"] or
                type(error) not in (int, float) or not 0 <= error <= COORDINATE_TOLERANCE):
            raise ValueError(f"coordinate check failed for {row['points']} points, "
                             f"round {row['round']}, {row['method']}")
        method = row["method"]
        errors[method] = max(errors.get(method, 0), error)
    return dict(max_abs_coordinate_error=errors)


def report_notes():
    return ("Each sample times calls to the public 4x4 matrix overload on dense PointXYZ clouds.",
            "Output capacity is preallocated. The in-place task includes resetting the input on every call.",
            "All output coordinates are checked against a double-precision reference outside the timer.",
            "Speedups pair the ordinary and RVV calls in each round. The range shows observed extremes.")


def call_us(points):
    return points / 1000


def report(summary, context, notes, *, detail=False):
    board, build = context["board"], context["build"]
    rows, pairs = [], []
    for group in summary["groups"]:
        points = group["points"]
        medians = group["median_ns_per_point"]
        speedup = group["median_speedup"]["rvv"]
        ratios = [row["speedup"]["rvv"] for row in group["rounds"]]
        tone = "positive" if speedup > 1 else "negative" if speedup < 1 else None
        rows.append((points, group["round_count"],
                     *(f"{medians[m] * call_us(points):.6g}" for m in METHODS),
                     Cell(f"{speedup:.5g}x", tone), f"{min(ratios):.5g}x..{max(ratios):.5g}x"))
        if detail:
            for row in group["rounds"]:
                pairs.append((points, row["round"],
                              *(f"{row['ns_per_point'][m] * call_us(points):.6g}" for m in METHODS),
                              f"{row['speedup']['rvv']:.5g}x"))
    tables = [Table("Summary", ("points", "rounds", "auto µs/call", "RVV µs/call",
                                "auto/RVV", "min..max"), rows, right=tuple(range(6)))]
    if detail:
        tables.append(Table("Paired rounds", ("points", "round", "auto µs/call", "RVV µs/call",
                                               "auto/RVV"), pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    errors = context["max_abs_coordinate_error"]
    notes = (*notes, f"Maximum absolute coordinate error: ordinary {errors['compiler-auto-vec']:.6g}, "
                     f"RVV {errors['rvv']:.6g}, limit {COORDINATE_TOLERANCE:.6g}.")
    return Report(TITLES[context["benchmark"]], [
        ("run", context["run_id"]),
        ("RVV implementation", IMPLEMENTATIONS[build["topic_version"]]),
        ("board", board["model"]),
        ("CPU / kernel / VLEN", f'{board["cpu"]} / {board["kernel"]} / {board["vlen_bits"]} bits'),
        ("governor start/end", f'{start["governor"]} / {end["governor"]}'),
        ("frequency kHz start/end", f'{start["frequency_khz"]} / {end["frequency_khz"]}'),
        ("compiler", build["compiler"]),
        ("build flags", " ".join(build["flags"])),
        ("PCL revision", build["pcl_revision"]),
        ("sampling", f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup calls per sample'),
    ], tables, notes)


def plot(summary, context, run):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.plotting import Panel, save_boundary_scaling_plot, save_plots, series_from_summary

    groups = summary["groups"]
    sizes = [group["points"] for group in groups]
    lanes = context["board"]["vlen_bits"] * 2 // 32
    # 趋势从两批容量加一点的档位开始，并纳入非幂次的百万点档。
    scaling_sizes = {size for size in sizes if size >= 2 * lanes + 1}
    ticks = [(size, f"{size:,}") for size in sizes if size in (16, 33, 128, 2048, 32768, 1000000)]
    x_axis = Axis("Input points", "log2", ticks=ticks if len(ticks) >= 2 else None)
    details = Details(TITLES[context["benchmark"]], context=(
        f'{context["board"]["model"]} | {context["run_id"]}',
        IMPLEMENTATIONS[context["build"]["topic_version"]],
        f'{context["rounds"]} paired rounds, {context["iterations"]} timed calls per sample',
        "Points: medians. Error bars: observed minimum and maximum.",
    ))
    panels = [
        Panel("latency", [series_from_summary(groups, method, "ns_per_point", style, scale=call_us)
                          for method, style in METHODS.items()],
              x_axis, Axis("Time (µs/call)", "log2"), details),
        Panel("speedup", [series_from_summary(groups, "rvv", "speedup", METHODS["rvv"])],
              x_axis, Axis("Paired speedup (ordinary / RVV)", "log2"), details, 1),
    ]
    return save_plots(run, sizes, panels, style=Style(marker_size=2.8, line_width=1.05),
                      render=partial(save_boundary_scaling_plot, lanes=lanes, scaling_sizes=scaling_sizes),
                      paper_format="svg")


if __name__ == "__main__":
    if len(sys.argv) < 4 or sys.argv[2] not in TITLES or sys.argv[3] not in ("v0", *IMPLEMENTATIONS):
        raise SystemExit(f"expected TOPIC, BENCH from {', '.join(TITLES)} and TOPIC_VERSION")
    topic, benchmark, version = sys.argv[1:4]
    del sys.argv[1:4]
    workflow = BoardWorkflow(topic, benchmark, CONFIG, "points", parse_sizes,
                             partial(build_evidence, benchmark, version), check_outputs,
                             sys.modules[__name__], requires_libraries=True, latest_board=f"latest-board-{benchmark}",
                             figure_root=ROOT / "doc" / "topic" / topic / "img")
    raise SystemExit(workflow.main())
