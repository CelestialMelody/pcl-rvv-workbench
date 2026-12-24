#!/usr/bin/env python3
"""Re-pair complete point access runs against their prepared manifests
and export case tables plus stage-local paper/detail figures.
"""
import argparse
import csv
from collections import Counter
import json
import os
from pathlib import Path
from statistics import median

from access_experiment import summarize_run, read, save, hash_file, ratio, planning, key, validate_repeat


def tsv(path,rows):
    if not rows:return
    path.parent.mkdir(parents=True,exist_ok=True)
    with path.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),delimiter='\t',lineterminator='\n',extrasaction='raise')
        w.writeheader();w.writerows(rows)


def flatten(c,comparison,stat):
    seq=c['sequence'];b=c['point_bytes'];nb=c['normal_bytes']
    return dict(group=c['group'],category=c['category'],workload=c['workload'],access=c['access'],
       N=c['cloud_points'],M=c['points'],point_bytes=b,normal_bytes=nb,output_fields=c['output_fields'],
       rounds=c['rounds'],iterations=c['iterations'],warmup=c['warmup'],
       min_id=seq['min_id'],max_id=seq['max_id'],unique_ids=seq['unique'],repeated=seq['repeated'],
       record_span=seq['record_span'],primary_span_bytes=seq['record_span']*b,normal_span_bytes=seq['record_span']*nb,
       index_sha256=seq['sha256'],comparison=comparison,median=stat['median'],min=stat['min'],max=stat['max'],
       denominator_wins=stat['wins'],numerator_wins=stat['losses'],round_ratios=' '.join(f'{v:.12g}' for v in stat['round_values']),
       median_ns_per_point=json.dumps(c['ns_per_point'],sort_keys=True),
       auto_over_methods=json.dumps({m:r['median'] for m,r in c['speedups'].items()},sort_keys=True),run_id=c['run_id'])


def manifests(paths, parents=None):
    """Bind each group to the exact prepared file, including repeat ancestry."""
    sources = {}
    groups = set()
    for path in paths:
        prepared = read(path)
        digest = hash_file(path)
        if digest in sources:
            raise RuntimeError(f'duplicate prepared manifest: {path}')
        if parents is None:
            if 'parent_prepared_sha256' in prepared:
                raise RuntimeError('repeat manifest supplied as a primary source')
        else:
            parent_id = prepared.get('parent_prepared_sha256')
            if parent_id not in parents:
                raise RuntimeError(f'repeat source has no selected parent: {path}')
            parent = parents[parent_id][1]
            validate_repeat(parent, prepared['plan'])
            for field in ('binaries', 'sequences', 'layouts', 'library', 'trace'):
                if prepared.get(field) != parent.get(field):
                    raise RuntimeError(f'repeat {field} differ from parent: {path}')
        for group in planning.validate_plan(prepared['plan'], prepared['kind']):
            name = group['group']
            if name in groups:
                raise RuntimeError(f'duplicate planned group: {name}')
            groups.add(name)
            for case in group['cases']:
                if (case['category'] == 'repeat') != (parents is not None):
                    raise RuntimeError(f'wrong group source: {name}')
                if key(group, case) not in prepared['sequences']:
                    raise RuntimeError(f'missing prepared sequence: {name}')
        sources[digest] = (path, prepared)
    return sources


def checked_runs(sources, folders, seen_ids):
    """Check all runs before writing any output, even for the last repeat."""
    expected = {(digest, g['group']) for digest, (_, data) in sources.items()
                for g in data['plan']['groups']}
    expected_counts = Counter()
    for _, data in sources.values():
        expected_counts.update(planning.sample_counts(data['plan']['groups']))
    seen = set()
    counts = Counter()
    cases, cross, samples, contexts = [], [], [], []
    for run in folders:
        context = read(run / 'context.json')
        run_id = context['run_id']
        if run_id in seen_ids:
            raise RuntimeError(f'duplicate run ID: {run_id}')
        seen_ids.add(run_id)
        digest = context['prepared_sha256']
        if digest not in sources:
            raise RuntimeError(f'unselected prepared source for {run_id}')
        for group in context['groups']:
            identity = (digest, group['group'])
            if identity in seen:
                raise RuntimeError(f'duplicate group: {identity[1]}')
            if identity not in expected:
                raise RuntimeError(f'unexpected group or source: {identity[1]}')
            seen.add(identity)
        summary = summarize_run(run, sources[digest][0], samples)
        if summary != read(run / 'summary.json'):
            raise RuntimeError(f'stored summary differs from raw: {run_id}')
        counts.update(summary['counts'])
        cases.extend(summary['cases'])
        cross.extend(summary['cross'])
        contexts.append(context)
    missing = sorted(name for _, name in expected - seen)
    if missing:
        raise RuntimeError(f'missing {len(missing)} groups: {missing[:5]}')
    if counts != expected_counts or len(samples) != sum(expected_counts.values()):
        raise RuntimeError(f'wrong sample counts: {counts}, expected {expected_counts}')
    return cases, cross, samples, contexts, dict(counts)


