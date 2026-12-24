"""从配对汇总组装绘图系列，导出论文版和详版。

主题的 presentation.plot() 提供坐标、单位、系列样式和详版说明。
文件说明见 doc/mirror/util/lib/python/perf/plotting.py.md。
"""

from __future__ import annotations

from collections.abc import Sequence
from contextlib import ExitStack
from dataclasses import dataclass, replace
from fcntl import LOCK_EX, flock
from math import isfinite
import os
from pathlib import Path
import re
from shutil import copyfile
from tempfile import TemporaryDirectory
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from vecorge_console import Report
    from vecorge_plot import Axis, Details, Series


PRIVATE_TEXT = re.compile(
    r"\b20\d{6}T\d{6,}\b"
    r"|(?<![\w./])(?:[A-Za-z]:[/\\]|~/|/)[^\s|<>\x22']+"
    r"|\b[\w.-]+@(?!plt\b)[\w-]+(?:\.[\w-]+)*\b"
)
PRIVATE_CONTEXT_FIELDS = frozenset({
    'run', 'run id', 'run date', 'run time', 'run timestamp',
    'pcl revision', 'rvv source', 'coefficient header fingerprint',
})


@dataclass(frozen=True)
class Panel:
    name: str
    series: Sequence[Series]
    x_axis: Axis
    y_axis: Axis
    details: Details
    reference: float | None = None


def series_from_summary(groups, method, metric, appearance, *, label=None, scale=None):
    """按给定规模顺序换算点值和各轮观测，再取观测的上下界。"""
    bounds = []
    for group in groups:
        factor = 1 if scale is None else scale(group['points'])
        median = group['median_' + metric][method] * factor
        values = [row[metric][method] * factor for row in group['rounds']]
        bounds.append((median, min(values), max(values)))
    return series_from_bounds(bounds, appearance, label=label)


def series_from_bounds(bounds, appearance, *, label=None):
    """用每档已算好的中位数和观测上下界组装系列。"""
    from vecorge_plot import Series

    label = appearance['label'] if label is None else label
    medians, lows, highs = [], [], []
    for median, low, high in bounds:
        if not (all(isfinite(value) for value in (median, low, high)) and low <= median <= high):
            raise ValueError(f'{label}: expected finite values with low <= median <= high')
        medians.append(median)
        lows.append(low)
        highs.append(high)
    if not medians:
        raise ValueError(f'{label}: expected at least one measurement')
    return Series(label, medians, appearance['color'], appearance['marker'], (lows, highs))


def _select_series(series, indices):
    selected = []
    for line in series:
        values = [line.values[i] for i in indices]
        bounds = None if line.bounds is None else tuple([edge[i] for i in indices] for edge in line.bounds)
        selected.append(replace(line, values=values, bounds=bounds))
    return selected


def save_boundary_scaling_plot(stem, sizes, series, *, x_axis, y_axis, reference, details, style,
                               lanes, scaling_sizes=None):
    """分开显示相邻向量段边界与按实际规模绘制的趋势。"""
    from vecorge_plot import Axis, PlotPanel, save_line_plot, save_two_panel_plot

    boundary = tuple(i for i, size in enumerate(sizes) if size <= 2 * lanes + 1)
    if scaling_sizes is None:
        scaling_sizes = {size for size in sizes if size.bit_count() == 1}
    scaling = tuple(i for i, size in enumerate(sizes) if size in scaling_sizes)
    options = dict(y_axis=y_axis, reference=reference, details=details, style=style)
    # 自定义规模无法完整分入两侧时，在真实数值位置绘制全部档位。
    if len(scaling) < 2 or len(scaling) == len(sizes) or len(set(boundary).union(scaling)) != len(sizes):
        return save_line_plot(stem, sizes, series, x_axis=x_axis, **options)

    positions = range(len(boundary))
    boundary_ticks = []
    for position, i in zip(positions, boundary, strict=True):
        size = sizes[i]
        label = f'{size:,}'
        if size % lanes == 0:
            label = rf'$\mathbf{{{label}}}$'
        boundary_ticks.append((position, label))
    boundary_axis = Axis(x_axis.label, ticks=boundary_ticks)
    scaling_x = [sizes[i] for i in scaling]
    scaling_ticks = [(size, label) for size, label in (x_axis.ticks or ()) if size in scaling_x]
    if len(scaling_ticks) < 2:
        scaling_ticks = [(size, f'{size:,}') for size in scaling_x]
    scaling_axis = Axis(x_axis.label, 'log2', ticks=scaling_ticks)
    left = PlotPanel(positions, _select_series(series, boundary), boundary_axis,
                     'a  Vector-length boundaries', connect=False)
    right = PlotPanel(scaling_x, _select_series(series, scaling), scaling_axis, 'b  Size scaling (log2)')
    return save_two_panel_plot(stem, left, right,
                               reference_label='1× (Baseline)' if reference == 1 else None, **options)


