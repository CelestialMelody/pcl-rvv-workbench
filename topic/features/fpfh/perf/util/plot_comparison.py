"""从三程序同轮实板样本按通用 C++ 基线复算 FPFH 加速比并导出对照图。

从工作台根运行，三个输入为顺序读取、分散读取和默认箱数补测的批次目录。
输出保留论文版、详版及用于复核的逐点数据。
文件说明见 doc/mirror/topic/features/fpfh/perf/util/plot_comparison.py.md。
"""

from argparse import ArgumentParser
from collections import defaultdict
from dataclasses import dataclass
from math import ceil, isclose
from pathlib import Path
from statistics import median
import csv
import json
import sys

from vecorge_plot import Axis, Details, PlotPanel, Style, save_two_panel_plot

ROOT = Path(__file__).resolve().parents[5]
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.board import sample_plan
from util.lib.python.perf.plotting import series_from_bounds

METHODS = ('compiler-auto-vec', 'rvv-default-only', 'rvv-unified-bins')
ORDINARY, ORIGINAL, CURRENT = METHODS
RATIOS = {
    'ordinary_over_original': ORIGINAL,
    'ordinary_over_current': CURRENT,
}
DEFAULT = (11, 11, 11)
STYLE = Style(font_size=9, tick_font_size=8, legend_font_size=8.5,
              title_font_size=13, line_width=1.25, marker_size=3.7)
ORIGINAL_STYLE = dict(label='11/11/11 dispatch', color='#46576d', marker='o')
CURRENT_STYLE = dict(label='Register accumulation', color='#0072b2', marker='s')
SHAPE_STYLES = {
    (7, 5, 9): dict(label='7/5/9', color='#0072b2', marker='o'),
    (10, 11, 12): dict(label='10/11/12', color='#d55e00', marker='s'),
    (17, 33, 19): dict(label='17/33/19', color='#009e73', marker='^'),
}


@dataclass(frozen=True)
class Point:
    bins: tuple[int, int, int]
    order: str
    neighbors: int
    run: str
    rounds: int
    iterations: int
    warmup: int
    ratios: dict[str, tuple[float, float, float]]


def read_json(path):
    return json.loads(path.read_text())


def shape_label(bins):
    return '/'.join(map(str, bins))


def bounds(values):
    return median(values), min(values), max(values)


def read_run(run):
    """按实际轮换顺序从原始样本配对，并核对同一批已有汇总。"""
    build = read_json(run / 'build.json')
    digests = tuple(build['artifacts'][m]['elf_sha256'] for m in METHODS)
    groups = {}
    for path in sorted(run.glob('*/*/context.json')):
        context = read_json(path)
        if (context['status'] != 'complete' or tuple(context['methods']) != METHODS):
            raise ValueError(f'incomplete or unexpected sampling plan: {path}')
        board = context['board']
        if board['vlen_bits'] != 256 or board['cpu'] != 4:
            raise ValueError(f'unexpected board configuration: {path}')
        if tuple(board['artifact_sha256'][m] for m in METHODS) != digests:
            raise ValueError(f'board binaries differ from the archived build: {path}')
        bins = tuple(context['bins'])
        order = context['row_order']
        pairs = defaultdict(dict)
        raw = (path.parent / 'sample.jsonl').read_text().splitlines()
        expected = sample_plan(context['sizes'], context['rounds'], METHODS)
        for line, (n, round_no, method) in zip(raw, expected, strict=True):
            record = json.loads(line)
            program_method = ORDINARY if method == ORDINARY else 'rvv'
            actual = (record['benchmark'], tuple(record['bins']), record['row_order'],
                      record['points'], record['round'], record['method'],
                      record['iterations'], record['warmup'])
            planned = ('weighted_spfh', bins, order, n, round_no, program_method,
                       context['iterations'], context['warmup'])
            if actual != planned or type(record['total_ns']) is not int or record['total_ns'] <= 0:
                raise ValueError(f'invalid sample for {planned}: {path}')
            per_round = pairs[n, round_no]
            if method in per_round:
                raise ValueError(f'duplicate sample for {n}, {round_no}, {method}')
            per_round[method] = record['total_ns']
        summary = read_json(path.parent / 'summary.json')
        stored = {group['points']: group for group in summary['groups']}
        points = {}
        for n in context['sizes']:
            values = {name: [] for name in RATIOS}
            for round_no in range(1, context['rounds'] + 1):
                times = pairs[n, round_no]
                if set(times) != set(METHODS):
                    raise ValueError(f'incomplete round for {n}, {round_no}: {path}')
                for name, candidate in RATIOS.items():
                    values[name].append(times[ORDINARY] / times[candidate])
            ratios = {name: bounds(v) for name, v in values.items()}
            for name, candidate in RATIOS.items():
                saved_rounds = [r['speedup'][candidate] for r in stored[n]['rounds']]
                saved = (stored[n]['median_speedup'][candidate], min(saved_rounds), max(saved_rounds))
                if not all(isclose(actual, expected, rel_tol=1e-12)
                           for actual, expected in zip(ratios[name], saved, strict=True)):
                    raise ValueError(f'paired statistics differ from stored summary at {n}: {path}')
            points[n] = Point(bins, order, n, run.name, context['rounds'],
                              context['iterations'], context['warmup'], ratios)
        key = bins, order
        if key in groups:
            raise ValueError(f'duplicate profile in {run}: {key}')
        groups[key] = points
    if not groups:
        raise ValueError(f'no completed measurement profiles in {run}')
    return groups, digests


