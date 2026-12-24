"""三方法历史记录离线复算。make series-check 逐条复算。
见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/util/series.py.md。
"""
import argparse
import itertools
import json
from pathlib import Path
import sys

from util.command.run import load_console
from util.lib.python.perf.workflow import read, run_dir
from util.lib.python.perf.summary import summarize
from archive import ENTRY, METHODS
from evidence import outputs

SIZES = (64, 256, 1024, 1536, 2048, 3072, 4096, 8192, 16384, 24576, 32768, 65536)
ORDERS = ('ascending', 'local', 'shuffle')
RATES = (50,)
WINDOWS = (1, 64, 256, 1024, 1536, 2048, 4096, 16384, 65536)
EVENTS = ('cycles', 'instructions', 'l1d', 'dtlb')
MODES = ('compiler-auto-vec', 'segment', 'field-wise')
VERSIONS = dict(zip(METHODS, ('v0', 'v1', 'v2')))


def plan(kind):
    # 同一规模下先固定云，再遍历三种点号排列。每轮轮换方法顺位。
    conditions = [(n, order, rate, '') for rate in RATES for n in SIZES for order in ORDERS]
    if kind in ('window', 'events'):
        events = EVENTS if kind == 'events' else ('',)
        conditions = [(65536, 'window'+str(w), 50, ev) for ev in events for w in WINDOWS]
    elif kind == 'repeat':
        conditions = [(n, 'shuffle', 50, '') for n in SIZES]
    for n, order, rate, event in conditions:
        for number, sequence in enumerate(itertools.permutations(METHODS), 1):
            for method in sequence:
                yield dict(entry=ENTRY, benchmark=f'{order}-{rate}', order=order, rate=rate,
                           method=method, version=VERSIONS[method], points=n, round=number,
                           iterations=max(4, 65536 // n), warmup=3, inliers=n*rate//100, event=event)


def check(row, spec):
    for key, value in spec.items():
        if type(row[key]) is not type(value) or row[key] != value:
            raise ValueError(f'{spec}: mismatch for {key}')
    if row['binary_mode'] != ('compiler-auto-vec' if spec['version']=='v0' else 'rvv'):
        raise ValueError('wrong binary mode')
    for key in ('total_ns', 'cloud_digest', 'index_digest'):
        if type(row[key]) is not int or not 0 < row[key] < 2**64:
            raise ValueError(f'invalid {key}')
    if spec['event'] and (type(row['enabled_ns']) is not int or type(row['running_ns']) is not int
                          or row['running_ns'] <= 0 or row['running_ns'] != row['enabled_ns']
                          or type(row['count']) is not int or row['count'] < 0):
        raise ValueError('invalid counter')


def aggregate(run, kind):
    clouds, indices, batches = {}, {}, {}
    with (run / 'sample.jsonl').open() as stream:
        for raw, spec in zip(stream, plan(kind), strict=True):
            row = json.loads(raw)
            check(row, spec)
            n = row['points']
            for values, group, key in ((clouds, (n, row['rate']), 'cloud_digest'),
                                       (indices, (n, row['order']), 'index_digest')):
                if values.setdefault(group, row[key]) != row[key]:
                    raise ValueError(f'{key} mismatch for {group}')
            key = row['benchmark'] + (':' + row['event'] if row['event'] else '')
            batches.setdefault(key, []).append(raw)
    result = {}
    for key, lines in batches.items():
        bench = key.split(':')[0]
        rows = [json.loads(line) for line in lines]
        outputs(ENTRY, bench, rows)
        summary = summarize(lines, benchmark=bench, baseline=METHODS[0], candidates=METHODS[1:])
        if kind == 'events':
            # 窗口和事件由批次键定位。保留每种方法每轮的原值，防止仅中位数相同。
            by_round = {(r['round'], r['method']): r for r in rows}
            for group in summary['groups']:
                for trial in group['rounds']:
                    trial['counters'] = {}
                    for method in METHODS:
                        r = by_round[trial['round'], method]
                        trial['counters'][method] = {
                            'count': r['count'],
                            'enabled_ns': r['enabled_ns'],
                            'running_ns': r['running_ns'],
                            'per_index': r['count'] / (r['points'] * r['iterations']),
                        }
        result[key] = summary['groups']
    return result


def verify(run, kind):
    ctx=read(run/'context.json')
    if (ctx['run_id'],ctx['entry'],ctx['kind'],ctx['status'],ctx['methods']) != (
            run.parent.name,ENTRY,kind,'complete',VERSIONS):
        raise ValueError('wrong series context')
    meta = ctx['board']
    if (ctx['rounds'] != 6 or ctx['warmup'] != 3 or meta['vlen_bits'] != 256 or
            not meta['runtime']['glibc_version'] or set(meta['runtime_files']) != set(MODES)):
        raise ValueError('missing or inconsistent run conditions')
    summary=aggregate(run,kind)
    if summary!=read(run/'summary.json'):
        if kind == 'events':
            raise ValueError('event summary mismatch: check counters, timings and summary format')
        raise ValueError('series summary mismatch')
    return ctx,summary


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('action',choices=('series-check','series-report','series-plot'))
    parser.add_argument('--root',required=True,type=Path)
    parser.add_argument('--run-id',required=True)
    parser.add_argument('--kind',choices=('scale','window','events','repeat'),default='scale')
    parser.add_argument('--publish-report',action='store_true')
    parser.add_argument('--dry-run',action='store_true')
    args=parser.parse_args()
    console=load_console()
    run=run_dir(args.root/args.kind,args.run_id)
    if args.dry_run:
        console.status('info','preview',args.action,str(run))
        return
    ctx,summary=verify(run,args.kind)
    if args.action in ('series-report','series-plot'):
        from series_display import display
        display(args,console,run,ctx,summary)
    console.status('pass',args.action,ENTRY,str(run))


if __name__=='__main__':
    try:
        main()
    except (OSError, ValueError, KeyError, TypeError, RuntimeError) as e:
        print(f'Circle2D series: {e}',file=sys.stderr)
        raise SystemExit(1)
