"""由主题 Makefile 调用，采样、复算并导出 PointXYZI 平面公开计数结果。

说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/perf/util/workflow.py.md。
"""
from functools import partial
from pathlib import Path
import sys

from vecorge_console import Cell, Report, Table
from util.lib.python.perf.workflow import BoardWorkflow, ROOT, record_build, record_dependency

TOPIC = 'sample_consensus/plane/count-within-distance'
CONFIG = Path(__file__).resolve().parents[1] / 'config'
METHODS = ('compiler-auto-vec', 'rvv')
VERSIONS = ('v1', 'v2', 'v3', 'pcl')
# These recorded identifiers belong to the earlier numbering of this same
# patch series. Read them from preserved run contexts without rewriting raw data.
RECORDED_VERSIONS = {'v7': 'v1', 'v8': 'v2', 'v9': 'v3'}


def display_version(build):
    recorded = build['topic_version']
    return RECORDED_VERSIONS.get(recorded, recorded)


def implementation_key(build):
    version = display_version(build)
    if version == 'v1' and not build.get('wide_comparison'):
        return 'historical'
    return version


BENCHMARKS = ('identity', 'ordered-subset', 'shuffled-subset', 'boundary-mixed', 'axis-identity', 'axis-adjacent-swap')


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(sizes) != len(set(sizes)) or any(not 1 <= n <= 2**20 for n in sizes):
        raise ValueError('BOARD_SIZES must list distinct index counts in 1..1048576')
    return sizes


def build_evidence(version, args, run):
    module = Path('sample_consensus/include')
    declaration = module / 'pcl/sample_consensus/sac_model_plane.h'
    implementation = module / 'pcl/sample_consensus/impl/sac_model_plane.hpp'
    rvv_source = args.pcl if version == 'pcl' else args.build_dir / 'pcl-overlay'
    unit = 'bench_plane_count'
    info = record_build(args, run, f'bench_{BENCHMARK}', 'count', (unit,), rvv_include_dirs=() if version == 'pcl' else (rvv_source / module,))
    record_dependency(args.build_dir, run, 'compiler-auto-vec', unit,
                      (args.pcl / declaration, args.pcl / implementation))
    common = args.pcl / 'common/include/pcl'
    record_dependency(args.build_dir, run, 'rvv', unit, (
        rvv_source / declaration, rvv_source / implementation, common / 'rvv_point_traits.h',
        common / 'rvv_point_load.h', common / 'impl/rvv_point_load.hpp'))
    if version == 'v1':
        info['wide_comparison'] = True
    return dict(info, topic_version=version, point_type='PointXYZ' if BENCHMARK.startswith('axis-') else 'PointXYZI')


def check_outputs(rows):
    counts = {}
    for row in rows:
        size, actual, expected = row['points'], row['inliers'], row['expected_inliers']
        if (type(actual) is not int or type(expected) is not int or not 0 <= actual <= size or
                actual != expected or actual != counts.setdefault(size, expected)):
            raise ValueError(f'inlier count mismatch for {size} indices in round {row["round"]}')
        if row['cloud_points'] != size * (2 if BENCHMARK in ('ordered-subset', 'shuffled-subset') else 1):
            raise ValueError(f'cloud size mismatch for {size} indices')
    return dict(inliers_by_size={str(n): count for n, count in counts.items()})


def load_report_text(benchmark):
    from util.lib.python.perf.config import load_report

    return load_report(CONFIG, benchmark, columns={"summary": 7, "detail": 5},
                       labels={"intro": BENCHMARKS, "implementations": (*VERSIONS, "historical")})


def call_us(size):
    return size / 1000


