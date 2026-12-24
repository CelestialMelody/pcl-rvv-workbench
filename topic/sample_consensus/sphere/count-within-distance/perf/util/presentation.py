"""常规计数和三程序对照共用的报告、图版与发布适配。由 Make 的报告与绘图目标调用。
说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/util/presentation.py.md。
"""
from functools import partial
from pathlib import Path
from statistics import median

from vecorge_console import Report, Table
from util.command.run import load_console
from util.lib.python.perf.config import (configuration, detail_fields, expand, load_report, paragraphs,
                                         series_styles, table, text, time_unit)
from util.lib.python.perf.plotting import (Panel, publish_report, save_boundary_scaling_plot,
                                          save_plots, series_from_bounds, series_from_summary)
from util.lib.python.perf.workflow import ROOT, save, write
from pairs import BATCHES, METHODS, ORDERS, PLAN, count_history

CONFIG = Path(__file__).resolve().parents[1] / "config"
IMAGES = ROOT / "doc" / CONFIG.parents[1].relative_to(ROOT) / "img"
VERSIONS = ("v1", "v2", "v3", "v4", "v5", "pcl")
SERIES = ("compiler-auto-vec", "rvv", "m2", "m1", "fields", "segment")


def load_report_text(benchmark):
    _, first, second = METHODS.get(benchmark, METHODS["lmul"])
    cfg = load_report(CONFIG, benchmark,
                      columns=dict(summary=7, detail=5, access=8, lmul=8, plan=8, rounds=9, history=8),
                      fields=dict(first=first, second=second),
                      labels=dict(batch=BATCHES, method=(*VERSIONS, "segmented"), order=(*ORDERS, "tail", "random"),
                                  conditions=("count", "access", "lmul", "history", "replay", "pair", "source", "order")))
    cfg["notes"] = (*cfg["notes"], cfg["conditions"][benchmark])
    return cfg


def implementation(build, cfg):
    key = build["topic_version"]
    if key == "pcl" and build.get("xyz_load") == "vluxseg3ei32.v":
        key = "segmented"
    return cfg["method"][key]


def plot_options(kind, fields):
    from vecorge_plot import Axis, Details, Style

    with configuration(CONFIG / "plot.toml") as data:
        table(data, ("style", "series", "axes", "detail"), "plot")
        style = Style(**data["style"])
        series = series_styles(data, SERIES)
        if kind == "count":
            series["rvv"]["label"] = expand(series["rvv"]["label"], {"implementation": fields["implementation"]},
                                            "series.rvv.label")
        axes = table(data["axes"], ("x_label", "latency_label", "speedup_label", "time_unit",
                                    "latency_scale", "speedup_scale", "group_label", *ORDERS), "axes")
        for key in ("x_label", "speedup_label", "group_label", *ORDERS):
            text(axes[key], f"axes.{key}")
        for key in ("latency_scale", "speedup_scale"):
            if axes[key] not in ("linear", "log2", "log10"):
                raise ValueError(f"invalid axes.{key}")
        unit, divisor = time_unit(axes["time_unit"])
        label = expand(axes["latency_label"], {"unit": unit}, "axes.latency_label", required=True)
        detail = table(data["detail"], ("notes", "count", "access", "lmul"), "detail")
        spec = table(detail[kind], ("title", "context"), f"detail.{kind}")
        details = Details(expand(spec["title"], fields, "title"),
                          paragraphs(spec["context"], fields, "context"),
                          paragraphs(detail["notes"], fields, "notes"))
        return (style, series, axes, details, divisor, Axis(label, axes["latency_scale"]),
                Axis(axes["speedup_label"], axes["speedup_scale"]))


def plot_calls(summary, context, run):
    from vecorge_plot import Axis

    fields = detail_fields(context)
    fields["implementation"] = implementation(context["build"], load_report_text("count"))
    style, series, axes, details, divisor, latency, speedup = plot_options("count", fields)
    groups = summary["groups"]
    sizes = [g["points"] for g in groups]
    lanes = fields["vlen_bits"] * 2 // 32
    ticks = [(n, f"{n:,}") for n in sizes if n in (8, 64, 1024, 8192, 65536, 1000000)]
    x = Axis(axes["x_label"], "log2", ticks=ticks if len(ticks) >= 2 else None)
    times = [series_from_summary(groups, m, "ns_per_point", series[m], scale=lambda n: n / divisor)
             for m in SERIES[:2]]
    ratio = series_from_summary(groups, "rvv", "speedup", series["rvv"])
    panels = [Panel("latency", times, x, latency, details), Panel("speedup", [ratio], x, speedup, details, 1)]
    render = partial(save_boundary_scaling_plot, lanes=lanes, scaling_sizes={n for n in sizes if n > 2*lanes+1})
    return save_plots(run, sizes, panels, style=style, render=render, paper_format="svg")


