"""从一批 DOTMOD 的配对样本生成终端报告、论文版和详版折线图。

由根目录的 make report、make report-detail 或 make plot TOPIC=recognition/dotmod 调用。
"""

from pathlib import Path
import tomllib

from vecorge_console import Cell, Report, Table

CONFIG = Path(__file__).resolve().parents[1] / 'config'


def report_notes():
    return (
        'Timed interval: output clear and one complete detectTemplates call per iteration.',
        'Both modes reuse response storage within each call. Ratios use paired rounds.',
        'Inputs: 4:3 synthetic maps, 24x16 templates, 8 templates, 2 modalities, bin size 1, threshold 0.9.',
    )


def _speedup(ratio):
    tone = 'positive' if ratio > 1 else 'negative' if ratio < 1 else None
    return Cell(f'{ratio:.5g}x', tone)


def _ms_per_call(value, width):
    return value * width / 1_000_000


def report(summary, context, notes, *, detail=False):
    board = context['board']
    build = context['build']
    base = summary['baseline']
    rows, pairs = [], []
    for group in summary['groups']:
        width = group['points']
        output = context['output_checks'][str(width)]
        shape = f'{width}x{output["image_height"]}'
        values = group['median_ns_per_point']
        ratios = [r['speedup']['rvv'] for r in group['rounds']]
        rows.append((shape, group['round_count'], output['detections'],
                     f'{_ms_per_call(values[base], width):.6g}', f'{_ms_per_call(values["rvv"], width):.6g}',
                     _speedup(group['median_speedup']['rvv']), f'{min(ratios):.5g}x..{max(ratios):.5g}x'))
        if detail:
            for row in group['rounds']:
                values = row['ns_per_point']
                pairs.append((shape, row['round'], f'{_ms_per_call(values[base], width):.6g}',
                              f'{_ms_per_call(values["rvv"], width):.6g}', _speedup(row['speedup']['rvv'])))

    tables = [Table('Summary (medians and paired range)',
                    ('image', 'rounds', 'detections', 'auto ms/call', 'RVV ms/call', 'auto/RVV', 'min..max'),
                    rows, right=(1, 2, 3, 4, 5, 6))]
    if detail:
        tables.append(Table('Paired rounds', ('image', 'round', 'auto ms/call', 'RVV ms/call', 'auto/RVV'),
                            pairs, right=(1, 2, 3, 4)))

    start, end = board['environment'], board['environment_end']
    temperatures = [max(e['temperatures_millic'].values(), default=None) for e in (start, end)]
    return Report('DOTMOD template detection', [
        ('run', context['run_id']),
        ('board', board['model']),
        ('CPU / kernel', f'{board["cpu"]} / {board["kernel"]}'),
        ('hardware VLEN', f'{board["vlen_bits"]} bits'),
        ('governor start/end', f'{start["governor"]} / {end["governor"]}'),
        ('kHz start/end', f'{start["frequency_khz"]} / {end["frequency_khz"]}'),
        ('max temp C start/end', ' / '.join('n/a' if t is None else f'{t / 1000:g}' for t in temperatures)),
        ('compiler', build['compiler']),
        ('build flags', ' '.join(build['flags'])),
        ('PCL revision', build['pcl_revision'] + (' (dirty)' if build['pcl_dirty'] else '')),
        ('sampling', f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup calls per sample'),
        ('round order', 'auto, RVV in odd rounds / RVV, auto in even rounds'),
    ], tables, notes)


def plot(summary, context, run):
    from vecorge_plot import Axis, Details, Style
    from util.lib.python.perf.plotting import Panel, save_plots, series_from_summary

    with (CONFIG / 'plot.toml').open('rb') as stream:
        config = tomllib.load(stream)
    style = Style(**config['style'])
    groups = summary['groups']
    widths = [group['points'] for group in groups]
    ticks = [(width, str(width)) for width in widths if len(widths) <= 5 or width.bit_count() == 1]
    x_axis = Axis(config['axes']['x_label'], 'log2', ticks=ticks or None)
    base = summary['baseline']
    detail_context = (
        f'{context["board"]["model"]} | CPU {context["board"]["cpu"]} | Run {context["run_id"]}',
        f'{context["rounds"]} rounds | {context["iterations"]} timed calls and '
        f'{context["warmup"]} warmup calls per sample',
    )
    notes = ('Markers show medians. Whiskers span the observed range across rounds.',)
    panels = []
    for name, methods, metric, title, reference, scale in (
        ('latency', (base, 'rvv'), 'ns_per_point', 'DOTMOD detection latency', None,
         lambda width: _ms_per_call(1, width)),
        ('speedup', ('rvv',), 'speedup', 'DOTMOD paired detection speedup', 1, None),
    ):
        series = [series_from_summary(groups, method, metric, config['series'][method], scale=scale)
                  for method in methods]
        y_axis = Axis(config['axes'][name + '_label'], 'log10' if name == 'latency' else 'linear')
        panels.append(Panel(name, series, x_axis, y_axis, Details(title, detail_context, notes), reference))
    return save_plots(run, widths, panels, style=style)