def save_image_groups(stem, sizes, series, *, x_axis, y_axis, reference, details, style, svg_salt):
    """按每档的像素数匹配宽高标签，用等距分组点图比较整幅图像的耗时或倍率。"""
    from matplotlib import rc_context
    from vecorge_plot import save_grouped_point_plot

    ticks = x_axis.ticks or ()
    labels = dict(ticks)
    if len(labels) != len(ticks) or len(labels) != len(sizes) or labels.keys() != set(sizes):
        raise ValueError('expected one width × height label per measured pixel count')
    with rc_context({'svg.hashsalt': svg_salt}):
        png, svg, pdf = save_grouped_point_plot(
            stem, [labels[n] for n in sizes], series, x_label=x_axis.label, y_axis=y_axis,
            reference=reference, details=details, style=style,
        )

    # 沿用两个图像主题的无日期导出约定，在 save_plots 的临时目录内处理。
    lines = svg.read_text(encoding='utf-8').splitlines()
    svg.write_text(''.join(line.rstrip() + '\n' for line in lines
                           if not line.lstrip().startswith('<dc:date>')), encoding='utf-8')
    # 当前绘图库未开放 metadata 参数。仅清空 Matplotlib 信息字典中的日期，
    # 保持字节长度，避免改变 PDF 交叉引用表记录的对象偏移。
    data = pdf.read_bytes()
    date = re.search(rb"(?<=\s)/CreationDate\s+\(D:[0-9Z+'-]+\)(?=\s*>>\s*endobj)", data)
    if date:
        pdf.write_bytes(data[:date.start()] + b' ' * len(date[0]) + data[date.end():])
    return png, svg, pdf


def save_plots(run, x, panels, *, style, render=None, paper_format='png'):
    """写出两版图，返回运行图目录和所选格式的论文版图。"""
    if render is None:
        from vecorge_plot import save_line_plot as render

    output = Path(run) / 'plot'
    output.mkdir(parents=True, exist_ok=True)
    paper_figures = []
    with TemporaryDirectory(dir=output) as temporary:
        stage = Path(temporary)
        figures = []
        for panel in panels:
            for version, details in (('paper', None), ('detail', panel.details)):
                figures.extend(render(stage / version / panel.name, x, panel.series,
                                      x_axis=panel.x_axis, y_axis=panel.y_axis,
                                      reference=panel.reference, details=details, style=style))
        for figure in figures:
            relative = figure.relative_to(stage)
            destination = output / relative
            destination.parent.mkdir(exist_ok=True)
            figure.replace(destination)
            if relative.parent == Path('paper') and relative.suffix == f'.{paper_format}':
                paper_figures.append(destination)
    return output, paper_figures


def report_directory(config, benchmark):
    if not re.fullmatch(r'[a-zA-Z0-9][a-zA-Z0-9_-]*', benchmark):
        raise ValueError('benchmark must be a simple publication directory name')
    return config.parent / 'report' / benchmark


