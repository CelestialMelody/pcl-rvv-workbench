"""Validate DOTMOD study events, compute within-round ratios and render via lmul-report/detail/plot."""

from functools import lru_cache
import json
from statistics import median
import struct

from groups import HERE, METHODS, cases, orders, sha
from util.lib.python.perf.config import (
    configuration,
    load_report,
    series_styles,
    table,
    text,
    strings,
)
from util.lib.python.perf.plotting import Panel, series_from_bounds, save_plots

CONFIG = HERE.parents[0] / 'config' / 'lmul'


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def f32(n):
    return struct.unpack('<f', struct.pack('<f', n))[0]


@lru_cache(None)
def reference(w, h, tw, th):
    # For each residue in the 8x8 tile count how many copies, including a partial strip.
    def direction(x, y, s):
        return (x * (5 + s) + y * (3 + x) + s) % 8

    scores = {}
    for y in range(8):
        for x in range(8):
            for k in range(8):
                hits = sum(
                    ((tw + 7 - i) // 8) * ((th + 7 - j) // 8)
                    for i in range(8)
                    for j in range(8)
                    for s in (1, 2)
                    if direction(x + i, y + j, s) == direction(k + i, j, s)
                )
                score = f32(hits * f32(1 / (tw * th)))
                if score > f32(0.9):
                    scores.setdefault((x, y), []).append(
                        (k, struct.unpack('<I', struct.pack('<f', score))[0])
                    )
    count, digest = 0, 14695981039346656037
    for y in range(h - th):
        for x in range(w - tw):
            for k, bits in scores.get((x % 8, y % 8), []):
                count += 1
                for value in (x, y, k, bits):
                    digest = ((digest ^ value) * 1099511628211) % 2**64
    return count, digest


def validate_vl(m, width, values):
    if m == 'plain':
        require(values == [], 'unexpected vector probe')
        return
    cap = int(m[1:]) * 32
    for vl in values:
        lo = width if width <= cap else min(cap, (width + 1) // 2)
        require(type(vl) is int and 0 < vl and lo <= vl <= min(width, cap), 'invalid vl')
        width -= vl
    require(width == 0, 'incomplete vl probe')


def bounds(values):
    return [median(values), min(values), max(values)]


def check_plan(p, run):
    batch, profile = p['batch'], p['profile']
    require(batch in (1, 2, 3) and p['version'] == 'v1' and p['run'] == run, 'wrong source')
    schedule = orders(batch, profile)
    require(p['orders'] == schedule and p['cases'] == cases(profile), 'wrong order or shape')
    require(list(p['elf']) == METHODS and len(set(p['elf'].values())) == 5, 'wrong methods')
    return schedule


def analyze(p, events, run):
    schedule = check_plan(p, run)
    n = len(schedule) * len(p['cases']) * 5
    require(
        [e['event'] for e in events] == ['start'] + ['binary'] * 5 + ['sample'] * n + ['done'],
        'missing, repeated or incomplete records',
    )
    start, end = events[0], events[-1]
    require(
        start['run'] == run
        and start['idle'] >= 0.9
        and start['board']['cpu'] == p['cpu']
        and start['board']['boot_id'] == end['board']['boot_id'],
        'wrong board or run',
    )
    return aggregate(p, run, events[1:6], events[6:-1])


def aggregate(p, run, binaries, samples):
    schedule = check_plan(p, run)
    require(len(samples) == len(p['cases']) * len(schedule) * 5, 'incomplete study')
    for e, m in zip(binaries, METHODS, strict=True):
        require(e['method'] == m and e['sha'] == p['elf'][m], 'binary identity')
        for w in {24, 31, 32, 33, 63, 64, 65, 127, 128, 129, 255, 256, 257} | {
            s[2] for s in p['cases']
        }:
            validate_vl(m, w, e['vl'][str(w)])
    records = iter(samples)
    result = []
    for case, (w, h, tw, th, it) in enumerate(p['cases']):
        count, checksum = reference(w, h, tw, th)
        positions = (w - tw) * (h - th)
        rows = positions * 16 * th
        rounds = []
        for r, order in enumerate(schedule, 1):
            ns = {}
            for m in order:
                e = next(records)
                row = e['row']
                expected = dict(
                    benchmark='dotmod_lmul',
                    method=m,
                    round=r,
                    iterations=it,
                    warmup=1,
                    points=w,
                    image_height=h,
                    tw=tw,
                    th=th,
                    scope='clear+detect',
                    detections=count,
                    checksum=checksum,
                )
                require(
                    e['run'] == run
                    and e['case'] == case
                    and e['sha'] == p['elf'][m]
                    and type(row['total_ns']) is int
                    and row['total_ns'] > 0
                    and all(type(row[k]) == type(v) and row[k] == v for k, v in expected.items()),
                    f'bad source, condition or output: case {case}, round {r}, {m}',
                )
                ns[m] = row['total_ns']
            rounds.append(ns)

        def metric(fn):
            return bounds([fn(t) for t in rounds])

        result.append(
            dict(
                shape=[w, h, tw, th],
                positions=positions,
                rows=rows,
                detections=count,
                iterations=it,
                rounds=rounds,
                speedup={m: metric(lambda t: t['plain'] / t[m]) for m in METHODS},
                direct={m: metric(lambda t: t[m] / t['m1']) for m in METHODS[2:]},
                ms={m: metric(lambda t: t[m] / it / 1e6) for m in METHODS},
                ns_row={m: metric(lambda t: t[m] / it / rows) for m in METHODS},
                extra=metric(lambda t: (t['m8'] - t['m1']) / it / rows),
            )
        )
    return result


def raw(run):
    plan = json.loads((run / 'plan.json').read_text())
    events = [json.loads(line) for line in (run / 'events.jsonl').read_text().splitlines()]
    if (run / 'build').exists():
        for m in METHODS:
            require(sha(run / 'build' / m) == plan['elf'][m], 'ELF hash mismatch')
            require(
                sha(run / 'objects' / m / 'obj' / 'dotmod.o') == plan['objects'][m],
                'object hash mismatch',
            )
            if m != 'plain':
                require(
                    sha(run / 'objects' / m / 'dotmod.cpp') == plan['sources'][m],
                    'source hash mismatch',
                )
    return plan, analyze(plan, events, run.parent.name)


def replay(run, action, archive=''):
    if archive:
        from group_data import read_study

        plan, result = read_study(archive)
        run.mkdir(parents=True, exist_ok=True)
    else:
        plan, result = raw(run)
    profile = plan['profile']
    info = load_report(CONFIG, 'dotmod_lmul', columns={'summary': 10, 'detail': 7})
    lines = [
        info['title'],
        *info['notes'],
        plan['run'],
        info['summary'][0],
        ' '.join(info['summary'][1]),
    ]
    for g in result:
        w, h, tw, th = g['shape']
        lines.append(
            ' '.join(
                [f'{w}x{h}', f'{tw}x{th}', str(g['detections'])]
                + [f'{g["speedup"][m][0]:.4f}' for m in METHODS[1:]]
                + [f'{v:.4f}' for v in g['direct']['m8']]
            )
        )
    if action == 'lmul-detail':
        lines.extend([info['detail'][0], ' '.join(info['detail'][1])])
        for g in result:
            for r, t in enumerate(g['rounds'], 1):
                lines.append(
                    ' '.join(
                        ['x'.join(map(str, g['shape'])), str(r)] + [str(t[m]) for m in METHODS]
                    )
                )
    if action == 'lmul-plot':
        plot(run, result, profile, archive)
    (run / 'summary.json').write_text(json.dumps(result, indent=2) + '\n')
    (run / ('detail.txt' if action == 'lmul-detail' else 'brief.txt')).write_text(
        '\n'.join(lines) + '\n'
    )
    print(*lines, sep='\n')


def plot(run, result, profile, archive):
    from vecorge_plot import Axis, Details, Style

    axis = {'narrow': 0, 'height': 3, 'pilot': 0}.get(profile, 2)
    x = [g['shape'][axis] for g in result]
    # Neighbouring cell counts overlap on a physical log axis. Use categorical positions.
    labels = x
    if profile == 'edges':
        x = list(range(len(labels)))
    with configuration(CONFIG / 'plot.toml') as data:
        table(data, ('series', 'axes', 'detail'), 'plot')
        styles = series_styles(data, METHODS)
        ax = table(data['axes'], ('image', 'height', 'width', 'speedup', 'latency'), 'axes')
        detail = table(data['detail'], ('speedup', 'latency', 'notes'), 'detail')
        xlabel = text(ax[{0: 'image', 2: 'width', 3: 'height'}[axis]], 'x')
        panels = []
        for label, key, methods, scale, ref in [
            ('speedup', 'speedup', METHODS[1:], 'linear', 1),
            ('latency', 'ms', METHODS, 'log10', None),
        ]:
            series = [series_from_bounds([g[key][m] for g in result], styles[m]) for m in methods]
            notes = tuple(strings(detail['notes'], 'notes'))
            panels.append(
                Panel(
                    label,
                    series,
                    Axis(
                        xlabel,
                        'linear' if profile == 'edges' else 'log2',
                        ticks=list(zip(x, map(str, labels))),
                    ),
                    Axis(text(ax[label], label), scale),
                    Details(
                        text(detail[label], label), (archive or run.parent.name, profile), notes
                    ),
                    ref,
                )
            )
    style = Style(marker_size=2.6, tick_font_size=6.0 if profile == 'edges' else 7.5)
    save_plots(run, x, panels, style=style, paper_format='svg')
