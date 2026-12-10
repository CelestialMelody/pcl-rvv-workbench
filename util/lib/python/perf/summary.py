"""读取逐行 JSON 样本，按运行条件和轮号计算每点耗时与配对加速比。

summarize() 供主机端汇总命令调用，比较方法由调用方指定，返回可写成 JSON 的字典。
文件说明：doc/mirror/util/lib/python/perf/summary.py.md
"""

import json
from statistics import median


def _integer(record, field, minimum):
    value = record.get(field)
    if type(value) is not int or not minimum <= value < 2**64:
        raise ValueError(f'{field} must be an unsigned 64-bit integer >= {minimum}')
    return value


def _group_summary(settings, rounds, baseline, candidates):
    points, iterations, warmup = settings
    methods = [baseline, *candidates]
    pairs = []
    for number, times in sorted(rounds.items()):
        missing = [name for name in methods if name not in times]
        if missing:
            raise ValueError(f'points={points}, iterations={iterations}, warmup={warmup}, '
                             f'round={number}: missing {", ".join(missing)}')
        # 同组每条记录处理相同数量的点，总纳秒数的比值等于每点耗时之比。
        pairs.append({
            'round': number,
            'ns_per_point': {m: times[m] / (points * iterations) for m in methods},
            'speedup': {m: times[baseline] / times[m] for m in candidates},
        })
    return {
        'points': points, 'iterations': iterations, 'warmup': warmup,
        'round_count': len(pairs), 'rounds': pairs,
        'median_ns_per_point': {m: median(r['ns_per_point'][m] for r in pairs) for m in methods},
        'median_speedup': {m: median(r['speedup'][m] for r in pairs) for m in candidates},
    }


def summarize(lines, *, benchmark, baseline, candidates):
    """汇总同一批采集的数据。返回各组逐轮指标及其中位数。"""
    methods = [baseline, *candidates]
    if not candidates or len(set(methods)) != len(methods):
        raise ValueError('choose a baseline and distinct candidate methods')
    groups = {}
    for line_no, line in enumerate(lines, 1):
        if not line.strip():
            continue
        try:
            record = json.loads(line)
            if not isinstance(record, dict) or record.get('benchmark') != benchmark:
                raise ValueError(f'expected a sample for benchmark {benchmark!r}')
            method = record.get('method')
            if method not in methods:
                raise ValueError(f'unexpected method {method!r}')
            settings = (_integer(record, 'points', 1), _integer(record, 'iterations', 1),
                        _integer(record, 'warmup', 0))
            number = _integer(record, 'round', 1)
            elapsed = _integer(record, 'total_ns', 1)
            times = groups.setdefault(settings, {}).setdefault(number, {})
            if method in times:
                raise ValueError(f'duplicate {method!r} in round {number} for '
                                 f'points={settings[0]}, iterations={settings[1]}, warmup={settings[2]}')
            times[method] = elapsed
        except ValueError as error:
            raise ValueError(f'line {line_no}: {error}') from error
    if not groups:
        raise ValueError('no samples')
    return {
        'benchmark': benchmark, 'baseline': baseline,
        'groups': [_group_summary(s, groups[s], baseline, candidates) for s in sorted(groups)],
    }
