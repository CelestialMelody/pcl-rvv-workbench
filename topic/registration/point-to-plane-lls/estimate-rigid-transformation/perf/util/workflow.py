"""为点到平面最小二乘配置共用板卡工作流。

由主题 perf/mk/board.mk 调用。核对编译来源与矩阵误差，生成配对报告和图。
文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/workflow.py.md。
"""

from dataclasses import replace
from functools import partial
from pathlib import Path
import sys

from vecorge_console import Cell, Report, Table

from util.lib.python.perf.workflow import BoardWorkflow, ROOT, record_build, record_dependency

CONFIG = Path(__file__).resolve().parent.parent / "config"
TITLES = {
    "point-normal": "PointNormal to PointNormal",
    "pointxyz-to-pointnormal": "PointXYZ to PointNormal",
    "pointxyz-to-pointxyzinormal": "PointXYZ to PointXYZINormal",
}
for pairing in ("corrs", "source-indices", "both-indices"):
    for order in ("contiguous", "local", "random", "near-degenerate", "near-degenerate-random"):
        TITLES[f"{pairing}-{order}"] = f"PointNormal to PointNormal, {pairing}, {order}"
IMPLEMENTATIONS = {
    "v0": "Ordinary PCL point iterators",
    "v1": "Single-precision block accumulation",
    "v2": "Single-precision blocks with conditioning checks",
    "v3": "Subtract before projection, double-precision accumulation",
    "v4": "Project before subtraction, double-precision accumulation",
    "v5": "Indexed block gathering and double-precision reduction",
    "v6": "Shared row blocks with direct indexed retry",
    "pcl": "LLS from the selected PCL source",
}
METHODS = {"compiler-auto-vec": dict(label="Ordinary C++", color="#46576d", marker="o"),
           "rvv": dict(label="Explicit RVV", color="#0072b2", marker="s")}
MATRIX_TOLERANCE = 1.0e-5  # 与 bench_lls.cpp 的输出检查一致。


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if (not sizes or len(sizes) != len(set(sizes))
            or any(not 32 <= size <= 2**20 for size in sizes)):
        raise ValueError("BOARD_SIZES must list distinct pair counts in 32..1048576")
    return sizes


def build_evidence(benchmark, version, args, run):
    include = Path("registration/include")
    public = include / "pcl/registration/transformation_estimation_point_to_plane_lls.h"
    impl = include / "pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp"
    overlay = args.build_dir / "pcl-overlay"
    vector_source = args.pcl if version == "pcl" else overlay
    rvv_include_dirs = () if version == "pcl" else (overlay / include,)
    traits = args.pcl / "common/include/pcl/rvv_point_traits.h"
    unit = "bench_lls"
    info = record_build(args, run, f"bench_{benchmark}", "lls", (unit,),
                        rvv_include_dirs=rvv_include_dirs)
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit,
                      (args.pcl / public, args.pcl / impl))
    record_dependency(args.build_dir, run, "rvv", unit,
                      (args.pcl / public, vector_source / impl, traits))
    info["topic_version"] = version
    return info


def check_outputs(rows):
    errors = dict.fromkeys(METHODS, 0.0)
    input_by_size = {}
    fields = ("pairing", "order", "source_points", "target_points", "source_type",
              "target_type", "source_record_bytes", "target_record_bytes", "valid_pairs",
              "source_repeats", "target_repeats")
    for row in rows:
        if "pairing" in row:
            values = {key: row[key] for key in fields}
            if "geometry" in row:
                values["geometry"] = row["geometry"]
            if values["valid_pairs"] != row["points"]:
                raise ValueError("unexpected number of valid pairs in the performance fixture")
            if input_by_size.setdefault(str(row["points"]), values) != values:
                raise ValueError("paired input metadata differs")
        error = row["max_abs_matrix_error"]
        if type(error) not in (int, float) or not 0 <= error <= MATRIX_TOLERANCE:
            raise ValueError(f"matrix check failed for {row['points']} pairs, "
                             f"round {row['round']}, {row['method']}")
        method = row["method"]
        errors[method] = max(errors[method], error)
    checks = dict(max_abs_matrix_error=errors)
    if input_by_size:
        checks["inputs_by_size"] = input_by_size
    return checks