def compare_report(result, cfg, source, detail):
    kind = result["kind"]
    _, a, b = METHODS[kind]
    rows, plans, rounds = [], [], []
    for g in result["groups"].values():
        key = cfg["order"][g["order"]], g["points"]
        def values(p):
            return (*(f"{p[m]:.6g}" for m in METHODS[kind]),
                    *(f"{p[m]:.4f}" for m in (f"plain/{a}", f"plain/{b}", f"{a}/{b}")))
        rows.append((*key, *values(g["median"])))
        ranges = []
        for method in (a, b):
            ratios = [p["plain/" + method] for p in g["pairs"]]
            ranges.append(f"{min(ratios):.4f}..{max(ratios):.4f}")
        plans.append((*key, g["count"], len(g["pairs"]), g["iterations"], g["warmup"], *ranges))
        if detail:
            rounds.extend((*key, i, *values(pair)) for i, pair in enumerate(g["pairs"], 1))
    tables = [Table(*cfg[kind], rows, right=tuple(range(1, 8))),
              Table(*cfg["plan"], plans, right=tuple(range(1, 8)))]
    if detail:
        tables.append(Table(*cfg["rounds"], rounds, right=tuple(range(1, 9))))
    # 直编批与后续重放使用不同的来源标记，简报不带实际运行编号。
    conditions = cfg["conditions"]
    return Report(cfg["title"], [(conditions["source"], source),
                                (conditions["order"], conditions[kind])],
                  tables, [*cfg["notes"][:-1], conditions["pair"]])


def speedups(groups, method, appearance):
    bounds = []
    for g in groups:
        values = [p["plain/" + method] for p in g["pairs"]]
        bounds.append((median(values), min(values), max(values)))
    return series_from_bounds(bounds, appearance)


def compare_plot(result, dest, cfg, source):
    from vecorge_plot import Axis, PlotPanel, save_two_panel_plot

    groups = result["groups"]
    if result["kind"] == "lmul":
        style, series, axes, info, _, _, y = plot_options("lmul", dict(source=source))
        # 两侧用同样的九个离散位置，避免大云乱序时两组点和范围互相遮挡。
        cases = [groups[f"{o}-{n}"] for n in sorted(PLAN) for o in ORDERS]
        x = list(range(len(cases)))
        ticks = [(i, f"$2^{{{g['points'].bit_length()-1}}}$\n{axes[g['order']]}") for i, g in enumerate(cases)]
        axis = Axis(axes["group_label"], limits=(-0.5, 8.5), ticks=ticks)
        lines = [speedups(cases, m, series[m]) for m in METHODS["lmul"][1:]]

        def discrete(stem, x, series, *, x_axis, **options):
            panels = [PlotPanel(x, [line], x_axis, line.label, connect=False) for line in series]
            return save_two_panel_plot(stem, *panels, **options)

        return save_plots(dest, x, [Panel("speedup", lines, axis, y, info, 1)], style=style,
                          render=discrete, paper_format="svg")

    panels = []
    for order in ORDERS:
        fields = dict(source=source, order=cfg["order"][order])
        style, series, axes, info, _, _, y = plot_options("access", fields)
        cases = [g for g in groups.values() if g["order"] == order]
        sizes = [g["points"] for g in cases]
        ticks = [(n, f"{n:,}") for n in sizes if n in (64, 1024, 8192, 65536, 1000000)]
        lines = [speedups(cases, m, series[m]) for m in METHODS["access"][1:]]
        panels.append(Panel(order, lines, Axis(axes["x_label"], "log2", ticks=ticks), y, info, 1))
    render = partial(save_boundary_scaling_plot, lanes=16, scaling_sizes={n for n in sizes if n > 33})
    return save_plots(dest, sizes, panels, style=style, render=render, paper_format="svg")


def display(result, dest, cfg, *, action="report", publish=False):
    kind = result["kind"]
    history = result["run"] is None
    source = cfg["conditions"]["history" if history else "replay"]
    report = compare_report(result, cfg, source, action == "report-detail")
    console = load_console()
    dest.mkdir(parents=True, exist_ok=True)
    if action == "plot":
        output, figures = compare_plot(result, dest, cfg, source)
        console.status("ok", "plot", kind, console.path(output))
        if publish:
            # 保留 SVG 路径的换行分隔，去掉生成器输出中行尾的多余空格。
            for svg in figures:
                svg.write_text("".join(line.rstrip() + "\n" for line in svg.read_text().splitlines()))
            name = kind if history else kind + "-replay"
            folder = CONFIG.parent / "report" / name
            publish_report(folder, report, result["run"], figures, figure_directory=IMAGES / name)
            console.status("ok", "publish", name, console.path(folder))
    else:
        console.report(report)
        write(dest / (action + ".txt"), report.render())
    save(dest / "summary.json", result)


def history(dest, draw):
    """双程序归档各批独立汇总。只有主批复现正文两幅图。"""
    batches = count_history()
    cfg = load_report_text("count")
    dest.mkdir(parents=True, exist_ok=True)
    if draw:
        group = batches["segment"]["groups"][0]
        context = dict(run_id=cfg["batch"]["segment"], rounds=group["round_count"],
                       warmup=group["warmup"], iterations=group["iterations"],
                       board=dict(model="Milk-V(M1) Jupiter", cpu=4, vlen_bits=256),
                       build=dict(topic_version="pcl", xyz_load="vluxseg3ei32.v"))
        output, _ = plot_calls(batches["segment"], context, dest)
        print(output)
    else:
        rows = []
        for name, batch in batches.items():
            for group in batch["groups"]:
                ratios = [r["speedup"]["rvv"] for r in group["rounds"]]
                times = group["median_ns_per_point"]
                rows.append((cfg["batch"][name], group["points"], group["round_count"], group["iterations"],
                             *(f"{times[m] * group['points'] / 1000:.6g}" for m in SERIES[:2]),
                             f"{median(ratios):.4f}", f"{min(ratios):.4f}..{max(ratios):.4f}"))
        report = Report(cfg["title"], [(cfg["conditions"]["source"], cfg["conditions"]["history"])],
                        [Table(*cfg["history"], rows, right=tuple(range(1, 8)))], cfg["notes"])
        load_console().report(report)
        write(dest / "report.txt", report.render())
    save(dest / "summary.json", batches)
