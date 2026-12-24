"""Check portable row and dispatch samples with make lmul-diagnostics."""

import csv
import json
from collections import defaultdict
from statistics import median

from group_data import DATA
from group_report import reference, require
from groups import METHODS, sha


def read_rows(name):
    path = DATA / (name + '.csv')
    hashes = json.loads((DATA / 'diagnostics.json').read_text())
    require(sha(path) == hashes[name], f'{name}: changed sample file')
    with path.open(newline='') as stream:
        return list(csv.reader(stream))


def micro():
    order = 'm1 m2 m4 m8 m2 m4 m8 m1 m4 m8 m1 m2 m8 m1 m2 m4'.split()
    modes = 'reconfig fixed registers compare count_only load_count overlap chain'.split()
    expected = [(mode, 24, off) for off in (0, 1, 17) for mode in modes]
    expected += [
        ('row', w, 0)
        for w in [
            8,
            16,
            24,
            31,
            32,
            33,
            40,
            48,
            63,
            64,
            65,
            80,
            96,
            127,
            128,
            129,
            160,
            192,
            224,
            255,
            256,
            257,
        ]
    ]
    data = defaultdict(list)
    lines = read_rows('rows')
    require(len(lines) == len(order) * len(expected), 'incomplete microbenchmark')
    for i, (mode, m, *fields) in enumerate(lines):
        w, off, n, ns, digest = map(int, fields)
        require(
            m == order[i // len(expected)] and (mode, w, off) == expected[i % len(expected)],
            'wrong row order',
        )
        require(
            n == 200000 and ns > 0 and digest == n * sum(j % 3 != 0 for j in range(off, off + w)),
            'wrong row checksum',
        )
        data[mode, w, off, m].append(ns / n)
    print('ns per chain or row: mode width offset m1 m2 m4 m8')
    for key in expected:
        print(*key, *[round(median(data[key + (m,)]), 4) for m in order[:4]])


def dispatch(name, widths, methods):
    lines = read_rows(name)
    require(len(lines) == len(methods) ** 2 * len(widths), 'incomplete dispatch samples')
    candidates = [m for m in METHODS[1:] + ['select', 'forced'] if m in methods]
    baseline = 'forced' if 'forced' in methods else 'selected'
    print(
        name,
        'width',
        *('auto/' + m for m in candidates),
        'selected best select/' + baseline,
        'min max',
    )
    rows = iter(lines)
    for w in widths:
        n, checksum = reference(w + 32, 32, w, 16)
        rounds = []
        for i in range(len(methods)):
            times = {}
            for m in methods[i:] + methods[:i]:
                label, scope, *fields = next(rows)
                *conditions, ns = map(int, fields)
                require(
                    label == m
                    and scope == 'clear+detect'
                    and ns > 0
                    and conditions == [w + 32, 32, w, 16, i + 1, 3, 1, n, checksum],
                    'wrong dispatch sample',
                )
                times[m] = ns
            rounds.append(times)
        chosen = next(m for m in METHODS[1:] if min(w, 256) <= int(m[1:]) * 32)
        speeds = {m: median(t['plain'] / t[m] for t in rounds) for m in candidates}
        best = max((m for m in METHODS[1:] if m in candidates), key=speeds.get)
        ratios = [t['select'] / t['forced' if 'forced' in methods else chosen] for t in rounds]
        print(
            w,
            *[round(x, 5) for x in speeds.values()],
            chosen,
            best,
            *[round(f(ratios), 5) for f in (median, min, max)],
        )


if __name__ == '__main__':
    micro()
    dispatch('selection', [24, 40, 56, 80, 112, 160, 224], METHODS + ['select'])
    dispatch(
        'confirmation', [24, 80, 160, 224, 256, 257], ['m8', 'm4', 'plain', 'select', 'm1', 'm2']
    )
    dispatch('layout', [160, 192, 224, 256, 257], ['plain', 'm4', 'm8', 'select', 'forced'])
