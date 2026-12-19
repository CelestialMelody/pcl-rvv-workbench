"""从已保存的采样上下文和配对汇总生成 xyz 读写报告及两版折线图。

由 make report、make report-detail 或 make plot TOPIC=common/rvv-point-kernel 调用。
文件说明见 doc/mirror/topic/common/rvv-point-kernel/perf/util/presentation.py.md。
"""

from math import isfinite, log2
from pathlib import Path
import re
import tomllib

from vecorge_console import Cell, Report, Table


CONFIG = Path(__file__).parent.parent / 'config'
BENCHMARK_CONFIG_PATH = CONFIG / 'benchmarks.toml'
REPORT_TEXT_PATH = CONFIG / 'report.toml'
PLOT_CONFIG_PATH = CONFIG / 'plot.toml'

NORMALIZED_POINTS = 1024
CHART_NAMES = ('latency', f'latency-per-{NORMALIZED_POINTS}', 'speedup')
TIME_UNITS = {'ns': ('ns', 1), 'us': ('µs', 1000), 'ms': ('ms', 1e6), 's': ('s', 1e9)}
AXIS_KEYS = {'x_label', 'x_scale', 'y_scale', 'x_limits', 'y_limits', 'x_ticks', 'y_ticks'}

METHOD_LABELS = {'compiler-auto-vec': 'auto', 'field-wise': 'fields', 'segment': 'segment'}
CONTEXT_FIELDS = {
    'run', 'source', 'board', 'cpu', 'kernel', 'architecture', 'microarchitecture',
    'allowed_cpus', 'hardware_vlen', 'governor', 'frequency_khz', 'max_temperature',
    'compiler', 'build_flags', 'build_min_vlen', 'pcl_revision', 'points', 'sampling',
    'baseline', 'round_order',
}


def _has_text(value):
    return isinstance(value, str) and bool(value.strip())


def load_benchmarks():
    """按配置顺序读取测量 ID、标题和操作说明。"""
    try:
        with BENCHMARK_CONFIG_PATH.open('rb') as stream:
            descriptions = tomllib.load(stream)
        if not descriptions:
            raise ValueError('expected at least one benchmark')
        for benchmark, info in descriptions.items():
            if not isinstance(info, dict) or not all(_has_text(info.get(name)) for name in ('title', 'operation')):
                raise ValueError(f'{benchmark} must define title and operation')
    except (OSError, ValueError) as error:
        raise ValueError(f'cannot load benchmark description from {BENCHMARK_CONFIG_PATH}: {error}') from error
    return descriptions


def _benchmark_description(benchmark, context=None):
    try:
        description = load_benchmarks()[benchmark]
        if context and context.get('indexed_input'):
            info = context['indexed_input']
            point = info['point_type']
            order = info['index_order']
            size = info['point_bytes']
            description = dict(
                title=f'{point} ({size} B), {order}',
                operation=f'One pass reads XYZ from {point} ({size} B records) at {order} point IDs '
                          'using precomputed byte offsets and writes three contiguous float arrays.')
        return description
    except KeyError as error:
        raise ValueError(f'cannot load benchmark description from {BENCHMARK_CONFIG_PATH}: {error}') from error


def load_report_text(benchmark, context=None):
    """读取报告文案，检查 Context 字段、标题、列数与说明。"""
    path = REPORT_TEXT_PATH
    try:
        with path.open('rb') as stream:
            text = tomllib.load(stream)
        fields = text.get('context')
        if not isinstance(fields, dict):
            raise ValueError('context must be a table')
        for name, label in fields.items():
            if name not in CONTEXT_FIELDS:
                raise ValueError(f'unknown context field: {name}')
            if not _has_text(label):
                raise ValueError(f'context.{name} must be a nonempty string')
        for name in ('notes', 'detail_notes'):
            notes = text.get(name)
            if not isinstance(notes, list) or not notes or not all(_has_text(note) for note in notes):
                raise ValueError(f'{name} must be a nonempty list of nonempty strings')
        for name, column_count in (('compact', 6), ('detail', 5), ('summary', 6)):
            section = text.get(name)
            if not isinstance(section, dict):
                raise ValueError(f'{name} must be a table')
            if not _has_text(section.get('title')):
                raise ValueError(f'{name}.title must be a nonempty string')
            columns = section.get('columns')
            if (not isinstance(columns, list) or len(columns) != column_count
                    or not all(_has_text(column) for column in columns)):
                raise ValueError(f'{name}.columns must contain {column_count} nonempty strings')
    except (OSError, ValueError) as error:
        raise ValueError(f'cannot load report text from {path}: {error}') from error
    operation = _benchmark_description(benchmark, context)['operation']
    text['notes'] = [note.replace('{operation}', operation) for note in text['notes']]
    return text