def select_default(primary, extra, order):
    # Reuse the main scattered sweep for its repeated 256/512 entries. The
    # remaining missing sizes come from the supplemental measurement.
    points = extra[DEFAULT, order] | primary[DEFAULT, order]
    sizes = (2, 4, 8, 16, 32, 64, 128, 256, 512)
    if set(points) != set(sizes):
        raise ValueError(f'expected all nine default-bin sizes for {order}')
    return [points[n] for n in sizes]


def emit_series(points, ratio, appearance, figure, panel, audit):
    data = []
    for point in points:
        observed = point.ratios[ratio]
        data.append(observed)
        audit.append(dict(figure=figure, panel=panel, ratio=ratio,
                          bins=shape_label(point.bins), order=point.order,
                          neighbors=point.neighbors, run=point.run,
                          rounds=point.rounds, iterations=point.iterations, warmup=point.warmup,
                          median=observed[0], low=observed[1], high=observed[2]))
    return series_from_bounds(data, appearance)


def size_axis(sizes):
    return Axis('Neighbor entries', scale='log2', ticks=[(n, str(n)) for n in sizes])


def y_ticks(values):
    return [(v, f'{v:g}') for v in values]


def build_figures(sequential, scattered, extra, output):
    audit = []
    default_by_order = {
        'sequential': select_default(sequential, extra, 'sequential'),
        'scattered': select_default(scattered, extra, 'scattered'),
    }
    all_points = [p for groups in (sequential, scattered, extra)
                  for profile in groups.values() for p in profile.values()]
    upper = ceil(max(p.ratios[ratio][2] for p in all_points
                     for ratio in ('ordinary_over_current', 'ordinary_over_original')))
    ordinary_axis = Axis('Speedup vs compiler auto-vec (×)', limits=(0, upper + 0.10),
                         ticks=y_ticks(range(upper + 1)))
    note = 'Markers: median of paired per-round ratios. Whiskers: observed min–max. Dashed line: 1×.'
    board = 'Milk-V Jupiter | CPU 4 | VLEN 256 | 6 paired rounds'
    figures = []

    # Same single scale as the former table. Separate narrow and wide profiles
    # so every categorical tick is legible at the report width.
    figure = 'current-speedup-by-bins'
    panels = []
    for name, shapes, title in (
            ('narrow', ((1, 1, 1), (1, 1, 2), (1, 2, 3), (2, 2, 2), (3, 3, 3), (4, 4, 4)), 'a  Narrow segments'),
            ('wide', ((7, 5, 9), DEFAULT, (17, 33, 19)), 'b  Wider segments')):
        points = [sequential[shape, 'sequential'][32] for shape in shapes]
        positions = list(range(len(points)))
        lines = [emit_series(points, ratio, appearance, figure, name, audit)
                 for ratio, appearance in (('ordinary_over_original', ORIGINAL_STYLE),
                                           ('ordinary_over_current', CURRENT_STYLE))]
        axis = Axis('Bins (f1/f2/f3)', ticks=list(zip(positions, map(shape_label, shapes), strict=True)))
        panels.append(PlotPanel(positions, lines, axis, title, connect=False))
    figures.append((figure, panels, ordinary_axis, Details('FPFH weighting speedup at 32 neighbors',
                    (board, 'Sequential rows | 2048 timed calls, 512 warmup calls per sample'),
                    (note, '11/11/11 dispatch uses specialized RVV for that shape and general C++ otherwise.'))))

    # Across scale, keep both the original specialization and the new kernel
    # on the same ordinary C++ baseline.
    figure = 'default-cumulative-speedup'
    panels = []
    for order, title in (('sequential', 'a  Sequential rows'), ('scattered', 'b  Scattered rows')):
        points = default_by_order[order]
        sizes = [p.neighbors for p in points]
        lines = [emit_series(points, ratio, appearance, figure, order, audit)
                 for ratio, appearance in (('ordinary_over_original', dict(ORIGINAL_STYLE, label='11/11/11 specialized RVV')),
                                           ('ordinary_over_current', CURRENT_STYLE))]
        panels.append(PlotPanel(sizes, lines, size_axis(sizes), title))
    condition = 'Default 11/11/11 | sequential: 2048/512 calls at 4, 32, 128; other sizes and scattered: 1024/256.'
    duplicate = 'Scattered 256 and 512 use the main sweep; repeated observations remain in the supplement.'
    figures.append((figure, panels, ordinary_axis, Details('Default bins: speedup over compiler auto-vec',
                    (board, condition), (note, duplicate))))

    figure = 'nondefault-cumulative-speedup'
    panels = []
    for groups, order, title, shapes, sizes in (
            (sequential, 'sequential', 'a  Sequential rows', ((7, 5, 9), (17, 33, 19)), [4, 32, 128]),
            (scattered, 'scattered', 'b  Scattered rows', tuple(SHAPE_STYLES), [4, 32, 128, 256, 512])):
        lines = [emit_series([groups[shape, order][n] for n in sizes], 'ordinary_over_current',
                             SHAPE_STYLES[shape], figure, order, audit)
                 for shape in shapes]
        panels.append(PlotPanel(sizes, lines, size_axis(sizes), title))
    figures.append((figure, panels, ordinary_axis, Details('Non-default bins: speedup over compiler auto-vec',
                    (board, 'Sequential: 2048 timed/512 warmup calls; scattered: 1024/256.'),
                    (note, 'Curves show only the measured profiles in each panel.'))))

    output.mkdir(parents=True, exist_ok=True)
    for name, panels, axis, details in figures:
        for edition, annotation in (('paper', None), ('detail', details)):
            save_two_panel_plot(output / 'plot' / edition / name, *panels,
                                y_axis=axis, reference=1, details=annotation, style=STYLE)
    with (output / 'plot-points.tsv').open('w', newline='') as stream:
        writer = csv.DictWriter(stream, fieldnames=list(audit[0]), delimiter='\t')
        writer.writeheader()
        writer.writerows(audit)
    print(f'Exported {len(figures)} paper/detail figure sets from {len(audit)} series points')


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--sequential', required=True, type=Path)
    parser.add_argument('--scattered', required=True, type=Path)
    parser.add_argument('--default-extra', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    sequential, first = read_run(args.sequential)
    scattered, second = read_run(args.scattered)
    extra, third = read_run(args.default_extra)
    if not first == second == third:
        raise ValueError('the three runs must have identical measured executables')
    build_figures(sequential, scattered, extra, args.output)


if __name__ == '__main__':
    main()