def cross_table(rows):
    for row in rows:
        stat = row['ratio']
        yield dict(**{k:v for k,v in row.items() if k!='ratio'},
                   **{k:v for k,v in stat.items() if k!='round_values'},
                   round_ratios=' '.join(f'{v:.12g}' for v in stat['round_values']))


def write_samples(path, samples):
    with path.open('w') as stream:
        for row in samples:
            stream.write(json.dumps(row, ensure_ascii=False)+'\n')


def aggregate(args):
    if not args.prepared:
        raise ValueError('select at least one primary prepared manifest')
    if args.plot and os.getenv('PUBLISH_REPORT') != '0':
        raise ValueError('use PUBLISH_REPORT=0')
    primary = manifests(args.prepared)
    repeats = manifests(args.repeat_prepared, primary)
    seen_ids = set()
    cases, cross, samples, contexts, counts = checked_runs(primary, args.run, seen_ids)
    repeated, repeat_cross, repeat_samples, _, _ = checked_runs(repeats, args.repeat_run, seen_ids)
    runtime = []
    for context in contexts:
        start = context['board']['environment']
        end = context['board']['environment_end']
        runtime.append(dict(run_id=context['run_id'], part=context['part'], samples=context['accepted_samples'],
                            collection_seconds=context['collection_seconds'], lock_wait_seconds=context['lock_wait_s'],
                            acquired_utc=context['lock_acquired_utc'], released_utc=context['lock_released_utc'],
                            freq_start=start['frequency_khz'], freq_end=end['frequency_khz'],
                            temp_start=max(start['temperatures_millic'].values(), default=None),
                            temp_end=max(end['temperatures_millic'].values(), default=None)))
    out = args.output
    out.mkdir(parents=True, exist_ok=True)
    rows = [flatten(c,k,v) for c in cases for k,v in c['paired'].items()]
    for name in ('direct', 'cross-index', 'multi', 'nm', 'real', 'indexed', 'sphere-replay', 'plane'):
        categories = ('plane-nm', 'plane-odd') if name == 'plane' else (name,)
        tsv(out/(name+'.tsv'), [r for r in rows if r['category'] in categories])
    tsv(out/'nm-all.tsv', [r for r in rows if r['category']=='nm' or
        (r['group']=='xyz-PointXYZI-65536' and r['category']=='cross-index')])
    tsv(out/'cross-paired.tsv', list(cross_table(cross)))
    tsv(out/'board-sessions.tsv', runtime)
    group_count = sum(len(c['groups']) for c in contexts)
    save(out/'combined.json', dict(cases=cases, cross=cross, counts=counts, groups=group_count, runtime=runtime))
    write_samples(out/'validated-samples.jsonl', samples)
    if repeated:
        tsv(out/'repeat.tsv', [flatten(c,k,v) for c in repeated for k,v in c['paired'].items()])
        tsv(out/'repeat-cross.tsv', list(cross_table(repeat_cross)))
        save(out/'repeat.json', dict(cases=repeated, cross=repeat_cross, samples=len(repeat_samples)))
        write_samples(out/'repeat-validated-samples.jsonl', repeat_samples)
        print('Independent repeat samples', len(repeat_samples))
    if args.plot:
        plots(out, cases, cross)
    print('Verified primary groups', group_count, 'samples', counts, len(samples))
    return cases, cross