def report_notes():
    return ("Both modes time the selected full public overload, including pair extraction and the solve.",
            "The input has unit target normals and known translation. Near-degenerate benches exercise the solve guard.",
            "Cloud/index setup and output checks are outside the timer. The 63-pair case uses the iterator.",
            "Speedups pair ordinary and RVV calls in each round. Ranges show observed extremes.")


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
    tables = [Table("Summary", ("pairs", "rounds", "auto µs/call", "RVV µs/call",
                               "auto/RVV", "min..max"), rows, right=tuple(range(6)))]
    if detail:
        tables.append(Table("Paired rounds", ("pairs", "round", "auto µs/call", "RVV µs/call",
                                              "auto/RVV"), pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    errors = context["max_abs_matrix_error"]
    notes = (*notes, f"Maximum absolute matrix error: ordinary {errors['compiler-auto-vec']:.6g}, "
                     f"RVV {errors['rvv']:.6g}, limit {MATRIX_TOLERANCE:.6g}.")
    return Report(TITLES[context["benchmark"]], [
        ("run", context["run_id"]),
        ("implementation", IMPLEMENTATIONS[build["topic_version"]]),
        ("version", build["topic_version"]),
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


def render_board_plot(stem, sizes, series, *, x_axis, y_axis, reference, details, style):
    from vecorge_plot import Axis, PlotPanel, save_line_plot, save_two_panel_plot

    options = dict(y_axis=y_axis, reference=reference, details=details, style=style)
    if sizes[:3] != [63, 64, 65] or len(sizes) < 5:
        return save_line_plot(stem, sizes, series, x_axis=x_axis, **options)

    def section(selection):
        return [replace(line, values=line.values[selection],
                        bounds=tuple(edge[selection] for edge in line.bounds))
                for line in series]

    # 左侧按离散档位画点，右侧从重复的 65 对起按实际规模画趋势。
    positions = range(3)
    threshold_axis = Axis(x_axis.label, ticks=list(zip(positions, map(str, sizes[:3]))))
    threshold = PlotPanel(positions, section(slice(0, 3)), threshold_axis,
                          "a  Dispatch threshold", connect=False)
    ticks = [(65, "65"), *((n, label) for n, label in (x_axis.ticks or ()) if n > 65)]
    scaling_axis = Axis(x_axis.label, "log2", ticks=ticks if len(ticks) > 1 else None)
    scaling = PlotPanel(sizes[2:], section(slice(2, None)), scaling_axis,
                        "b  Size scaling (log2)")
    return save_two_panel_plot(stem, threshold, scaling,
                               reference_label="1×" if reference == 1 else None, **options)


def plot(summary, context, run):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.plotting import Panel, save_plots, series_from_summary

    groups = summary["groups"]
    sizes = [group["points"] for group in groups]
    ticks = [(size, f"{size:,}") for size in sizes if size in (64, 257, 4096, 65536, 262144)]
    x_axis = Axis("Point pairs", "log2", ticks=ticks if len(ticks) >= 2 else None)
    board = context["board"]
    details = Details(f'Point-to-plane LLS, {TITLES[context["benchmark"]]}', context=(
        f'{board["model"]} | CPU {board["cpu"]}, VLEN {board["vlen_bits"]} bits | {context["run_id"]}',
        f'{context["rounds"]} paired rounds, {context["warmup"]} warmup and '
        f'{context["iterations"]} timed calls per sample',
        "Points: medians. Error bars: observed minimum and maximum.",
    ))
    panels = [
        Panel("latency", [series_from_summary(groups, method, "ns_per_point", style, scale=call_us)
                          for method, style in METHODS.items()],
              x_axis, Axis("Time (µs/call)", "log2"), details),
        Panel("speedup", [series_from_summary(groups, "rvv", "speedup", METHODS["rvv"])],
              x_axis, Axis("Paired speedup (ordinary / RVV)"), details, 1),
    ]
    return save_plots(run, sizes, panels, style=Style(marker_size=2.8, line_width=1.05),
                      render=render_board_plot, paper_format="svg")


if __name__ == "__main__":
    if len(sys.argv) < 4 or sys.argv[2] not in TITLES or sys.argv[3] not in IMPLEMENTATIONS:
        raise SystemExit(f"expected TOPIC, BENCH from {', '.join(TITLES)} and TOPIC_VERSION")
    topic, benchmark, version = sys.argv[1:4]
    del sys.argv[1:4]
    workflow = BoardWorkflow(topic, benchmark, CONFIG, "pairs", parse_sizes,
                             partial(build_evidence, benchmark, version), check_outputs,
                             sys.modules[__name__], requires_libraries=True,
                             latest_board=f"latest-board-{benchmark}",
                             figure_root=ROOT / "doc" / "topic" / topic / "img")
    raise SystemExit(workflow.main())
