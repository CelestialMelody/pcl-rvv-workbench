"""从同一批原始样本的统计生成数学核报告、论文版和详版图。"""
from dataclasses import replace
from functools import partial
from pathlib import Path

from vecorge_console import Report, Table

from methods import BENCHMARKS, COMPARISON, KERNELS, METHODS, reference_for

CONFIG = Path(__file__).resolve().parents[1] / 'config'
RECOMMENDED = 'rvv-split'
LATENCY_METHODS = (METHODS[0], RECOMMENDED)
SPEEDUP_METHODS = METHODS[1:]


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 7, "detail": 5},
                       labels={"methods": tuple(KERNELS)})


def report(summary, context, text, *, detail=False):
    notes = text["notes"]
    board, build = context['board'], context['build']
    reference = reference_for(context['benchmark'])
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
                         if path.endswith('/experiment/atan2_coefficients.hpp')), 'unrecorded')
    return Report(text["title"], [
        ('run', context['run_id']),
        ('board / CPU / VLEN', f'{board["model"]} / {board["cpu"]} / {board["vlen_bits"]} bits'),
        ('kernel', board['kernel']),
        *([('glibc', board['runtime']['glibc_version'])] if 'runtime' in board else []),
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
    from util.lib.python.perf.plotting import (Panel, save_plots,
                                              series_from_summary)

    table(config, ('axes', 'detail', 'style', 'series', 'plot'), 'plot configuration')
    style = Style(**config['style'])
    groups = summary['groups']
    sizes = [group['points'] for group in groups]
    scope = context['benchmark']
    axes = table(config['axes'], BENCHMARKS, 'axes')
    x_axis = Axis(by_bench(axes, scope, 'axes'), 'log2', ticks=[(size, f'{size:,}') for size in sizes])
    styles = series_styles(config, tuple(KERNELS))
    detail = table(config['detail'], ('title', 'context', 'notes'), 'detail')
    fields = detail_fields(context)
    fields['benchmark_title'] = by_bench(detail['title'], scope, 'detail.title')
    detail_context = paragraphs(detail['context'], fields, 'detail.context')
    notes = paragraphs(detail['notes'], fields, 'detail.notes')

    # 不允许配置把同轮普通基线与相对参考方法的诊断互换。
    metrics = {'baseline-latency': 'ns_per_point', 'baseline-speedup': 'speedup'}
    plots = table(config['plot'], metrics, 'plot')
    panels = []
    for name, metric in metrics.items():
        keys = {'methods', 'comparison', 'title', 'metric', 'y_label', 'y_scale'}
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
        if scope == BENCHMARKS[0]:
            methods = strings(options['methods'], f'plot.{name}.methods')
            expected = LATENCY_METHODS if metric == 'ns_per_point' else SPEEDUP_METHODS
        else:
            methods = strings(options['comparison'], f'plot.{name}.comparison')
            expected = COMPARISON if metric == 'ns_per_point' else COMPARISON[1:]
        if methods != expected:
            raise ValueError('unexpected series order')
        for method in methods:
            series.append(series_from_summary(groups, method, metric, styles[method], scale=scale))
        y_axis = Axis(label, options['y_scale'])
        title = expand(options['title'], fields, f'plot.{name}.title')
        panels.append(Panel(name, series, x_axis, y_axis,
                            Details(title, detail_context, notes), options.get('reference')))
    lanes = context['board']['vlen_bits'] * 2 // 32
    output, papers = save_plots(run, sizes, panels, style=style, paper_format='svg',
                                render=partial(_draw_comparison, lanes=lanes))
    # 发布文件去除导出时间和路径数据行尾的多余空白。
    for paper in papers:
        lines = paper.read_text(encoding='utf-8').splitlines()
        paper.write_text(''.join(line.rstrip() + '\n' for line in lines
                                 if not line.lstrip().startswith('<dc:date>')), encoding='utf-8')
    return output, papers


def _draw_comparison(stem, sizes, series, *, x_axis, y_axis, reference, details, style, lanes):
    """耗时沿用公共双图。分组图把各个方法横向错开，表格与点列共用横坐标。"""
    from util.lib.python.perf.plotting import save_boundary_scaling_plot

    # 非二次幂密集档位无法在公共双图中完整展示，也用等距离散分组。
    latency = reference is None
    boundary = [n for n in sizes if n <= 2 * lanes + 1]
    powers = [n for n in sizes if n.bit_count() == 1]
    if (latency and len(series) == 2 and 0 < len(boundary) <= 9 and 2 <= len(powers) <= 9
            and set(boundary + powers) == set(sizes)):
        return save_boundary_scaling_plot(stem, sizes, series, x_axis=x_axis, y_axis=y_axis,
                                          reference=reference, details=details, style=style, lanes=lanes)

    from vecorge_plot import ValueTable, save_grouped_point_plot

    if y_axis.scale == 'linear':
        peak = max(max(line.bounds[1]) for line in series)
        y_axis = replace(y_axis, limits=(0, max(peak, reference or 0) * 1.08))
    table = ValueTable('.3g' if latency else '.2f', emphasis=(len(series)-1,))
    return save_grouped_point_plot(
        stem, [f'{n:,}' for n in sizes], series, x_label=x_axis.label, y_axis=y_axis,
        reference=reference, table=table, max_columns=10, details=details, style=style,
    )

# 文件说明见 doc/mirror/topic/common/rvv-math/atan2/perf/util/presentation.py.md。