def _heatmaps(root, cases, cross):
    """按实测条件组装矩阵。色标只影响显示，逐轮配对方向由主题决定。"""
    from vecorge_plot import ColorScale, Details, save_heatmap

    def draw(name, values, columns, labels, title, scale, rows, note):
        rounds = ', '.join(map(str, sorted({row['rounds'] for row in rows})))
        runs = ', '.join(dict.fromkeys(row['run_id'] for row in rows))
        detail = Details(title, (f'Rounds per case: {rounds} | Runs: {runs}',), (note,))
        for version, desc in [('paper', None), ('detail', detail)]:
            save_heatmap(root / version / name, values, row_labels=labels, column_labels=columns,
                         color_scale=scale, details=desc)

    def ratio_scale(label):
        return ColorScale(label, scale='log10', cmap='RdBu', center=1)

    paired = ('Median of same-round ratios. At 2×, segments take half the time. '
              'At 0.5×, fields take half the time.')
    latency = 'Cells show median elapsed time across rounds. Lower is faster.'
    multi = [c for c in cases if c['category'] == 'multi']
    if multi:
        lookup = {(c['points'], c['access'], c['workload']): c for c in multi}
        sizes = (4096, 65536)
        expected = {(n, access, w) for n in sizes for access in planning.ORDERS for w in planning.MULTI}
        if len(lookup) != len(multi) or lookup.keys() != expected:
            raise ValueError('incomplete or duplicate multi-field cases')
        values, labels = [], []
        for n in sizes:
            for access in planning.ORDERS:
                row = []
                for w in planning.MULTI:
                    key = 'field-wise/segment' if w == 'xyzi-intensity' else 'fields-fields/segment-segment'
                    row.append(lookup[n, access, w]['paired'][key]['median'])
                values.append(row)
                labels.append(f'{n:,} {access}')
        draw('multi-ratios', values, ['XYZ+I', 'XYZ+normal', 'XYZ+normal+C', 'Two clouds'],
             labels, 'Multi-field extraction', ratio_scale('Fields / segments (×)'), multi, paired)

    values, labels = [], []
    indexed = [c for c in cases if c['category'] == 'cross-index']
    groups = {c['group'] for c in indexed}
    for point in planning.REPRESENTATIVES:
        for n in planning.CROSS_SIZES:
            group = f'xyz-{point}-{n}'
            if group not in groups:
                continue  # 单批次只包含小规模或大规模。
            rows = [r for r in cross if r['group'] == group and r['method'] == 'segment'
                    and r['numerator_access'] == 'direct' and r['numerator_cloud'] == r['denominator_cloud'] == n]
            lookup = {r['denominator_access']: r['ratio']['round_values'] for r in rows}
            if len(rows) != 2 or set(lookup) != {'identity', 'shuffled'}:
                raise ValueError(f'incomplete or duplicate cross comparison: {group}')
            labels.append(f'{point}, {n:,}')
            values.append([median(1 / v for v in lookup[o]) for o in ('identity', 'shuffled')])
    if values:
        draw('cross-segment', values, ['Identity / direct', 'Shuffled / direct'], labels,
             'Paired traversal times at cross points', ColorScale('Time ratio (×)', 'log10', reference=1),
             indexed, 'Median of same-round indexed / direct times. Above 1× direct traversal is faster.')

    large = [c for c in cases if c['category'] == 'direct' and c['points'] >= 32768]
    if large:
        nums = [n for n in planning.SIZES if n >= 32768]
        lookup = {(c['workload'], c['points']): c for c in large}
        if len(lookup) != len(large) or len(large) != len(planning.POINTS) * len(nums):
            raise ValueError('incomplete or duplicate large direct cases')
        table = [[lookup[p, n]['paired']['field-wise/segment']['median'] for n in nums] for p in planning.POINTS]
        draw('direct-large-ratios', table, [f'{n:,}' for n in nums], list(planning.POINTS),
             'Direct XYZ large sizes', ratio_scale('Fields / segment (×)'), large, paired)

    nm = [c for c in cases if c['category'] == 'nm' or
          (c['group'] == 'xyz-PointXYZI-65536' and c['category'] == 'cross-index')]
    if nm:
        nm.sort(key=lambda c: (c['cloud_points'], c['access']))
        if len({(c['cloud_points'], c['access']) for c in nm}) != 5 or len(nm) != 5:
            raise ValueError('incomplete or duplicate fixed-M cases')
        draw('nm-load', [[c['ns_per_point'][m] for m in planning.METHODS] for c in nm],
             ['C++', 'Fields', 'Segment'], [f"N={c['cloud_points']:,} {c['access']}" for c in nm],
             'Fixed M=65,536: original cloud size and order', ColorScale('Time (ns/point)', 'log10'), nm, latency)

    for name, categories, methods, columns, title in (
        ('plane-public', ('plane-nm', 'plane-odd'), planning.PLANE_METHODS,
         ['C++', 'Current', 'Fields'], 'Public plane count, same point IDs'),
        ('sphere-public', ('sphere-replay',), planning.METHODS,
         ['C++', 'Fields', 'Segment'], 'Public sphere count replay'),
    ):
        rows = [c for c in cases if c['category'] in categories]
        if not rows:
            continue
        if name == 'plane-public':
            labels = [f"N={c['cloud_points']:,} M={c['points']:,} {c['access']}" for c in rows]
        else:
            labels = [f"{c['workload'].removeprefix('sphere-')} {c['points']:,} {c['access']}" for c in rows]
        values = [[c['ns_per_point'][m] * c['points'] / 1e6 for m in methods] for c in rows]
        draw(name, values, columns, labels, title, ColorScale('Time per call (ms)', 'log10'), rows, latency)


