"""配置公开选点的板卡采集和离线报告。

由 perf/mk/board.mk 传入 TOPIC、BENCH 与共用工作流的操作参数。
说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/perf/util/workflow.py.md。
"""

from functools import partial
from math import isfinite
from pathlib import Path
import sys

from vecorge_console import Cell, Report, Table

from util.lib.python.perf.workflow import ROOT, BoardWorkflow, record_build, record_dependency

CONFIG = Path(__file__).resolve().parent.parent / "config"
BENCHMARKS = ("select", "select-dense")
METHODS = ("compiler-auto-vec", "rvv")
MIXED_DISTANCE_VERSIONS = ("v1", "v2", "v3", "pcl")


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(set(sizes)) != len(sizes) or any(not 1 <= size <= 2**20 for size in sizes):
        raise ValueError("BOARD_SIZES must list distinct index counts in 1..1048576")
    return sizes


def build_evidence(benchmark, version, args, run):
    sac = Path("sample_consensus/include/pcl/sample_consensus")
    impl = sac / "impl/sac_model_normal_plane.hpp"
    overlay = args.build_dir / "pcl-overlay"
    selection_source = args.pcl if version == "pcl" else overlay
    include_dirs = () if version == "pcl" else (overlay / "sample_consensus/include",)
    unit = "bench_select"
    info = record_build(args, run, f"bench_{benchmark}", "select", (unit,),
                        rvv_include_dirs=include_dirs)
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit, (args.pcl / impl,))
    record_dependency(args.build_dir, run, "rvv", unit, (
        selection_source / impl, selection_source / sac / "sac_model_normal_plane.h",
        args.pcl / sac / "sac_model_plane.h",
        args.pcl / "common/include/pcl/rvv_point_traits.h", args.pcl / "common/include/pcl/rvv_point_load.h",
        args.pcl / "common/include/pcl/common/impl/rvv_math.hpp",
    ))
    info["select_version"] = version
    return info


def check_outputs(benchmark, version, rows):
    inliers = {}
    errors, limits = {}, {}
    for row in rows:
        size = row["points"]
        expected = size if benchmark == "select-dense" else (size + 1) // 2
        if (type(row["inliers"]) is not int or row["inliers"] != expected or
                type(row["count_sum"]) is not int or row["count_sum"] != expected * row["iterations"]):
            raise ValueError(f"selection mismatch for {size} indices, round {row['round']}, {row['method']}")
        inliers[str(size)] = expected
        if version in MIXED_DISTANCE_VERSIONS:
            method = row["method"]
            error, limit = row["max_abs_residual_error"], row["residual_tolerance"]
            if (not isfinite(limit) or not 0 <= error <= limit or
                    (method == "compiler-auto-vec" and limit != 0) or
                    limit != limits.setdefault(method, limit)):
                raise ValueError(f"residual check failed for {size} indices, round {row['round']}, {method}")
            errors[method] = max(errors.get(method, 0), error)
    checks = dict(inliers=inliers)
    if version in MIXED_DISTANCE_VERSIONS:
        checks.update(max_abs_residual_error=errors, residual_tolerance=limits)
    return checks


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 7, "detail": 5},
                       checks={"residual": ("error", "limit")})


def call_us(size):
    return size / 1000


def report(summary, context, text, *, detail=False):
    notes = text["notes"]
    board, build = context["board"], context["build"]
    rows, pairs = [], []
    for group in summary["groups"]:
        size = group["points"]
        times = group["median_ns_per_point"]
        speedup = group["median_speedup"]["rvv"]
        ratios = [row["speedup"]["rvv"] for row in group["rounds"]]
        tone = "positive" if speedup > 1 else "negative" if speedup < 1 else None
        rows.append((size, context["inliers"][str(size)], group["round_count"],
                     *(f"{times[method] * call_us(size):.6g}" for method in METHODS),
                     Cell(f"{speedup:.5g}x", tone), f"{min(ratios):.5g}x..{max(ratios):.5g}x"))
        if detail:
            for row in group["rounds"]:
                pairs.append((size, row["round"],
                              *(f"{row['ns_per_point'][method] * call_us(size):.6g}" for method in METHODS),
                              f"{row['speedup']['rvv']:.5g}x"))
    tables = [Table(*text["summary"], rows, right=tuple(range(7)))]
    if detail:
        tables.append(Table(*text["detail"], pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    if "max_abs_residual_error" in context:
        error, limit = context["max_abs_residual_error"]["rvv"], context["residual_tolerance"]["rvv"]
        notes = (*notes, text["checks"]["residual"].format(error=f"{error:.6g}", limit=f"{limit:.6g}"))
    return Report(text["title"], [
        ("run", context["run_id"]),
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
    from util.lib.python.perf.plotting import plot_calls, save_boundary_scaling_plot

    sizes = [group["points"] for group in summary["groups"]]
    lanes = context["board"]["vlen_bits"] * 2 // 32
    ticks = [(size, f"{size:,}") for size in sizes if size in (lanes, 2 * lanes, 128, 512, 4096, 65536)]
    return plot_calls(CONFIG, summary, context, run, ticks=ticks if len(ticks) >= 2 else None,
                      render=partial(save_boundary_scaling_plot, lanes=lanes))


if __name__ == "__main__":
    if len(sys.argv) < 4 or sys.argv[2] not in BENCHMARKS or sys.argv[3] not in ("v0", *MIXED_DISTANCE_VERSIONS):
        raise SystemExit(f"expected TOPIC, BENCH from {', '.join(BENCHMARKS)} and SELECT_VERSION")
    topic, benchmark, version = sys.argv[1:4]
    del sys.argv[1:4]
    workflow = BoardWorkflow(topic, benchmark, CONFIG, "indices", parse_sizes,
                             partial(build_evidence, benchmark, version), partial(check_outputs, benchmark, version),
                             sys.modules[__name__], requires_libraries=True, latest_board=f"latest-board-{benchmark}",
                             figure_root=ROOT / "doc" / "topic" / topic / "img",
                             version=version, version_field='select_version')
    raise SystemExit(workflow.main())
