"""由报告和重绘入口使用同一份配对统计，输出终端报告及两版图。

说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/util/presentation.py.md。
"""

from functools import partial
from pathlib import Path

from vecorge_console import Cell, Report, Table

CONFIG = Path(__file__).resolve().parent.parent / "config"
BENCHMARKS = ("count", "count-contiguous", "count-ordered", "nan-tail",
              "count-precomputed-angle", "count-precomputed-angle-ordered")


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 7, "detail": 5},
                       checks={"precomputed": ()})


def call_us(indices):
    return indices / 1000


def report(summary, context, text, *, detail=False):
    notes = text["notes"]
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
    tables = [Table(*text["summary"], rows, right=tuple(range(7)))]
    if detail:
        tables.append(Table(*text["detail"], pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    if context["benchmark"].startswith("count-precomputed-angle"):
        notes = (*notes, text["checks"]["precomputed"])
    return Report(text["title"], [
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
    from util.lib.python.perf.plotting import plot_calls, save_boundary_scaling_plot

    groups = summary["groups"]
    sizes = [group["points"] for group in groups]
    lanes = context["board"]["vlen_bits"] * 2 // 32
    ticks = [(size, f"{size:,}") for size in sizes if size in (lanes, 2 * lanes, 128, 512, 4096, 65536)]
    return plot_calls(CONFIG, summary, context, run, ticks=ticks if len(ticks) >= 2 else None,
                      render=partial(save_boundary_scaling_plot, lanes=lanes), speedup_limits=speedup_limits)