def _source(context):
    return 'SYNTHETIC FIXTURE' if context.get('source_kind') == 'synthetic' else 'Board benchmark'


def _number(value):
    return f'{value:.5g}'


def _speedup(low, high=None):
    # 数字始终自带方向。跨过 1x 的区间使用警示色，表示观察到了两种方向。
    high = low if high is None else high
    first, last = _number(low), _number(high)
    if first == '1' and low != 1:
        first = str(low)
    if last == '1' and high != 1:
        last = str(high)
    text = f'{first}x' if low == high else f'{first}x..{last}x'
    if low > 1:
        tone = 'positive'
    elif high < 1:
        tone = 'negative'
    elif low == high == 1:
        tone = None
    else:
        tone = 'mixed'
    return Cell(text, tone)


def _methods(summary):
    return [summary['baseline'], *summary['groups'][0]['median_speedup']]


def _format_order(sequence):
    pattern = sequence
    suffix = ''
    for width in (1, len(METHOD_LABELS)):
        cycles, tail = divmod(len(sequence), width)
        cycle = sequence[:width]
        if cycles > 1 and sequence == cycle * cycles + cycle[:tail]:
            pattern = cycle
            suffix = f' ({cycles} cycles' + (f' + {tail} more' if tail else '') + ')'
            break
    return ' / '.join('>'.join(METHOD_LABELS[method] for method in order)
                      for order in pattern) + suffix


def _order_rows(orders, label):
    groups = {}
    for points, rounds in sorted(orders.items()):
        sequence = tuple(tuple(order) for _, order in sorted(rounds.items()))
        groups.setdefault(sequence, []).append(str(points))
    return [(label if len(groups) == 1 else label + ' @ ' + ', '.join(points),
             _format_order(sequence))
            for sequence, points in groups.items()]


def _context_rows(summary, context, orders, fields):
    board = context['board']
    build = context['build']
    values = {
        'run': context['run_id'], 'source': _source(context), 'board': board['model'],
        'cpu': board['cpu'], 'kernel': board['kernel'], 'architecture': board.get('arch'),
        'microarchitecture': board.get('uarch'), 'compiler': build['compiler'],
        'pcl_revision': build.get('pcl_revision'),
        'points': ', '.join(str(size) for size in context['sizes']),
        'sampling': (f"rounds/size {context['rounds']}, iterations/sample {context['iterations']}, "
                     f"warmup/sample {context['warmup']}"),
        'baseline': summary['baseline'],
    }
    if board.get('allowed_cpus'):
        values['allowed_cpus'] = ', '.join(str(cpu) for cpu in board['allowed_cpus'])
    if board.get('vlen_bits'):
        values['hardware_vlen'] = f"{board['vlen_bits']} bits"
    before, after = board.get('environment') or {}, board.get('environment_end') or {}
    if before or after:
        for key in ('governor', 'frequency_khz'):
            start, end = before.get(key), after.get(key)
            values[key] = (f"{start if start is not None else 'n/a'} -> "
                           f"{end if end is not None else 'n/a'}")
    temperatures = [max((snapshot.get('temperatures_millic') or {}).values(), default=None)
                    for snapshot in (before, after)]
    if any(value is not None for value in temperatures):
        values['max_temperature'] = ' -> '.join(
            f'{value / 1000:g}' if value is not None else 'n/a' for value in temperatures)
    flags = build.get('flags') or []
    if flags:
        values['build_flags'] = ' '.join(flags)
        march = next((flag for flag in reversed(flags) if flag.startswith('-march=')), '')
        lengths = re.findall(r'_zvl(\d+)b(?=_|$)', march)
        if lengths:
            values['build_min_vlen'] = f'{max(map(int, lengths))} bits'
    rows = []
    for name, label in fields.items():
        if name == 'round_order' and orders:
            rows.extend(_order_rows(orders, label))
        elif values.get(name) not in (None, ''):
            rows.append((label, values[name]))
    if context.get('indexed_input'):
        info = context['indexed_input']
        rows.append(('point layout', f"{info['point_type']}, {info['point_bytes']} B, XYZ at 0/4/8"))
        rows.append(('index order', f"{info['index_order']}; shuffle seed {info['seed']}"))
    return rows


