"""从 FPFH 的同一份配对汇总生成终端报告及两版折线图。

由 make report、make report-detail 或 make plot TOPIC=features/fpfh 调用。
"""

from pathlib import Path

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


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 6, "detail": 5})


def report(summary, context, text, *, detail=False):
    notes = text["notes"]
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

    tables = [Table(*text["summary"], rows, right=(0, 1, 2, 3, 4, 5))]
    if detail:
        tables.append(Table(*text["detail"], pairs, right=(0, 1, 2, 3, 4)))
    return Report(text["title"], [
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
    from util.lib.python.perf.plotting import plot_calls

    groups = summary['groups']
    sizes = [group['points'] for group in groups]
    ticks = [(size, str(size)) for size in sizes] if len(sizes) <= 12 else None
    return plot_calls(CONFIG, summary, context, run, ticks=ticks or None,
                      paper_format='png')


# 文件说明见 doc/mirror/topic/features/fpfh/perf/util/presentation.py.md。
