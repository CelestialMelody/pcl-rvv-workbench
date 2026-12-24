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
BENCHMARKS = ("copy-all", "coordinates-only", "in-place")
VERSIONS = ('v1', 'v2', 'v3', 'v4', 'v5', 'v6', 'pcl')
METHODS = ("compiler-auto-vec", "rvv")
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


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 6, "detail": 5},
                       labels={"implementations": VERSIONS},
                       checks={"error": ("ordinary", "rvv", "limit")})


def call_us(points):
    return points / 1000


def report(summary, context, text, *, detail=False):
    notes = text["notes"]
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
    tables = [Table(*text["summary"], rows, right=tuple(range(6)))]
    if detail:
        tables.append(Table(*text["detail"], pairs, right=tuple(range(5))))
    start, end = board["environment"], board["environment_end"]
    errors = context["max_abs_coordinate_error"]
    notes = (*notes, text["checks"]["error"].format(
        ordinary=f"{errors['compiler-auto-vec']:.6g}", rvv=f"{errors['rvv']:.6g}",
        limit=f"{COORDINATE_TOLERANCE:.6g}"))
    return Report(text["title"], [
        ("run", context["run_id"]),
        ("RVV implementation", text["implementations"][build["topic_version"]]),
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
    from util.lib.python.perf.plotting import plot_calls, save_boundary_scaling_plot

    groups = summary["groups"]
    sizes = [group["points"] for group in groups]
    lanes = context["board"]["vlen_bits"] * 2 // 32
    # 趋势从两批容量加一点的档位开始，并纳入非幂次的百万点档。
    scaling_sizes = {size for size in sizes if size >= 2 * lanes + 1}
    ticks = [(size, f"{size:,}") for size in sizes if size in (16, 33, 128, 2048, 32768, 1000000)]
    return plot_calls(CONFIG, summary, context, run, ticks=ticks if len(ticks) >= 2 else None,
                      render=partial(save_boundary_scaling_plot, lanes=lanes, scaling_sizes=scaling_sizes),
                      version=context["build"]["topic_version"])


if __name__ == "__main__":
    if len(sys.argv) < 4 or sys.argv[2] not in BENCHMARKS or sys.argv[3] not in ("v0", *VERSIONS):
        raise SystemExit(f"expected TOPIC, BENCH from {', '.join(BENCHMARKS)} and TOPIC_VERSION")
    topic, benchmark, version = sys.argv[1:4]
    del sys.argv[1:4]
    workflow = BoardWorkflow(topic, benchmark, CONFIG, "points", parse_sizes,
                             partial(build_evidence, benchmark, version), check_outputs,
                             sys.modules[__name__], requires_libraries=True, latest_board=f"latest-board-{benchmark}",
                             figure_root=ROOT / "doc" / "topic" / topic / "img",
                             version=version)
    raise SystemExit(workflow.main())