def plots(out,cases,cross):
    if os.getenv('PUBLISH_REPORT')!='0': raise ValueError('use PUBLISH_REPORT=0')
    from vecorge_plot import Axis,Details,Series,save_line_plot
    from matplotlib import rc_context
    from matplotlib.figure import Figure
    from matplotlib.backends.backend_agg import FigureCanvasAgg
    colors=('#46576d','#0072b2','#cc5a16')
    marks=('o','s','^')
    root=out/'figures'
    for point in planning.POINTS:
        d=sorted((c for c in cases if c['workload']==point and c['category']=='direct' and c['points']<=4096),key=lambda c:c['points'])
        if len(d)!=9:continue
        sizes=[c['points'] for c in d]
        x=Axis('Points',scale='log2',ticks=[(n,rf'$2^{{{n.bit_length()-1}}}$') for n in sizes])
        pairs=[c['paired']['field-wise/segment'] for c in d]
        ratio_series=[Series('Field-wise / segment',[r['median'] for r in pairs],colors[1],marks[1],
                             ([r['min'] for r in pairs],[r['max'] for r in pairs]))]
        time_series=[]
        for m,color,mark in zip(planning.METHODS,colors,marks):
            time_series.append(Series(m,[c['ns_per_point'][m] for c in d],color,mark,
                  ([c['ns_per_point_bounds'][m][0] for c in d],[c['ns_per_point_bounds'][m][1] for c in d])))
        for name,series,y,label,reference in [('ratio',ratio_series,'Field-wise / segment (×)','Paired ratios',1),
                                             ('latency',time_series,'Time (ns/point)','Latency',None)]:
            detail=Details(f'{point} | direct XYZ {label}',('Jupiter CPU 4, VLEN 256, f32m2','Six actual paired rounds'),('Whiskers are observed minima and maxima.',))
            for version,desc in [('paper',None),('detail',detail)]:
                save_line_plot(root/version/f'{point}-{name}',sizes,series,x_axis=x,y_axis=Axis(y),
                               reference=reference,details=desc)
    _heatmaps(root, cases, cross)
    real=[c for c in cases if c['category']=='real']
    if len(real)==1:
        c=real[0]
        for version in ('paper','detail'):
            with rc_context({'font.family':'DejaVu Sans','font.size':8,'svg.fonttype':'none','pdf.fonttype':42}):
                fig=Figure(figsize=(4.0,3.1),layout='constrained',facecolor='white')
                FigureCanvasAgg(fig);ax=fig.subplots()
                methods=planning.METHODS
                v=[c['ns_per_point'][m] for m in methods]
                lo=[value-c['ns_per_point_bounds'][m][0] for m,value in zip(methods,v)]
                hi=[c['ns_per_point_bounds'][m][1]-value for m,value in zip(methods,v)]
                ax.bar(['C++','Fields','Segment'],v,yerr=[lo,hi],color=colors,capsize=3)
                ax.set_ylabel('Time (ns/point)')
                if version=='detail':
                    rounds = 'six' if c['rounds']==6 else str(c['rounds'])
                    ax.set_title(f"Actual PCL nearest-neighbor IDs\nN={c['cloud_points']:,}, M={c['points']:,}, {rounds} paired rounds")
                dest=root/version;dest.mkdir(parents=True,exist_ok=True)
                for ext in ('png','svg','pdf'): fig.savefig(dest/f'neighbor-replay.{ext}',dpi=600)
    print('Figures:',root)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('matrix', 'plane', 'sphere'):
        parser.add_argument('--'+name, type=Path)
    parser.add_argument('--run', type=Path, action='append', required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--repeat-prepared', type=Path, action='append', default=[])
    parser.add_argument('--repeat-run', type=Path, action='append', default=[])
    parser.add_argument('--plot', action='store_true')
    args = parser.parse_args()
    args.prepared = []
    try:
        for kind in ('matrix', 'plane', 'sphere'):
            path = getattr(args, kind)
            if path:
                if read(path)['kind'] != kind:
                    raise ValueError(f'wrong prepared source for {kind}')
                args.prepared.append(path)
        aggregate(args)
    except (KeyError, TypeError, ValueError, OSError, RuntimeError) as error:
        parser.error(str(error))


if __name__ == '__main__':
    main()

# 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/util/access_results.py.md
