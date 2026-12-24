"""Read portable DOTMOD paired records. Called from lmul-report, lmul-detail and lmul-plot."""

import csv
import json

from groups import HERE, METHODS, sha

DATA = HERE.parent / 'data' / 'lmul'
COLUMNS = [
    'case',
    'method',
    'round',
    'points',
    'image_height',
    'tw',
    'th',
    'iterations',
    'warmup',
    'scope',
    'detections',
    'checksum',
    'total_ns',
]


def read_study(name):
    from group_report import aggregate, require

    path = DATA / (name + '.csv')
    meta = json.loads((DATA / 'manifest.json').read_text())[name]
    plan = meta['plan']
    require(plan['run'] == name and name == f'{plan["profile"]}-{plan["batch"]}', 'wrong study')
    require(sha(path) == meta['sha256'], 'changed paired data')
    require(meta['vlen'] == 256 and plan['cpu'] == 4, 'unexpected architecture')
    records = []
    with path.open(newline='') as stream:
        reader = csv.DictReader(stream)
        require(reader.fieldnames == COLUMNS, 'unexpected study columns')
        for row in reader:
            require(None not in row, 'unexpected field')
            for field in COLUMNS:
                if field not in ('method', 'scope'):
                    row[field] = int(row[field])
            method = row['method']
            require(method in METHODS, 'unexpected method')
            records.append(
                dict(
                    case=row.pop('case'),
                    run=name,
                    sha=plan['elf'][method],
                    row=dict(benchmark='dotmod_lmul', **row),
                )
            )
    return plan, aggregate(plan, name, meta['probes'], records)
