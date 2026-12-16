"""为平面整云裁剪复用板卡采集、离线复算和发布流程。

make board-benchmark 传入 BENCH、版本和采样参数。
说明见 doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/perf/util/workflow.py.md。
"""

from functools import partial
from pathlib import Path
import sys

from vecorge_console import Report, Table

from util.lib.python.perf.workflow import ROOT, BoardWorkflow, record_build, record_dependency, version_pointer

TOPIC = "filters/plane-clipper3d/clip-point-cloud3d"
CONFIG = Path(__file__).resolve().parent.parent / "config"
MIN_LEVEL = {"balanced": 4, "high-retention": 1}
TITLES = {"balanced": "Whole-cloud plane clipping · 50% retention",
          "high-retention": "Whole-cloud plane clipping · 87.5% retention"}
CANDIDATE_LABELS = {"v1": "RVV with the original whole-cloud dispatch",
                    "v2": "RVV with field-wise XYZ loads and the Release multiply-add order",
                    "v3": "RVV with segmented XYZ loads and the Release multiply-add order",
                    "pcl": "RVV from the selected PCL source"}
SERIES = {"compiler-auto-vec": dict(label="Compiler auto-vec", color="#46576d", marker="o"),
          "rvv": dict(label="Explicit RVV", color="#0072b2", marker="s")}


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(set(sizes)) != len(sizes) or any(not 1 <= size <= 2**20 for size in sizes):
        raise ValueError("BOARD_SIZES must list distinct point counts in 1..1048576")
    return sizes


def build_evidence(benchmark, version, args, run):
    filters = Path("filters/include")
    implementation = filters / "pcl/filters/impl/plane_clipper3D.hpp"
    common = args.pcl / "common/include/pcl"
    rvv_source = args.pcl if version == "pcl" else args.build_dir / "pcl-overlay"
    rvv_includes = () if version == "pcl" else (rvv_source / filters,)
    unit = "bench_clip"
    info = record_build(args, run, f"bench_{benchmark}", "clip", (unit,),
                        rvv_include_dirs=rvv_includes)
    declaration = args.pcl / filters / "pcl/filters/plane_clipper3D.h"
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit,
                      (declaration, args.pcl / implementation))
    record_dependency(args.build_dir, run, "rvv", unit,
                      (declaration, rvv_source / implementation, common / "rvv_point_traits.h",
                       common / "rvv_point_load.h", common / "impl/rvv_point_load.hpp"))
    info["topic_version"] = version
    return info


def check_outputs(benchmark, rows):
    retained = {}
    min_level = MIN_LEVEL[benchmark]
    for row in rows:
        size = row["points"]
        blocks, tail = divmod(size, 8)
        # 满块中的保留数固定，末块只遍历实际存在的余数位置。
        rotation = ((blocks * 2654435761) & 0xffffffff) >> 29
        expected = blocks * (8 - min_level) + sum(
            (5 * lane + rotation) % 8 >= min_level for lane in range(tail))
        if (type(row["retained"]) is not int or row["retained"] != expected or
                type(row["count_sum"]) is not int or row["count_sum"] != expected * row["iterations"]):
            raise ValueError(f"retained count differs at {size} points, round {row['round']}, {row['method']}")
        retained[str(size)] = expected
    return dict(retained=retained)


def report_notes():
    return ("Timing covers clearing the output length, the public clipping call and accumulation of the output size.",
            "Output capacity is reserved up front. Exact ordered indices are checked before and after timing.",
            "The speedup is the median of within-round ratios. The range spans the observed paired ratios.")


def call_us(points):
    return points / 1000


def report(summary, context, notes, *, detail=False):
    board, build = context["board"], context["build"]
    rows, pairs = [], []
    for group in summary["groups"]:
        points = group["points"]
        kept = context["retained"][str(points)]
        times = group["median_ns_per_point"]
        ratios = [row["speedup"]["rvv"] for row in group["rounds"]]
        rows.append((points, kept, group["round_count"],
                     *(f"{times[method] * call_us(points):.6g}" for method in SERIES),
                     f"{group['median_speedup']['rvv']:.5g}x", f"{min(ratios):.5g}x..{max(ratios):.5g}x"))
        if detail:
            for row in group["rounds"]:
                pairs.append((points, row["round"],
                              *(f"{row['ns_per_point'][method] * call_us(points):.6g}" for method in SERIES),
                              f"{row['speedup']['rvv']:.5g}x"))
    tables = [Table("Summary", ("points", "retained", "rounds", "auto µs/call", "RVV µs/call",
                                "auto/RVV", "min..max"), rows, right=tuple(range(7)))]
    if detail:
        tables.append(Table("Paired rounds", ("points", "round", "auto µs/call", "RVV µs/call",
                                              "auto/RVV"), pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    return Report(TITLES[context["benchmark"]], [
        ("run", context["run_id"]),
        ("candidate", CANDIDATE_LABELS[build["topic_version"]]),
        ("board", board["model"]),
        ("CPU / kernel / VLEN", f'{board["cpu"]} / {board["kernel"]} / {board["vlen_bits"]} bits'),
        ("governor start/end", f'{start["governor"]} / {end["governor"]}'),
        ("frequency kHz start/end", f'{start["frequency_khz"]} / {end["frequency_khz"]}'),
        ("compiler", build["compiler"]),
        ("build flags", " ".join(build["flags"])),
        ("PCL revision", build["pcl_revision"]),
        ("sampling", f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup calls per sample'),
        ("round order", "auto, RVV in odd rounds / RVV, auto in even rounds"),
    ], tables, notes)


def plot(summary, context, run):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.plotting import Panel, save_plots, series_from_summary

    groups = summary["groups"]
    sizes = [group["points"] for group in groups]
    ticks = [(size, f"{size:,}") for size in sizes if size in (64, 256, 4096, 65536, 1048576)]
    x_axis = Axis("Input points per call", "log2", ticks=ticks if len(ticks) >= 2 else None)
    details = Details(TITLES[context["benchmark"]], (
        f'{context["board"]["model"]} | {context["run_id"]}',
        f'{context["rounds"]} paired rounds, {context["iterations"]} timed calls per sample',
    ), ("Markers show medians. Whiskers show observed minima and maxima.",))
    panels = [
        Panel("latency", [series_from_summary(groups, method, "ns_per_point", appearance, scale=call_us)
                          for method, appearance in SERIES.items()],
              x_axis, Axis("Time per clipping call (µs)", "log10"), details),
        Panel("speedup", [series_from_summary(groups, "rvv", "speedup", SERIES["rvv"])],
              x_axis, Axis("Paired speedup (auto / RVV)"), details, 1),
    ]
    return save_plots(run, sizes, panels, style=Style(marker_size=2.8, line_width=1.05), paper_format="svg")


if __name__ == "__main__":
    if len(sys.argv) < 3 or sys.argv[1] not in MIN_LEVEL or sys.argv[2] not in ("v0", *CANDIDATE_LABELS):
        raise SystemExit("expected BENCH (balanced or high-retention) and TOPIC_VERSION (v0, v1, v2, v3 or pcl)")
    benchmark, version = sys.argv[1:3]
    del sys.argv[1:3]
    workflow = BoardWorkflow(TOPIC, benchmark, CONFIG, "points", parse_sizes,
                             partial(build_evidence, benchmark, version), partial(check_outputs, benchmark),
                             sys.modules[__name__], latest_board=version_pointer(f"latest-board-{benchmark}", version),
                             figure_root=ROOT / "doc" / "topic" / TOPIC / "img")
    raise SystemExit(workflow.main())
