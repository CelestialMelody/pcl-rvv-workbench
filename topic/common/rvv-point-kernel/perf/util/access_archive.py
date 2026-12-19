"""复算首轮七型归档。从 make access-archive 读取实测记录与补测计划。
说明见 doc/mirror/topic/common/rvv-point-kernel/perf/util/access_archive.py.md。
"""
import argparse
import json
from pathlib import Path

from access_experiment import hash_file, planning, read, save, ratio, fnv
from access_results import tsv
from util.lib.python.perf.summary import summarize
import workflow


def archive(prior, out):
    manifest = read(prior / 'inputs/manifest.json')['orders']
    for entries in manifest.values():
        for size, entry in entries.items():
            path = prior / entry['file']
            raw = path.read_bytes()
            if (hash_file(path) != entry['sha256'] or len(raw) != 4 * int(size)
                    or fnv(raw) != entry['index_digest']):
                raise ValueError(f'archived ID sequence changed: {path}')

    # Early primary contexts lack a batch label. The two original sampling
    # schedules identify them independently of directory or run ID spelling.
    expected = set()
    for point in planning.POINTS:
        for order in ('ascending', 'shuffled'):
            for batch, sizes, it, warm in [('main', planning.SIZES[:9], 4096, 5),
                                            ('large', planning.SIZES[9:], 4, 1)]:
                expected.add((point, order, batch, sizes, 6, it, warm))
    for plan in ('supplement-plan.json', 'supplement-gap-followup.json'):
        for case in read(prior / plan):
            signature = (case['point_type'], case['index_order'], case['batch'], tuple(case['sizes']),
                         case['rounds'], case['iterations'], case['warmup'])
            if signature in expected:
                raise ValueError('duplicate archived planned batch')
            expected.add(signature)
    spheres = set()
    for g in planning.sphere():
        c = g['cases'][0]
        order = 'ascending' if c['access'] == 'identity' else c['access']
        spheres.add((c['workload'].removeprefix('sphere-'), order, (g['points'],),
                     g['rounds'], g['iterations'], g['warmup']))

    primary, supplements, sphere, hashes, attempts = [], [], [], [], []
    total = 0
    for is_sphere, pattern in [(False, 'runs/common/rvv-point-kernel/*/board/context.json'),
                               (True, 'sphere-runs/*/context.json')]:
        for path in sorted(prior.glob(pattern)):
            context = read(path)
            run = path.parent
            for name in ('context.json', 'sample.jsonl', 'summary.json'):
                file = run / name
                if file.is_file():
                    hashes.append(dict(file=str(file.relative_to(prior)), sha256=hash_file(file)))
            samples = run / 'sample.jsonl'
            if context['status'] != 'complete':
                count = len(samples.read_text().splitlines()) if samples.exists() else 0
                attempts.append(dict(run=context['run_id'], status=context['status'], samples=count))
                continue
            topic = 'sample_consensus/sphere/count-within-distance' if is_sphere else 'common/rvv-point-kernel'
            benchmark = 'count' if is_sphere else 'indexed_xyz_load'
            if (context['topic'] != topic or context['benchmark'] != benchmark
                    or context['source_kind'] != 'board' or context['topic_version'] != 'pcl'):
                raise ValueError(f'wrong archived source: {path}')
            meta = context if is_sphere else context['indexed_input']
            point, order = meta['point_type'], meta['index_order']
            if meta['point_bytes'] != planning.POINTS[point]:
                raise ValueError(f'wrong record size: {path}')
            settings = (tuple(context['sizes']), context['rounds'], context['iterations'], context['warmup'])
            raw = samples.read_text().splitlines()
            if len(raw) != len(settings[0]) * settings[1] * 3:
                raise ValueError(f'incomplete archived samples: {path}')
            total += len(raw)
            if is_sphere:
                signature = (point, order, *settings)
                if signature not in spheres:
                    raise ValueError(f'duplicate or unexpected sphere batch: {path}')
                spheres.remove(signature)
                n = settings[0][0]
                if context['index_digest'] != manifest[order][str(n)]['index_digest']:
                    raise ValueError(f'wrong sphere input: {path}')
                for line in raw:
                    row = json.loads(line)
                    if (any(row[k] != context[k] for k in ('iterations', 'warmup', 'inliers', 'point_type',
                                                           'point_bytes', 'index_order', 'index_digest'))
                            or row['points'] != n or row['expected_inliers'] != row['inliers']):
                        raise ValueError(f'wrong sphere count or input: {path}')
                result = summarize(raw, benchmark='count', baseline=planning.METHODS[0],
                                   candidates=planning.METHODS[1:])
                result['source_file'] = 'sample.jsonl'
                rounds = [r['round'] for r in result['groups'][0]['rounds']]
                if rounds != list(range(1, settings[1] + 1)):
                    raise ValueError(f'wrong sphere round numbers: {path}')
            else:
                batch = context.get('batch') or ('main' if settings[0] == planning.SIZES[:9] else 'large')
                signature = (point, order, batch, *settings)
                if signature not in expected:
                    raise ValueError(f'duplicate or unexpected indexed batch: {path}')
                expected.remove(signature)
                for n in context['sizes']:
                    if meta['indices'][str(n)] != manifest[order][str(n)]:
                        raise ValueError(f'wrong archived input: {path}')
                result, _ = workflow.paired_summary(run, context)
            if result != read(run / 'summary.json'):
                raise ValueError(f'archive summary differs: {path}')
            for g in result['groups']:
                speeds = g['median_ns_per_point']
                pair = ratio([r['ns_per_point']['field-wise'] / r['ns_per_point']['segment']
                              for r in g['rounds']])
                row = dict(point_type=point, point_bytes=meta['point_bytes'], access=order, points=g['points'])
                if is_sphere:
                    row.update(auto_ms=speeds['compiler-auto-vec'] * n / 1e6,
                               fields_ms=speeds['field-wise'] * n / 1e6, segment_ms=speeds['segment'] * n / 1e6)
                    dest = sphere
                else:
                    row.update(rounds=g['round_count'], iterations=g['iterations'], warmup=g['warmup'],
                               auto_ns_per_point=speeds['compiler-auto-vec'], fields_ns_per_point=speeds['field-wise'],
                               segment_ns_per_point=speeds['segment'])
                    dest = primary if batch in ('main', 'large') else supplements
                row.update(fields_over_segment=pair['median'], min=pair['min'], max=pair['max'], segment_wins=pair['wins'])
                dest.append(row)
    if expected or spheres:
        raise ValueError(f'missing archived batches: {len(expected)} indexed, {len(spheres)} sphere')
    tsv(out / 'prior-indexed.tsv', primary)
    tsv(out / 'prior-supplement.tsv', supplements)
    tsv(out / 'prior-sphere.tsv', sphere)
    save(out / 'prior-archive-hashes.json', dict(files=hashes, failed_attempts=attempts, complete_samples=total))
    print(f'Archive verified: {len(primary)} main, {len(supplements)} supplemental, {len(sphere)} sphere, '
          f'{total} complete samples, {len(attempts)} incomplete attempts')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--prior', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    archive(args.prior, args.output)
