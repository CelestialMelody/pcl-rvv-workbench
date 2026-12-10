"""从 FPFH 的同一份配对汇总生成终端报告及两版折线图。

由 make report、make report-detail 或 make plot TOPIC=features/fpfh 调用。
"""

from pathlib import Path
import tomllib

from vecorge_console import Cell, Report, Table

CONFIG = Path(__file__).resolve().parents[1] / 'config'


def _number(value):
    return 'n/a' if value is None else f'{value:.6g}'


def _maximum_temperature(values):
    return max(values.values()) / 1000 if values else None


def _call_us(ns_per_neighbor, neighbors):
    return ns_per_neighbor * neighbors / 1000


def _speedup(ratio):
    tone = 'positive' if ratio > 1 else 'negative' if ratio < 1 else None
    return Cell(f'{ratio:.5g}x', tone)


def report_notes():
    with (CONFIG / 'report.toml').open('rb') as stream:
        notes = tomllib.load(stream).get('notes')
    if not isinstance(notes, list) or any(not isinstance(line, str) or not line.strip() for line in notes):
        raise ValueError('report.toml notes must be an array of nonempty strings')
    return tuple(notes)


def report(summary, context, notes, *, detail=False):
    board = context['board']
    build = context['build']
    start, end = board['environment'], board['environment_end']
    base = summary['baseline']
    errors = context['max_abs_error']
    rows, pairs = [], []
    for group in summary['groups']:
        neighbors = group['points']
        values = group['median_ns_per_point']
        ratios = [r['speedup']['rvv'] for r in group['rounds']]
        rows.append((neighbors, group['round_count'],
                     _number(_call_us(values[base], neighbors)), _number(_call_us(values['rvv'], neighbors)),
                     _speedup(group['median_speedup']['rvv']), f'{min(ratios):.5g}x..{max(ratios):.5g}x'))
        if detail:
            for row in group['rounds']:
                values = row['ns_per_point']
                pairs.append((neighbors, row['round'], _number(_call_us(values[base], neighbors)),
                              _number(_call_us(values['rvv'], neighbors)), _speedup(row['speedup']['rvv'])))

    tables = [Table('Summary (medians and paired range)',
                    ('neighbors', 'rounds', 'auto µs/call', 'RVV µs/call', 'auto/RVV', 'min..max'),
                    rows, right=(0, 1, 2, 3, 4, 5))]
    if detail:
        tables.append(Table('Paired rounds', ('neighbors', 'round', 'auto µs/call', 'RVV µs/call', 'auto/RVV'),
                            pairs, right=(0, 1, 2, 3, 4)))
    return Report('FPFH weighted SPFH', [
        ('run', context['run_id']),
        ('board', board['model']),
        ('CPU / kernel', f'{board["cpu"]} / {board["kernel"]}'),
        ('hardware VLEN', f'{board["vlen_bits"]} bits'),
        ('governor start/end', f'{start["governor"]} / {end["governor"]}'),
        ('kHz start/end', f'{_number(start["frequency_khz"])} / {_number(end["frequency_khz"])}'),
        ('max temp C start/end', ' / '.join(
            _number(_maximum_temperature(e['temperatures_millic'])) for e in (start, end))),
        ('compiler', build['compiler']),
        ('build flags', ' '.join(build['flags'])),
        ('PCL revision', build['pcl_revision'] + (' (dirty)' if build['pcl_dirty'] else '')),
        ('sampling', f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup calls per sample'),
        ('round order', 'auto, RVV in odd rounds / RVV, auto in even rounds'),
        ('max abs bin error', f'auto {_number(errors[base])} / RVV {_number(errors["rvv"])}'),
    ], tables, notes)


def plot(summary, context, run):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.plotting import Panel, save_plots, series_from_summary

    with (CONFIG / 'plot.toml').open('rb') as stream:
        config = tomllib.load(stream)
    style = Style(**config['style'])
    groups = summary['groups']
    sizes = [group['points'] for group in groups]
    ticks = [(size, str(size)) for size in sizes] if len(sizes) <= 12 else None
    x_axis = Axis(config['axes']['x_label'], 'log2', ticks=ticks)
    base = summary['baseline']
    detail_context = (
        f'{context["board"]["model"]} | CPU {context["board"]["cpu"]} | Run {context["run_id"]}',
        f'{context["rounds"]} rounds | {context["iterations"]} timed calls and '
        f'{context["warmup"]} warmup calls per sample',
    )
    notes = ('Markers show medians. Whiskers span the observed range across rounds.',)
    panels = []
    for name, methods, metric, title, reference, scale in (
        ('latency', (base, 'rvv'), 'ns_per_point', 'FPFH weighting latency', None,
         lambda neighbors: _call_us(1, neighbors)),
        ('speedup', ('rvv',), 'speedup', 'FPFH paired weighting speedup', 1, None),
    ):
        series = [series_from_summary(groups, method, metric, config['series'][method], scale=scale)
                  for method in methods]
        y_axis = Axis(config['axes'][name + '_label'])
        panels.append(Panel(name, series, x_axis, y_axis, Details(title, detail_context, notes), reference))
    return save_plots(run, sizes, panels, style=style)
