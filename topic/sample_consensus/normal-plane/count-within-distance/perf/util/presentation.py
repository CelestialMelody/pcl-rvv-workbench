"""由报告和重绘入口使用同一份配对统计，输出终端报告及两版图。

说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/util/presentation.py.md。
"""

from functools import partial
from pathlib import Path
import tomllib

from vecorge_console import Cell, Report, Table

CONFIG = Path(__file__).resolve().parent.parent / "config"
TITLES = {
    "count": "Normal plane count with shuffled indices",
    "count-contiguous": "Normal plane count with contiguous indices",
    "count-ordered": "Normal plane count with ordered indices",
    "nan-tail": "Normal plane count with NaN at tail",
    "count-precomputed-angle": "Normal plane count with precomputed angles and shuffled indices",
    "count-precomputed-angle-ordered": "Normal plane count with precomputed angles and ordered indices",
}


def report_notes():
    with (CONFIG / "report.toml").open("rb") as stream:
        return tuple(tomllib.load(stream)["notes"])


def call_us(indices):
    return indices / 1000


def report(summary, context, notes, *, detail=False):
    board, build = context["board"], context["build"]
    base = summary["baseline"]
    rows, pairs = [], []
    for group in summary["groups"]:
        size = group["points"]
        latency = group["median_ns_per_point"]
        speedup = group["median_speedup"]["rvv"]
        ratios = [row["speedup"]["rvv"] for row in group["rounds"]]
        tone = "positive" if speedup > 1 else "negative" if speedup < 1 else None
        rows.append((size, context["inliers"][str(size)], group["round_count"],
                     f"{latency[base] * call_us(size):.5g}", f"{latency['rvv'] * call_us(size):.5g}",
                     Cell(f"{speedup:.5g}x", tone), f"{min(ratios):.5g}x..{max(ratios):.5g}x"))
        if detail:
            for row in group["rounds"]:
                latency = row["ns_per_point"]
                pairs.append((size, row["round"], f"{latency[base] * call_us(size):.5g}",
                              f"{latency['rvv'] * call_us(size):.5g}", f"{row['speedup']['rvv']:.5g}x"))
    tables = [Table("Summary", ("indices", "inliers", "rounds", "auto µs/call", "RVV µs/call",
                                "auto/RVV", "min..max"), rows, right=tuple(range(7)))]
    if detail:
        tables.append(Table("Paired rounds", ("indices", "round", "auto µs/call", "RVV µs/call",
                                              "auto/RVV"), pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    if context["benchmark"].startswith("count-precomputed-angle"):
        notes = (*notes, "Acute angles are prepared before timing. The measured call reads given "
                 "angles, coordinates and curvature, then weights distances and counts inliers.")
    return Report(TITLES[context["benchmark"]], [
        ("run", context["run_id"]),
        ("board", board["model"]),
        ("CPU / kernel / VLEN", f'{board["cpu"]} / {board["kernel"]} / {board["vlen_bits"]} bits'),
        ("governor start/end", f'{start["governor"]} / {end["governor"]}'),
        ("frequency kHz start/end", f'{start["frequency_khz"]} / {end["frequency_khz"]}'),
        ("compiler", build["compiler"]),
        ("build flags", " ".join(build["flags"])),
        ("PCL revision", build["pcl_revision"]),
        *([("RVV source", build["count_version"])] if "count_version" in build else []),
        ("sampling", f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup calls per sample'),
        ("round order", "auto, RVV in odd rounds / RVV, auto in even rounds"),
    ], tables, notes)


def plot(summary, context, run, *, speedup_limits=None):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.plotting import Panel, save_boundary_scaling_plot, save_plots, series_from_summary

    with (CONFIG / "plot.toml").open("rb") as stream:
        config = tomllib.load(stream)
    groups = summary["groups"]
    sizes = [group["points"] for group in groups]
    lanes = context["board"]["vlen_bits"] * 2 // 32
    ticks = [(size, f"{size:,}") for size in sizes if size in (lanes, 2 * lanes, 128, 512, 4096, 65536)]
    x_axis = Axis("Indices visited per call", "log2", ticks=ticks if len(ticks) >= 2 else None)
    title = TITLES[context["benchmark"]]
    detail = (f'{context["board"]["model"]} | CPU {context["board"]["cpu"]} | {context["run_id"]}',
              f'{context["rounds"]} paired rounds, {context["iterations"]} timed calls per sample')
    notes = ("Markers show medians. Whiskers show the observed minimum and maximum.",)
    panels = [
        Panel("latency", [series_from_summary(groups, method, "ns_per_point", appearance, scale=call_us)
                          for method, appearance in config["series"].items()],
              x_axis, Axis("Time (µs / call)", "log10"), Details(title, detail, notes)),
        Panel("speedup", [series_from_summary(groups, "rvv", "speedup", config["series"]["rvv"])],
              x_axis, Axis("Paired speedup (ordinary / RVV)", limits=speedup_limits),
              Details(title, detail, notes), 1),
    ]
    return save_plots(run, sizes, panels, style=Style(**config["style"]),
                      render=partial(save_boundary_scaling_plot, lanes=lanes), paper_format="svg")