def publish_report(directory, report: Report, run_id, paper_figures, *, figure_directory=None):
    """发布同批简报和论文版图，支持正文指定独立图目录。"""
    if not paper_figures:
        raise ValueError('publication requires paper figures from the current plot')
    figure_directory = directory if figure_directory is None else figure_directory
    destinations = dict.fromkeys((directory, figure_directory))
    if directory != figure_directory and (directory in figure_directory.parents or
                                          figure_directory in directory.parents):
        raise ValueError('publication directories must not overlap')
    context = [(name, value) for name, value in report.context
               if name.strip().casefold() not in PRIVATE_CONTEXT_FIELDS and value != run_id]
    text = PRIVATE_TEXT.sub('[redacted]', replace(report, context=context).render())
    with ExitStack() as stack:
        for target in destinations:
            root = target.parent
            if root.is_symlink() or target.is_symlink():
                raise ValueError('publication requires real directories')
            root.mkdir(parents=True, exist_ok=True)
            stage = Path(stack.enter_context(TemporaryDirectory(prefix='.publish-', dir=root)))
            (stage / 'ready').mkdir()
            destinations[target] = stage

        (destinations[directory] / 'ready' / 'summary.txt').write_text(text, encoding='utf-8')
        for figure in paper_figures:
            copyfile(figure, destinations[figure_directory] / 'ready' / figure.name)

        # 固定加锁顺序，任何一处替换失败时恢复同批旧内容。
        for root in sorted({target.parent for target in destinations}):
            fd = os.open(root, os.O_RDONLY | os.O_DIRECTORY)
            stack.callback(os.close, fd)
            flock(fd, LOCK_EX)
        for target in destinations:
            if target.is_symlink() or (target.exists() and not target.is_dir()):
                raise ValueError('publication destination must be a real directory')

        attempted = []
        try:
            for target, stage in destinations.items():
                attempted.append((target, stage))
                if target.exists():
                    target.rename(stage / 'previous')
                (stage / 'ready').rename(target)
        except (OSError, KeyboardInterrupt):
            for target, stage in reversed(attempted):
                ready, previous = stage / 'ready', stage / 'previous'
                if not ready.exists():
                    target.rename(ready)
                if previous.exists():
                    previous.rename(target)
            raise


def plot_calls(config, summary, context, run, *, ticks, render=None, paper_format='svg',
               speedup_limits=None, version=None):
    """按同轮汇总画每调用耗时及各候选相对基线的加速比。主题决定档位与分图。"""
    from vecorge_plot import Axis, Details, Style
    from .config import (by_bench, configuration, detail_fields, expand, paragraphs,
                         series_styles, table, text, time_unit)

    groups = summary['groups']
    sizes = [group['points'] for group in groups]
    candidates = tuple(groups[0]['median_speedup'])
    methods = (summary['baseline'], *candidates)
    benchmark = context['benchmark']
    with configuration(config / 'plot.toml') as data:
        keys = {'style', 'series', 'axes', 'detail'}
        variables = detail_fields(context)
        if version is not None:
            keys.add('implementations')
            variables['implementation'] = by_bench(data['implementations'], version, 'implementations')
        table(data, keys, 'plot')
        style = Style(**data['style'])
        series = series_styles(data, methods)
        # 论文版也显示图例，只允许代入公开的实现名。
        labels = {'implementation': variables['implementation']} if version is not None else {}
        for method, info in series.items():
            info['label'] = expand(info['label'], labels, f'series.{method}.label')
        axes = table(data['axes'], ('x_label', 'latency_label', 'speedup_label', 'time_unit',
                                    'latency_scale', 'speedup_scale'), 'axes')
        x_axis = Axis(by_bench(axes['x_label'], benchmark, 'axes.x_label'), 'log2', ticks=ticks)
        unit, divisor = time_unit(axes['time_unit'])
        latency = expand(axes['latency_label'], {'unit': unit}, 'axes.latency_label', required=True)
        speedup = text(axes['speedup_label'], 'axes.speedup_label')
        titles = ('title',) if 'title' in data['detail'] else ('latency_title', 'speedup_title')
        detail = table(data['detail'], (*titles, 'context', 'notes'), 'detail')
        conditions = paragraphs(detail['context'], variables, 'detail.context')
        notes = () if detail['notes'] == [] else paragraphs(detail['notes'], variables, 'detail.notes')

        panels = []
        for name, label, selected, metric, scale, limits, reference in (
            ('latency', latency, methods, 'ns_per_point', lambda size: size / divisor, None, None),
            ('speedup', speedup, candidates, 'speedup', None, speedup_limits, 1),
        ):
            key = 'title' if 'title' in detail else name + '_title'
            title = by_bench(detail[key], benchmark, f'detail.{key}')
            details = Details(expand(title, variables, key), conditions, notes)
            lines = [series_from_summary(groups, method, metric, series[method], scale=scale)
                     for method in selected]
            panels.append(Panel(name, lines, x_axis, Axis(label, axes[name + '_scale'], limits), details, reference))
        return save_plots(run, sizes, panels, style=style, render=render, paper_format=paper_format)
