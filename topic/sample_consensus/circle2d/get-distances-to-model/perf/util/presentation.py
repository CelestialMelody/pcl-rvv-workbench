"""采集、归档和离线命令共用的表格与图。配置只改变展示。
见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/util/presentation.py.md。
"""
from pathlib import Path

from vecorge_console import Report, Table
from util.lib.python.perf import config as cfg
from util.lib.python.perf.plotting import Panel, save_plots, series_from_summary

CONFIG = Path(__file__).resolve().parents[1] / 'config'
BASE = 'compiler-auto-vec'
METHODS = (BASE, 'fields', 'segment', 'source')


def load_report_text(benchmark):
    return cfg.load_report(CONFIG, benchmark, columns={'summary': 8, 'detail': 5, 'scale': 9, 'direct': 5, 'counters': 6},
                           labels={'methods': METHODS, 'diagnostic': ('note',),
                                   'context': ('board', 'cpu', 'input', 'compiler', 'flags', 'warmup')})


def method_keys(summary, context):
    if 'archive' in context:
        return {k: k for k in (BASE, 'fields', 'segment')}
    variant = {'v1': 'fields', 'v2': 'segment', 'pcl': 'source'}[context['build']['topic_version']]
    return {BASE: BASE, 'rvv': variant}


def report(summary, context, text, *, detail=False):
    keys = method_keys(summary, context)
    rows, pairs = [], []
    for g in summary['groups']:
        size = g['points']
        for key, label in keys.items():
            method = text['methods'][label]
            elapsed = g['median_ns_per_point'][key] * size / 1000
            ratios = [row['speedup'][key] for row in g['rounds']] if key != BASE else [1.]
            speed = g['median_speedup'][key] if key != BASE else 1.
            rows.append((size, context['inliers_by_size'][str(size)], g['iterations'], g['round_count'],
                         method, f'{elapsed:.6f}', f'{speed:.4f}', f'{min(ratios):.4f}..{max(ratios):.4f}'))
            if detail:
                for row in g['rounds']:
                    ratio = row['speedup'][key] if key != BASE else 1.
                    pairs.append((size, row['round'], method,
                                  f"{row['ns_per_point'][key] * size / 1000:.6f}", f'{ratio:.6f}'))
    tables = [Table(*text['summary'], rows, right=(0, 1, 2, 3, 5, 6, 7))]
    if detail:
        tables.append(Table(*text['detail'], pairs, right=(0, 1, 3, 4)))
    board, build = context['board'], context['build']
    labels = text['context']
    values = dict(board=board['model'], cpu=f"{board['cpu']} / {board['vlen_bits']} bits",
                  input=context['benchmark'], compiler=build['compiler'], flags=' '.join(build['flags']),
                  warmup=str(context['warmup']))
    # 固定私有键名，交给公共发布器剔除。
    metadata = [('run', context['run_id']), ('PCL revision', build['pcl_revision'])]
    metadata.extend((labels[k], v) for k, v in values.items())
    return Report(text['title'], metadata, tables, text['notes'])


def render(stem, sizes, series, *, x_axis, y_axis, reference, details, style):
    """两个候选各占一侧，避免近似点重叠。时间图在两侧复用同一通用基线。"""
    from vecorge_plot import PlotPanel, save_two_panel_plot

    panels = []
    for candidate in series[-2:]:
        lines = [series[0], candidate] if reference is None else [candidate]
        panels.append(PlotPanel(range(len(sizes)), lines, x_axis, candidate.label, connect=False))
    return save_two_panel_plot(stem, *panels, y_axis=y_axis, reference=reference,
                               details=details, style=style)


def plot(summary, context, run):
    from vecorge_plot import Axis, Details, Style

    groups = summary['groups']
    sizes = [g['points'] for g in groups]
    keys = method_keys(summary, context)
    archived = 'archive' in context
    with cfg.configuration(CONFIG / 'plot.toml') as data:
        cfg.table(data, ('series', 'axes', 'style', 'detail', 'comparison'), 'plot')
        styles = cfg.series_styles(data, METHODS)
        style = Style(**data['style'])
        axes = cfg.table(data['axes'], ('x_label', 'latency_label', 'latency_scale', 'time_unit',
                                        'speedup_label', 'speedup_scale', 'x_scale'), 'axes')
        unit, divisor = cfg.time_unit(axes['time_unit'])
        if '{unit}' not in axes['latency_label']:
            raise ValueError('latency_label needs {unit}')
        latency = cfg.expand(axes['latency_label'], {'unit': unit}, 'latency_label')
        speedup = cfg.text(axes['speedup_label'], 'speedup_label')
        detail = cfg.table(data['detail'], ('title', 'context', 'notes'), 'detail')
        fields = dict(cfg.detail_fields(context), benchmark=context['benchmark'])
        details = Details(cfg.expand(detail['title'], fields, 'title'),
                          cfg.paragraphs(detail['context'], fields, 'context'),
                          cfg.paragraphs(detail['notes'], fields, 'notes'))
        positions = list(range(len(sizes))) if archived else sizes
        ticks = [(x, f'{n:,}') for x, n in zip(positions, sizes)]
        if not archived and len(sizes) > 5:
            ticks = ticks[::2] + ([ticks[-1]] if len(sizes) % 2 == 0 else [])
        if axes['x_scale'] not in ('linear', 'log2', 'log10'):
            raise ValueError('unknown x_scale')
        x_axis = Axis(cfg.text(axes['x_label'], 'x_label'), 'linear' if archived else axes['x_scale'],
                      ticks=ticks)
        panels = [
            Panel('latency', [series_from_summary(groups, k, 'ns_per_point', styles[v],
                                                  scale=lambda n: n / divisor) for k, v in keys.items()],
                  x_axis, Axis(latency, axes['latency_scale']), details),
            Panel('speedup', [series_from_summary(groups, k, 'speedup', styles[v])
                              for k, v in keys.items() if k != BASE], x_axis,
                  Axis(speedup, axes['speedup_scale']), details, 1),
        ]
        output, figures = save_plots(run, sizes, panels, style=style,
                                     render=render if archived else None, paper_format='svg')
        # SVG 的路径坐标以换行分隔，去掉行末空格，保持随文文件可直接重放。
        for path in output.glob('*/*.svg'):
            svg = path.read_text(encoding='utf-8')
            path.write_text(''.join(line.rstrip() + '\n' for line in svg.splitlines()), encoding='utf-8')
        return output, figures