def _compact_table(summary, text):
    rows = []
    for group in summary['groups']:
        times, ratios = group['median_ns_per_point'], group['median_speedup']
        rows.append((group['points'], *(_number(times[method]) for method in METHOD_LABELS),
                     _speedup(ratios['field-wise']), _speedup(ratios['segment'])))
    return Table(text['title'], tuple(text['columns']), rows, right=(0, 1, 2, 3, 4, 5))


def _detail_tables(summary, text):
    methods = _methods(summary)
    detail, totals = [], []
    for group in summary['groups']:
        points, rounds = group['points'], group['rounds']
        for sample in rounds:
            for method in methods:
                ratio = 1.0 if method == summary['baseline'] else sample['speedup'][method]
                detail.append((points, sample['round'], method, _number(sample['ns_per_point'][method]),
                               _speedup(ratio)))
        for method in methods:
            if method == summary['baseline']:
                median_ratio, ratios = 1.0, [1.0]
            else:
                median_ratio = group['median_speedup'][method]
                ratios = [sample['speedup'][method] for sample in rounds]
            totals.append((points, group['round_count'], method,
                           _number(group['median_ns_per_point'][method]),
                           _speedup(median_ratio), _speedup(min(ratios), max(ratios))))
    detail_text, summary_text = text['detail'], text['summary']
    return [
        Table(summary_text['title'], tuple(summary_text['columns']),
              totals, right=(0, 1, 3, 4, 5)),
        Table(detail_text['title'], tuple(detail_text['columns']),
              detail, right=(0, 1, 3, 4)),
    ]


def build_report(summary, context, text, *, orders=None, detail=False) -> Report:
    """默认按规模横排摘要，完整视图附逐轮结果和配对比值范围。"""
    tables = _detail_tables(summary, text) if detail else [_compact_table(summary, text['compact'])]
    notes = tuple(text['notes'])
    if detail:
        notes += tuple(text['detail_notes'])
    return Report(f"{context['topic']} | {summary['benchmark']} | {_source(context)}",
                  _context_rows(summary, context, orders, text['context']), tables, notes)


def _table(value, keys, name):
    if not isinstance(value, dict):
        raise ValueError(f'{name} must be a table')
    unknown = value.keys() - keys
    if unknown:
        raise ValueError(f'unknown field in {name}: {", ".join(sorted(unknown))}')
    return value


def _text(value, name):
    if not _has_text(value):
        raise ValueError(f'{name} must be a nonempty string')
    return value


def _paragraphs(values, substitutions, name):
    if not isinstance(values, list):
        raise ValueError(f'{name} must be an array of strings')
    return tuple(_text(value, name).format_map(substitutions) for value in values)


def _numbers(value, name):
    if value is None:
        return None
    if (not isinstance(value, list) or not value
            or any(type(number) not in (int, float) or not isfinite(number) for number in value)):
        raise ValueError(f'{name} must be an array of finite numbers')
    return tuple(value)


def _ticks(points):
    powers = all((point & (point - 1)) == 0 for point in points)
    positions = [log2(point) for point in points]
    gap = (positions[-1] - positions[0]) / (10 if powers else 5)
    chosen, last = [points[0]], positions[0]
    for point, position in zip(points[1:-1], positions[1:-1]):
        if position - last >= gap and positions[-1] - position >= gap:
            chosen.append(point)
            last = position
    if len(points) > 1:
        chosen.append(points[-1])
    return [(point, rf'$2^{{{point.bit_length() - 1}}}$' if powers else f'{point:,}') for point in chosen]


