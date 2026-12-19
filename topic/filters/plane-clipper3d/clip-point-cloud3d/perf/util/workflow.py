"""为平面点云裁剪复用板卡采集、离线复算和发布流程。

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
SUBSET_ORDERS = ("contiguous", "strided", "random", "repeated")
RETENTION_LEVELS = {"low": 7, "balanced": 4, "high": 1}
CLOUD_POINTS = 1 << 20
MIN_LEVEL = {"balanced": 4, "high-retention": 1}
TITLES = {"balanced": "Whole-cloud plane clipping · 50% retention",
          "high-retention": "Whole-cloud plane clipping · 87.5% retention"}
for access in SUBSET_ORDERS:
    for retention, level in RETENTION_LEVELS.items():
        name = f"subset-{access}-{retention}"
        MIN_LEVEL[name] = level
        TITLES[name] = f"Indexed plane clipping · {access} · nominal {(8 - level) * 12.5:g}% retention"
CANDIDATE_LABELS = {"v1": "RVV with the original whole-cloud dispatch",
                    "v2": "RVV with field-wise XYZ loads and the Release multiply-add order",
                    "v3": "RVV with segmented XYZ loads and the Release multiply-add order",
                    "v4": "RVV with indexed XYZ loads and a dedicated Standard implementation",
                    "pcl": "RVV from the selected PCL source"}
SERIES = {"compiler-auto-vec": dict(label="Compiler auto-vec", color="#46576d", marker="o"),
          "rvv": dict(label="Explicit RVV", color="#0072b2", marker="s")}


def parse_sizes(benchmark, text):
    sizes = [int(value) for value in text.split()]
    maximum = CLOUD_POINTS // 4 if benchmark.startswith("subset-") else CLOUD_POINTS
    if not sizes or len(set(sizes)) != len(sizes) or any(not 1 <= size <= maximum for size in sizes):
        raise ValueError(f"BOARD_SIZES must list distinct visit counts in 1..{maximum}")
    return sizes


def build_evidence(benchmark, version, args, run):
    filters = Path("filters/include")
    implementation = filters / "pcl/filters/impl/plane_clipper3D.hpp"
    common = args.pcl / "common/include/pcl"
    source = args.pcl if version == "pcl" else args.build_dir / "pcl-overlay"
    unit = "bench_clip"
    info = record_build(args, run, f"bench_{benchmark}", "clip", (unit,))
    declaration = source / filters / "pcl/filters/plane_clipper3D.h"
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit,
                      (declaration, source / implementation))
    record_dependency(args.build_dir, run, "rvv", unit,
                      (declaration, source / implementation, common / "rvv_point_traits.h",
                       common / "rvv_point_load.h", common / "impl/rvv_point_load.hpp"))
    info["topic_version"] = version
    return info


def level_at(index):
    block, lane = divmod(index, 8)
    rotation = ((block * 2654435761) & 0xffffffff) >> 29
    return (5 * lane + rotation) % 8


def permuted_index(position):
    mask = CLOUD_POINTS - 1
    position = (position * 0x9e3779b1 + 7231) & mask
    position ^= position >> 9
    position = (position * 0x85ebca6b + 17713) & mask
    return position ^ (position >> 11)


def subset_indices(access, size):
    if access == "contiguous":
        return range(CLOUD_POINTS // 8, CLOUD_POINTS // 8 + size)
    if access == "strided":
        return range(1, 1 + 4 * size, 4)
    if access == "random":
        return (permuted_index(i) for i in range(size))
    return (permuted_index(i % ((size + 1) // 2)) for i in range(size))


def expected_retained(benchmark, size):
    min_level = MIN_LEVEL[benchmark]
    if benchmark.startswith("subset-"):
        access = benchmark.split("-")[1]
        return sum(level_at(index) >= min_level for index in subset_indices(access, size))
    blocks, tail = divmod(size, 8)
    return blocks * (8 - min_level) + sum(level_at(blocks * 8 + lane) >= min_level for lane in range(tail))


def check_outputs(benchmark, rows):
    retained, capacities = {}, {}
    subset = benchmark.startswith("subset-")
    for row in rows:
        size = row["points"]
        if str(size) not in retained:
            retained[str(size)] = expected_retained(benchmark, size)
        expected = retained[str(size)]
        if (type(row["retained"]) is not int or row["retained"] != expected or
                type(row["count_sum"]) is not int or row["count_sum"] != expected * row["iterations"]):
            raise ValueError(f"retained count differs at {size} points, round {row['round']}, {row['method']}")
        if subset:
            if (row["cloud_points"], row["visited"], row["prefix_size"]) != (CLOUD_POINTS, size, 3):
                raise ValueError(f"subset workload differs at {size} visits")
            capacity = row["capacity"]
            if type(capacity) is not int or capacity < size + 3 or capacities.setdefault(str(size), capacity) != capacity:
                raise ValueError(f"output capacity differs at {size} visits")
    result = dict(retained=retained)
    if subset:
        result.update(cloud_points=CLOUD_POINTS, prefix_size=3, capacities=capacities)
    return result


def report_notes():
    return ("Timing covers resetting the output (including its prefix for subsets), the public clipping call and accumulation of the appended count.",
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
    size_label = "visits" if context["benchmark"].startswith("subset-") else "points"
    tables = [Table("Summary", (size_label, "retained", "rounds", "auto µs/call", "RVV µs/call",
                                "auto/RVV", "min..max"), rows, right=tuple(range(7)))]
    if detail:
        tables.append(Table("Paired rounds", (size_label, "round", "auto µs/call", "RVV µs/call",
                                              "auto/RVV"), pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    workload = [("cloud points", context["cloud_points"]), ("output prefix", context["prefix_size"])] if size_label == "visits" else []
    return Report(TITLES[context["benchmark"]], [
        *workload,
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
    x_label = "Visited indices per call" if context["benchmark"].startswith("subset-") else "Input points per call"
    x_axis = Axis(x_label, "log2", ticks=ticks if len(ticks) >= 2 else None)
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
        raise SystemExit("expected a plane clipping BENCH and TOPIC_VERSION (v0, v1, v2, v3, v4 or pcl)")
    benchmark, version = sys.argv[1:3]
    del sys.argv[1:3]
    workflow = BoardWorkflow(TOPIC, benchmark, CONFIG, "visits" if benchmark.startswith("subset-") else "points", partial(parse_sizes, benchmark),
                             partial(build_evidence, benchmark, version), partial(check_outputs, benchmark),
                             sys.modules[__name__], latest_board=version_pointer(f"latest-board-{benchmark}", version),
                             figure_root=ROOT / "doc" / "topic" / TOPIC / "img")
    raise SystemExit(workflow.main())