def report(summary, context, text, *, detail=False):
    notes = (text["intro"][context["benchmark"]], *text["notes"])
    board, build = context['board'], context['build']
    counts = context['inliers_by_size']
    rows, pairs = [], []
    for group in summary['groups']:
        size = group['points']
        medians = group['median_ns_per_point']
        speedup = group['median_speedup']['rvv']
        ratios = [row['speedup']['rvv'] for row in group['rounds']]
        tone = 'positive' if speedup > 1 else 'negative' if speedup < 1 else None
        rows.append((size, counts[str(size)], group['round_count'],
                     *(f'{medians[method] * call_us(size):.6g}' for method in METHODS),
                     Cell(f'{speedup:.5g}x', tone), f'{min(ratios):.5g}x..{max(ratios):.5g}x'))
        if detail:
            for row in group['rounds']:
                pairs.append((size, row['round'], *(f'{row["ns_per_point"][method] * call_us(size):.6g}'
                               for method in METHODS), f'{row["speedup"]["rvv"]:.5g}x'))
    tables = [Table(*text["summary"], rows, right=tuple(range(7)))]
    if detail:
        tables.append(Table(*text["detail"], pairs, right=tuple(range(5))))
    start, end = board['environment'], board['environment_end']
    return Report(text["title"], [
        ('run', context['run_id']), ('version', display_version(build)),
        ('implementation', text['implementations'][implementation_key(build)]), ('board', board['model']),
        ('CPU / kernel / VLEN', f'{board["cpu"]} / {board["kernel"]} / {board["vlen_bits"]} bits'),
        ('governor start/end', f'{start["governor"]} / {end["governor"]}'),
        ('frequency kHz start/end', f'{start["frequency_khz"]} / {end["frequency_khz"]}'),
        ('compiler', build['compiler']), ('build flags', ' '.join(build['flags'])),
        ('PCL revision', build['pcl_revision']),
        ('sampling', f'{context["rounds"]} rounds, {context["iterations"]} timed and '
                     f'{context["warmup"]} warmup calls per sample'),
    ], tables, notes)


def save_dispatch_plot(stem, sizes, series, *, x_axis, y_axis, reference, details, style):
    """Show neighbouring short-call sizes separately from the large-size trend."""
    from vecorge_plot import Axis, PlotPanel, save_line_plot, save_two_panel_plot
    from util.lib.python.perf.plotting import _select_series

    short = [i for i, size in enumerate(sizes) if size <= 64]
    scaling = [i for i, size in enumerate(sizes) if size >= 64]
    options = dict(y_axis=y_axis, reference=reference, details=details, style=style)
    if len(short) < 2 or len(scaling) < 2:
        return save_line_plot(stem, sizes, series, x_axis=x_axis, **options)
    ticks = [(j, f'{sizes[i]:,}') for j, i in enumerate(short)]
    positions = list(range(len(short)))
    left = PlotPanel(positions, _select_series(series, short), Axis(x_axis.label, ticks=ticks),
                     'a  Small inputs', connect=False)
    scale_x = [sizes[i] for i in scaling]
    scale_ticks = [(n, label) for n, label in (x_axis.ticks or ()) if n in scale_x]
    if len(scale_ticks) < 2:
        scale_ticks = [(n, f'{n:,}') for n in scale_x]
    right = PlotPanel(scale_x, _select_series(series, scaling),
                      Axis(x_axis.label, 'log2', ticks=scale_ticks), 'b  Size scaling (log2)')
    return save_two_panel_plot(stem, left, right,
                               reference_label='1× (Baseline)' if reference == 1 else None, **options)


def plot(summary, context, run):
    from util.lib.python.perf.plotting import plot_calls

    groups = summary['groups']
    sizes = [group['points'] for group in groups]
    ticks = [(size, f'{size:,}') for size in sizes if size in (8, 64, 1024, 8192, 65536, 1000000)]
    output, paper_figures = plot_calls(
        CONFIG, summary, context, run, ticks=ticks if len(ticks) >= 2 else None,
        render=save_dispatch_plot, version=implementation_key(context['build']))
    # Matplotlib leaves spaces at the ends of SVG path lines. Keep the shared
    # figure data and remove those spaces before publishing the paper copies.
    for path in paper_figures:
        original = path.read_text(encoding='utf-8')
        path.write_text('\n'.join(line.rstrip() for line in original.splitlines()) + '\n', encoding='utf-8')
    return output, paper_figures


if __name__ == '__main__':
    if len(sys.argv) < 4 or sys.argv[1] not in ('v0', *VERSIONS) or sys.argv[2] not in BENCHMARKS:
        raise SystemExit('expected TOPIC_VERSION, BENCH and a board workflow action')
    version = sys.argv.pop(1)
    BENCHMARK = sys.argv.pop(1)
    workflow = BoardWorkflow(TOPIC, BENCHMARK, CONFIG, 'indices', parse_sizes,
                             partial(build_evidence, version), check_outputs,
                             sys.modules[__name__], requires_libraries=True,
                             figure_root=ROOT / 'doc' / 'topic' / TOPIC / 'img',
                             version=version, version_aliases=RECORDED_VERSIONS)
    raise SystemExit(workflow.main())
