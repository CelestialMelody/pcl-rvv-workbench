"""从同一批原始样本的统计生成数学核报告、论文版和详版图。"""
from dataclasses import replace
from functools import partial
from pathlib import Path
import tomllib

from vecorge_console import Report, Table

from methods import REFERENCE, reference_method

CONFIG = Path(__file__).resolve().parents[1] / 'config'
TITLES = {'acos': 'Acos array', 'acute': '3D acute-angle array'}

# 保留旧图使用的原始方法名，颜色沿用对应方法。
ARCHIVED_PLOT_METHODS = {
    'compiler-auto-vec': 'compiler-auto-vec',
    'rvv-powell-5': 'rvv-deg4',
    'rvv-powell-6': 'rvv-deg5',
    'rvv-powell-8': 'rvv-deg7',
    'rvv-angle-lp-6': 'rvv-angle-lp5',
}


def report_notes():
    return (
        'One timed pass reads float32 columns and writes one float32 angle per element.',
        'Acos reads one column. Acute reads six and includes FMA dot, absolute value and clamp.',
        'Input generation, checks, method selection and warmup are outside the timed interval.',
        'Ratios are paired by size and round. Intervals span the observed rounds.',
    )


def report(summary, context, notes, *, detail=False):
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
            rows.append((n, method, f'{value:.4g}', f'{min(observations):.4g}..{max(observations):.4g}',
                         f'{auto:.4g}x' if auto else '—',
                         f'{compare[0]:.4g}x [{compare[1]:.4g}..{compare[2]:.4g}]' if compare else '—',
                         f'{error:.4g}'))
            if detail:
                for record, ns in zip(group['rounds'], observations):
                    pairs.append((n, record['round'], method, f'{ns:.6g}',
                                  f'{record["speedup"].get(method, 1.0):.6g}x'))
    tables = [Table('Medians and observed ranges',
                    ('elements', 'method', 'ns/element', 'time min..max',
                     'auto/method', 'ref/method [range]', 'max rad'),
                    rows, right=(0, 2, 3, 4, 5, 6))]
    if detail:
        tables.append(Table('Paired rounds', ('elements', 'round', 'method', 'ns/element', 'auto/method'),
                            pairs, right=(0, 1, 3, 4)))
    start, end = board['environment'], board['environment_end']
    # 构建记录以采样时的源码路径为键。
    source_hashes = build.get('workbench_source_sha256', {})
    coefficients = next((digest for path, digest in source_hashes.items()
                         if path.endswith('/include/acos_coefficients.hpp')), 'unrecorded')
    return Report(TITLES[context['benchmark']], [
        ('run', context['run_id']),
        ('board / CPU / VLEN', f'{board["model"]} / {board["cpu"]} / {board["vlen_bits"]} bits'),
        ('kernel', board['kernel']),
        ('governor and kHz start/end', f'{start["governor"]} {start["frequency_khz"]} / '
                                       f'{end["governor"]} {end["frequency_khz"]}'),
        ('compiler', build['compiler']),
        ('flags', ' '.join(build['flags'])),
        ('coefficient header fingerprint', coefficients[:12]),
        ('RVV reference method', reference),
        ('sampling', f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup passes per sample'),
    ], tables, notes)


def plot(summary, context, run):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.plotting import (Panel, save_boundary_scaling_plot, save_plots,
                                              series_from_bounds, series_from_summary)

    with (CONFIG / 'plot.toml').open('rb') as stream:
        config = tomllib.load(stream)
    style = Style(**config['style'])
    groups = summary['groups']
    sizes = [group['points'] for group in groups]
    scope = context['benchmark']
    x_label = '3D vector pairs per pass' if scope == 'acute' else 'Acos inputs per pass'
    x_axis = Axis(x_label, 'log2', ticks=[(size, f'{size:,}') for size in sizes])
    archived = REFERENCE not in groups[0]['median_ns_per_point']
    board = context['board']
    detail_context = (
        f'{board["model"]} | CPU {board["cpu"]} | VLEN {board["vlen_bits"]} bits',
        f'{context["rounds"]} rounds | {context["iterations"]} timed passes | '
        f'{context["warmup"]} warmup passes | {context["run_id"]}',
    )
    notes = ('Markers show medians. Whiskers span the observed range across rounds.',)
    panels = []
    for name, options in config['plot'].items():
        series = []
        metric = options['metric']
        for current in options['methods']:
            method = ARCHIVED_PLOT_METHODS[current] if archived else current
            info = config['series'][current]
            if metric == 'reference_ratios':
                ratios = context['reference_ratios']
                bounds = (ratios[str(group['points'])][method] for group in groups)
                line = series_from_bounds(bounds, info, label=method)
            else:
                line = series_from_summary(groups, method, metric, info, label=method)
            series.append(line)
        label = options['y_label'].replace('Powell-6', 'rvv-deg5') if archived else options['y_label']
        y_axis = Axis(label, options['y_scale'])
        if metric == 'speedup' and y_axis.scale == 'linear':
            peak = max(max(line.bounds[1]) for line in series)
            if peak < 20:
                ticks = [(tick, str(tick)) for tick in range(0, 21, 5)]
                y_axis = replace(y_axis, limits=(0, 20), ticks=ticks)
            else:
                y_axis = replace(y_axis, limits=(0, peak * 1.05))
        title = f'{TITLES[scope]} — {name.replace("-", " ")}'
        panels.append(Panel(name, series, x_axis, y_axis,
                            Details(title, detail_context, notes), options.get('reference')))
    lanes = board['vlen_bits'] * 2 // 32
    return save_plots(run, sizes, panels, style=style, render=partial(save_boundary_scaling_plot, lanes=lanes))

# 文件说明见 doc/mirror/topic/common/rvv-math/acos/perf/util/presentation.py.md。
