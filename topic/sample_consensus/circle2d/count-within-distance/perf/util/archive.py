"""make normalize 校验冻结样本及同目录上下文，按输入分出一个完整的三方法批次。
见 doc/mirror/topic/sample_consensus/circle2d/count-within-distance/perf/util/archive.py.md。
"""
import argparse
from hashlib import sha256
from itertools import permutations
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from util.lib.python.perf.summary import summarize
from util.lib.python.perf.workflow import read, run_dir, save, write
from evidence import outputs

ENTRY = 'count'
METHODS = ('compiler-auto-vec', 'fields', 'segment')
# 只映射样本标识，原始程序名和运行顺位仍须逐条核对。
VERSIONS = dict(zip(('v0', 'v1', 'v2'), METHODS))
PLANS = {
    'main': ((64, 1024, 16384, 65536), 6, 65536, 1512),
    'repeat': ((1024, 4096, 8192, 16384, 24576, 65536), 12, 131072, 648),
}


def validate(rows, kind, bench, *, normalized):
    sizes, rounds, work, _ = PLANS[kind]
    order, rate = bench.split('-')
    if kind == 'repeat' and order != 'shuffle':
        raise ValueError('repeat requires shuffled indices')
    permutations_by_round = list(permutations(VERSIONS)) * (rounds // 6)
    expected = [(n, r, version) for n in sizes
                for r, versions in enumerate(permutations_by_round, 1) for version in versions]
    if len(rows) != len(expected):
        raise ValueError(f'expected {len(expected)} samples, found {len(rows)}')
    for row, (n, r, version) in zip(rows, expected):
        method = VERSIONS[version] if normalized or version == 'v0' else 'rvv'
        fields = dict(entry=ENTRY, order=order, rate=int(rate), points=n, version=version,
                      method=method, iterations=max(4, work // n), warmup=3, round=r,
                      benchmark=f'{kind}-{bench}' if normalized else bench)
        for key, value in fields.items():
            if type(row[key]) is not type(value) or row[key] != value:
                raise ValueError(f'{n} indices, round {r}, {version}: expected {key}={value}')
    return outputs(ENTRY, bench, rows)


def compute(lines, kind, bench):
    checks = validate([json.loads(line) for line in lines], kind, bench, normalized=True)
    summary = summarize(lines, benchmark=f'{kind}-{bench}', baseline=METHODS[0],
                        candidates=METHODS[1:])
    summary['source_file'] = 'sample.jsonl'
    return summary, checks


def normalize(topic, kind, bench, presentation):
    parser = argparse.ArgumentParser()
    parser.add_argument('--sample', required=True, type=Path)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--run-id', required=True)
    parser.add_argument('--dry-run', action='store_true')
    args = parser.parse_args()
    if kind not in PLANS:
        raise ValueError('choose an archive supported by this topic')
    path = run_dir(args.root, args.run_id)
    if path.resolve().is_relative_to(Path(__file__).resolve().parents[2]):
        raise ValueError('keep raw records outside the topic')
    if path.parent.exists():
        raise ValueError('choose an unused RUN_ID')
    if args.dry_run:
        return
    sizes, rounds, _, length = PLANS[kind]
    source = read(args.sample.with_name('context.json'))
    raw = args.sample.read_bytes()
    lines = raw.splitlines()
    if (len(lines) != length or source['sample_count'] != length or
            source['rounds'] != rounds or source['warmup'] != 3 or
            source['methods'] != list(VERSIONS) or not source['end']):
        raise ValueError('unexpected archive size, methods or sampling conditions')
    if (source['vlen'] != 256 or source['target'] != 'Jupiter CPU 4'
            or source['calls'] != f'max(4,{PLANS[kind][2]}//points)'):
        raise ValueError('wrong target or iteration plan')
    rows = [json.loads(line) for line in lines]
    selected = [r for r in rows if r['entry'] == ENTRY and r['benchmark'] == bench]
    validate(selected, kind, bench, normalized=False)
    data = [json.dumps(dict(row, benchmark=f'{kind}-{bench}', method=VERSIONS[row['version']]))
            for row in selected]
    summary, checks = compute(data, kind, bench)
    # 每档迭代数不同。报告从汇总组逐项读取，不套用双程序的固定次数。
    context = dict(run_id=args.run_id, topic=topic, benchmark=f'{kind}-{bench}',
                   source_kind='board', status='complete', archive=kind,
                   source_digest=sha256(raw).hexdigest(), methods=list(METHODS),
                   sizes=list(sizes), rounds=rounds, iterations=[g['iterations'] for g in summary['groups']],
                   board=dict(model=source['target'], vlen_bits=source['vlen'], cpu=4),
                   warmup=3, build=dict(topic_version='archive-'+kind, compiler=source['compiler'],
                                        flags=source['flags'].split(), pcl_revision=source['pcl']),
                   **checks)
    report = presentation.report(summary, context, presentation.load_report_text(context["benchmark"]), detail=True)
    args.root.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=args.root) as tmp:
        stage = Path(tmp) / 'run' / 'board'
        stage.mkdir(parents=True)
        write(stage / 'sample.jsonl', '\n'.join(data)+'\n')
        save(stage / 'context.json', context)
        save(stage / 'summary.json', summary)
        write(stage / 'report.txt', report.render())
        stage.parent.rename(path.parent)