def _axis(options, dimension, label, default_ticks=None):
    from vecorge_plot import Axis

    scale = options.get(f'{dimension}_scale', 'linear')
    limits = _numbers(options.get(f'{dimension}_limits'), f'{dimension}_limits')
    ticks = _numbers(options.get(f'{dimension}_ticks'), f'{dimension}_ticks')
    return Axis(label, scale, limits, [(value, f'{value:,}') for value in ticks]
                if ticks is not None else default_ticks)


def plot(summary, context, run):
    try:
        with PLOT_CONFIG_PATH.open('rb') as stream:
            config = tomllib.load(stream)
        return _plot_configured(summary, context, run, config)
    except (OSError, KeyError, TypeError, ValueError) as error:
        raise ValueError(f'cannot plot with {PLOT_CONFIG_PATH}: {error}') from error


def _plot_configured(summary, context, run, config):
    from vecorge_plot import Details, Style
    from util.lib.python.perf.plotting import Panel, save_plots, series_from_summary

    _table(config, {'style', 'series', 'axes', 'detail', 'plots'}, 'plot configuration')
    groups = sorted(summary['groups'], key=lambda group: group['points'])
    points = [group['points'] for group in groups]
    candidates = tuple(groups[0]['median_speedup'])
    methods = (summary['baseline'], *candidates)
    style = Style(**config.get('style', {}))
    series_styles = _table(config['series'], set(methods), 'series')
    for method in methods:
        info = _table(series_styles[method], {'label', 'color', 'marker'}, f'series.{method}')
        for field in ('label', 'color', 'marker'):
            _text(info.get(field), f'series.{method}.{field}')
    axes = _table(config['axes'], AXIS_KEYS, 'axes')
    detail = _table(config.get('detail', {}), {'context', 'notes'}, 'detail')
    charts = _table(config['plots'], set(CHART_NAMES), 'plots')
    substitutions = {name: context[name] for name in ('run_id', 'rounds', 'iterations', 'warmup')}
    substitutions.update(board=context['board']['model'], cpu=context['board']['cpu'],
                         normalized_points=f'{NORMALIZED_POINTS:,}')
    info = _benchmark_description(context['benchmark'], context)
    substitutions.update(benchmark_title=info['title'], operation=info['operation'])
    run_fields = _paragraphs(detail.get('context', []), substitutions, 'detail.context')
    notes = _paragraphs(detail.get('notes', []), substitutions, 'detail.notes')
    source_label = '\nSYNTHETIC FIXTURE' if context['source_kind'] == 'synthetic' else ''
    panels = []
    for name in CHART_NAMES:
        keys = AXIS_KEYS | {'title', 'y_label', 'detail_notes'}
        if name != 'speedup':
            keys.add('time_unit')
        chart = _table(charts[name], keys, f'plots.{name}')
        options = axes | chart
        title = _text(chart.get('title'), f'plots.{name}.title').format_map(substitutions)
        ylabel = _text(chart.get('y_label'), f'plots.{name}.y_label')
        extra_notes = _paragraphs(chart.get('detail_notes', []), substitutions, f'plots.{name}.detail_notes')
        if name == 'speedup':
            reference = 1
            series = [series_from_summary(groups, method, 'speedup', series_styles[method])
                      for method in candidates]
        else:
            reference = None
            unit = _text(chart.get('time_unit'), f'plots.{name}.time_unit')
            if unit not in TIME_UNITS:
                raise ValueError(f'plots.{name}.time_unit must be ns, us, ms, or s')
            label, divisor = TIME_UNITS[unit]
            ylabel += f' ({label})'
            series = [series_from_summary(groups, method, 'ns_per_point', series_styles[method],
                                         scale=lambda n: (n if name == 'latency' else NORMALIZED_POINTS) / divisor)
                      for method in methods]
        ticks = _ticks(points) if options.get('x_scale') == 'log2' else None
        x_axis = _axis(options, 'x', _text(options.get('x_label'), 'x_label'), ticks)
        y_axis = _axis(options, 'y', ylabel + source_label)
        panels.append(Panel(name, series, x_axis, y_axis, Details(title, run_fields, notes + extra_notes), reference))
    return save_plots(run, points, panels, style=style)
