"""从同一批原始样本的统计生成数学核报告、论文版和详版图。"""
from dataclasses import replace
from functools import partial
from pathlib import Path

from vecorge_console import Report, Table

from methods import ARCHIVED_METHODS, METHODS, REFERENCE, reference_method

CONFIG = Path(__file__).resolve().parents[1] / 'config'

# 保留旧图使用的原始方法名，颜色沿用对应方法。
ARCHIVED_PLOT_METHODS = {
    'compiler-auto-vec': 'compiler-auto-vec',
    'rvv-powell-5': 'rvv-deg4',
    'rvv-powell-6': 'rvv-deg5',
    'rvv-powell-8': 'rvv-deg7',
    'rvv-angle-lp-6': 'rvv-angle-lp5',
}


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 7, "detail": 5},
                       labels={"methods": (*METHODS, *ARCHIVED_METHODS)})


def report(summary, context, text, *, detail=False):
    notes = text["notes"]
    board, build = context['board'], context['build']
    reference = reference_method(summary['groups'][0]['median_ns_per_point'])
    rows, pairs = [], []
    for group in summary['groups']:
        n = group['points']
        ratios = context['reference_ratios'][str(n)]
        for method, value in group['median_ns_per_point'].items():
            observations = [round_['ns_per_point'][method] for round_ in group['rounds']]
            auto = group['median_speedup'].get(method)
            compare = ratios.get(method)
            error = context['output_checks'][str(n)][method]['max_abs_rad']
            rows.append((n, text["methods"][method], f'{value:.4g}', f'{min(observations):.4g}..{max(observations):.4g}',
                         f'{auto:.4g}x' if auto else '—',
                         f'{compare[0]:.4g}x [{compare[1]:.4g}..{compare[2]:.4g}]' if compare else '—',
                         f'{error:.4g}'))
            if detail:
                for record, ns in zip(group['rounds'], observations):
                    pairs.append((n, record['round'], text['methods'][method], f'{ns:.6g}',
                                  f'{record["speedup"].get(method, 1.0):.6g}x'))
    tables = [Table(*text["summary"], rows, right=(0, 2, 3, 4, 5, 6))]
    if detail:
        tables.append(Table(*text["detail"], pairs, right=(0, 1, 3, 4)))
    start, end = board['environment'], board['environment_end']
    # 构建记录以采样时的源码路径为键。
    source_hashes = build.get('workbench_source_sha256', {})
    coefficients = next((digest for path, digest in source_hashes.items()
                         if path.endswith(('/include/acos_coefficients.hpp', '/experiment/acos_coefficients.hpp'))), 'unrecorded')
    return Report(text["title"], [
        ('run', context['run_id']),
        ('board / CPU / VLEN', f'{board["model"]} / {board["cpu"]} / {board["vlen_bits"]} bits'),
        ('kernel', board['kernel']),
        *([('glibc', board['runtime']['glibc_version'])] if 'runtime' in board else []),
        *([('acute layout', context['acute_layout'])] if 'acute_layout' in context else []),
        ('governor and kHz start/end', f'{start["governor"]} {start["frequency_khz"]} / '
                                       f'{end["governor"]} {end["frequency_khz"]}'),
        ('compiler', build['compiler']),
        ('flags', ' '.join(build['flags'])),
        ('coefficient header fingerprint', coefficients[:12]),
        ('RVV reference method', text['methods'][reference]),
        ('sampling', f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup passes per sample'),
    ], tables, notes)


def plot(summary, context, run):
    from util.lib.python.perf.config import configuration

    with configuration(CONFIG / 'plot.toml') as config:
        return _plot_configured(summary, context, run, config)


def _plot_configured(summary, context, run, config):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.config import (by_bench, detail_fields, expand, paragraphs, series_styles,
                                             strings, table, text, time_unit)
    from util.lib.python.perf.plotting import (Panel, save_boundary_scaling_plot, save_plots,
                                              series_from_bounds, series_from_summary)

    table(config, ('axes', 'detail', 'style', 'series', 'plot', 'archived_labels'), 'plot configuration')
    style = Style(**config['style'])
    groups = summary['groups']
    sizes = [group['points'] for group in groups]
    scope = context['benchmark']
    axes = table(config['axes'], ('acos', 'acute'), 'axes')
    x_axis = Axis(by_bench(axes, scope, 'axes'), 'log2', ticks=[(size, f'{size:,}') for size in sizes])
    archived = REFERENCE not in groups[0]['median_ns_per_point']
    styles = series_styles(config, ARCHIVED_PLOT_METHODS)
    labels = table(config['archived_labels'], ARCHIVED_PLOT_METHODS, 'archived_labels')
    for method in styles:
        label = text(labels.get(method), f'archived_labels.{method}')
        if archived:
            styles[method]['label'] = label
    detail = table(config['detail'], ('title', 'context', 'notes'), 'detail')
    fields = detail_fields(context)
    fields['benchmark_title'] = by_bench(detail['title'], scope, 'detail.title')
    detail_context = paragraphs(detail['context'], fields, 'detail.context')
    notes = paragraphs(detail['notes'], fields, 'detail.notes')

    # 不允许配置把同轮普通基线与相对参考方法的诊断互换。
    metrics = {'baseline-latency': 'ns_per_point', 'baseline-speedup': 'speedup',
               'powell-count': 'reference_ratios', 'same-count': 'reference_ratios'}
    plots = table(config['plot'], metrics, 'plot')
    panels = []
    for name, metric in metrics.items():
        keys = {'methods', 'title', 'metric', 'y_label', 'y_scale'}
        keys.add('time_unit' if metric == 'ns_per_point' else 'reference')
        options = table(plots[name], keys, f'plot.{name}')
        if options['metric'] != metric:
            raise ValueError(f'plot.{name}.metric must be {metric}')
        label = text(options['y_label'], f'plot.{name}.y_label')
        scale = None
        if metric == 'ns_per_point':
            unit, divisor = time_unit(options['time_unit'])
            label = expand(label, {'unit': unit}, 'y_label', required=True)

            def scale(_):
                return 1 / divisor
        elif type(options['reference']) not in (float, int) or options['reference'] != 1:
            raise ValueError(f'plot.{name}.reference must be 1')
        series = []
        methods = strings(options['methods'], f'plot.{name}.methods')
        if len(methods) != len(set(methods)) or not set(methods) <= styles.keys():
            raise ValueError(f'plot.{name}.methods must name distinct series')
        for current in methods:
            method = ARCHIVED_PLOT_METHODS[current] if archived else current
            info = styles[current]
            if metric == 'reference_ratios':
                ratios = context['reference_ratios']
                bounds = (ratios[str(group['points'])][method] for group in groups)
                line = series_from_bounds(bounds, info)
            else:
                line = series_from_summary(groups, method, metric, info, scale=scale)
            series.append(line)
        if archived:
            label = label.replace('Powell-6', labels[REFERENCE])
        y_axis = Axis(label, options['y_scale'])
        if metric == 'speedup' and y_axis.scale == 'linear':
            peak = max(max(line.bounds[1]) for line in series)
            if peak < 20:
                ticks = [(tick, str(tick)) for tick in range(0, 21, 5)]
                y_axis = replace(y_axis, limits=(0, 20), ticks=ticks)
            else:
                y_axis = replace(y_axis, limits=(0, peak * 1.05))
        title = expand(options['title'], fields, f'plot.{name}.title')
        panels.append(Panel(name, series, x_axis, y_axis,
                            Details(title, detail_context, notes), options.get('reference')))
    lanes = context['board']['vlen_bits'] * 2 // 32
    return save_plots(run, sizes, panels, style=style, render=partial(save_boundary_scaling_plot, lanes=lanes))

# 文件说明见 doc/mirror/topic/common/rvv-math/acos/perf/util/presentation.py.md。
