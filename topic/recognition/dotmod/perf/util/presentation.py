"""从一批 DOTMOD 的配对样本生成终端报告、论文版和详版折线图。

由根目录的 make report、make report-detail 或 make plot TOPIC=recognition/dotmod 调用。
"""

from pathlib import Path

from vecorge_console import Cell, Report, Table

CONFIG = Path(__file__).resolve().parents[1] / 'config'


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 7, "detail": 5})


def _speedup(ratio):
    tone = 'positive' if ratio > 1 else 'negative' if ratio < 1 else None
    return Cell(f'{ratio:.5g}x', tone)


def _ms_per_call(value, width):
    return value * width / 1_000_000


def report(summary, context, text, *, detail=False):
    notes = text["notes"]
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

    tables = [Table(*text["summary"], rows, right=(1, 2, 3, 4, 5, 6))]
    if detail:
        tables.append(Table(*text["detail"], pairs, right=(1, 2, 3, 4)))

    start, end = board['environment'], board['environment_end']
    temperatures = [max(e['temperatures_millic'].values(), default=None) for e in (start, end)]
    return Report(text["title"], [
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
    from util.lib.python.perf.plotting import plot_calls

    groups = summary['groups']
    widths = [group['points'] for group in groups]
    ticks = [(width, str(width)) for width in widths if len(widths) <= 5 or width.bit_count() == 1]
    return plot_calls(CONFIG, summary, context, run, ticks=ticks or None,
                      paper_format='png')


# 文件说明见 doc/mirror/topic/recognition/dotmod/perf/util/presentation.py.md。
