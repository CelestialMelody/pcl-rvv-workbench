"""从主题 perf/config 读取报告和绘图配置，供采集、重印和重绘使用。

说明见 doc/mirror/util/lib/python/perf/config.py.md。
"""

from contextlib import contextmanager
from string import Formatter
import tomllib

TIME_UNITS = {'ns': ('ns', 1), 'us': ('µs', 1000), 'ms': ('ms', 1_000_000), 's': ('s', 1_000_000_000)}


@contextmanager
def configuration(path):
    """配置的读取、校验和模板展开都带上实际文件名。"""
    try:
        with path.open('rb') as stream:
            data = tomllib.load(stream)
        yield data
    except (OSError, ValueError, KeyError, TypeError, IndexError, OverflowError) as error:
        reason = f'missing field {error}' if isinstance(error, KeyError) else str(error)
        raise ValueError(f'{path}: {reason}') from error


def table(value, keys, name):
    if not isinstance(value, dict):
        raise ValueError(f'{name} must be a table')
    unknown = value.keys() - set(keys)
    if unknown:
        raise ValueError(f'unknown field in {name}: {", ".join(sorted(unknown))}')
    return value


def text(value, name):
    if not isinstance(value, str) or not value.strip():
        raise ValueError(f'{name} must be a nonempty string')
    return value


def strings(values, name):
    if not isinstance(values, list) or not values:
        raise ValueError(f'{name} must be a nonempty array of strings')
    return tuple(text(value, name) for value in values)


def by_bench(value, benchmark, name):
    """单一文案可直接写字符串，多任务可按原始任务名选用。"""
    if isinstance(value, dict):
        value = value.get(benchmark)
        name = f'{name}.{benchmark}'
    return text(value, name)


def expand(template, fields, name, *, required=False):
    used = set()
    for _, key, spec, conversion in Formatter().parse(text(template, name)):
        if key is not None and (key not in fields or spec or conversion):
            raise ValueError(f'invalid placeholder in {name}: {key}')
        if key is not None:
            used.add(key)
    if required and fields.keys() - used:
        missing = ', '.join(sorted(fields.keys() - used))
        raise ValueError(f'{name} missing placeholder: {missing}')
    return template.format_map(fields)


def report_table(section, name, count, fields):
    table(section, ('title', 'columns'), name)
    title = text(section.get('title'), f'{name}.title')
    columns = strings(section.get('columns'), f'{name}.columns')
    if len(columns) != count:
        raise ValueError(f'{name}.columns must contain {count} nonempty strings')
    return title, tuple(expand(label, fields, f'{name}.columns') for label in columns)


def load_report(config, benchmark, *, columns, fields=None, labels=None, checks=None):
    """列数、可代入的字段和需要显示的标签键由写数据行的主题声明。"""
    labels = labels or {}
    with configuration(config / 'report.toml') as data:
        keys = {'title', 'notes', *columns, *labels}
        if checks:
            keys.add('checks')
            section = table(data['checks'], checks, 'checks')
            for name, variables in checks.items():
                expand(section.get(name), dict.fromkeys(variables, ''), f'checks.{name}', required=True)
        table(data, keys, 'report')
        data['title'] = by_bench(data.get('title'), benchmark, 'title')
        data['notes'] = strings(data.get('notes'), 'notes')
        for name, count in columns.items():
            data[name] = report_table(data[name], name, count, fields or {})
        for name, keys in labels.items():
            section = table(data[name], keys, name)
            for key in keys:
                text(section.get(key), f'{name}.{key}')
        return data


def series_styles(data, methods):
    """按程序的对照顺序读样式，配置重排不能调换基线。"""
    from matplotlib.colors import is_color_like
    from matplotlib.markers import MarkerStyle

    series = table(data['series'], methods, 'series')
    for method in methods:
        name = f'series.{method}'
        info = table(series[method], ('label', 'color', 'marker'), name)
        for key in ('label', 'color', 'marker'):
            text(info.get(key), f'{name}.{key}')
        if not is_color_like(info['color']):
            raise ValueError(f'{name}.color must be a Matplotlib color')
        try:
            MarkerStyle(info['marker'])
        except ValueError as error:
            raise ValueError(f'{name}.marker: {error}') from error
    return {method: series[method] for method in methods}


def time_unit(unit):
    if not isinstance(unit, str) or unit not in TIME_UNITS:
        raise ValueError('time_unit must be ns, us, ms, or s')
    return TIME_UNITS[unit]


def detail_fields(context):
    fields = {key: context[key] for key in ('run_id', 'rounds', 'iterations', 'warmup')}
    board = context['board']
    return dict(fields, board=board['model'], cpu=board['cpu'], vlen_bits=board['vlen_bits'])


def paragraphs(values, fields, name):
    return tuple(expand(value, fields, name) for value in strings(values, name))
