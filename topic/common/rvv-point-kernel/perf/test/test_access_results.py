"""Synthetic timing fixtures for the formal point-access summary contract.

These execute the real plan, sample parser and summary. Synthetic times and
artifact identities are used only for host-side tests, never as board results.
See doc/mirror/topic/common/rvv-point-kernel/perf/test/test_access_results.py.md.
"""
import copy
from hashlib import sha256
import json
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'util'))
import access_plan as planning
from access_experiment import fnv, hash_file, key, read, save, summarize_run
from access_results import aggregate


class Fixture:
    def __init__(self, root):
        self.root = root
        self.sequences = {}
        self.binaries = {'compiler-auto-vec': {'sha256': 'a' * 64},
                         'rvv': {'sha256': 'b' * 64}}

    def prepared(self, name, groups):
        sequences = {}
        for g in groups:
            for c in g['cases']:
                seq_key = key(g, c)
                if seq_key not in self.sequences:
                    n, m = c['cloud_points'], g['points']
                    if c['access'] == 'shuffled':
                        ids = np.arange(n - 1, n - m - 1, -1, dtype='<u4')
                    elif c['access'] == 'stride16':
                        ids = np.arange(m, dtype='<u4') * 16
                    else:
                        ids = np.arange(m, dtype='<u4')
                    raw = ids.tobytes()
                    path = self.root / (seq_key + '.u32le')
                    path.write_bytes(raw)
                    self.sequences[seq_key] = dict(
                        file=str(path), sha256=sha256(raw).hexdigest(), index_digest=fnv(raw),
                        unique=m, repeated=0, min_id=int(ids.min()), max_id=int(ids.max()),
                        record_span=int(ids.max()) - int(ids.min()) + 1, offset_digests={})
                seq = self.sequences[seq_key]
                if c['access'] != 'direct':
                    ids = np.fromfile(seq['file'], dtype='<u4')
                    for size in (c['point_bytes'], c['normal_bytes']):
                        if size and str(size) not in seq['offset_digests']:
                            seq['offset_digests'][str(size)] = fnv((ids * size).astype('<u4').tobytes())
                sequences[seq_key] = seq
        path = self.root / (name + '.json')
        save(path, dict(kind='matrix', plan=dict(kind='matrix', groups=groups,
                                                 counts=planning.sample_counts(groups)),
                        binaries=self.binaries, sequences=sequences))
        return path

    def run(self, name, prepared, part='all'):
        manifest = read(prepared)
        groups = [g for g in manifest['plan']['groups'] if part == 'all' or g['part'] == part]
        run = self.root / name
        run.mkdir()
        counts = planning.sample_counts(groups)
        hardware = dict(vlen_bits=256, cpu=0, environment=dict(frequency_khz=1, temperatures_millic={'fake': 1}))
        hardware['environment_end'] = copy.deepcopy(hardware['environment'])
        save(run / 'context.json', dict(
            run_id=name, topic='common/rvv-point-kernel', topic_version='pcl', kind='matrix',
            status='complete', part=part, groups=groups, counts=counts,
            request_count=sum(counts.values()), accepted_samples=sum(counts.values()),
            prepared=str(prepared), prepared_sha256=hash_file(prepared),
            board=hardware, probe={'cpu': 0},
            artifact_sha256={k:v['sha256'] for k,v in self.binaries.items()},
            collection_seconds=1, lock_wait_s=0, lock_acquired_utc='fixture', lock_released_utc='fixture'))
        with (run / 'sample.jsonl').open('w') as f:
            for g in groups:
                for c, number, method in planning.sample_plan(g):
                    seq = manifest['sequences'][key(g,c)]
                    row = dict(benchmark='access_matrix', group=g['group'], workload=c['workload'],
                               access=c['access'], method=method, cloud_points=c['cloud_points'],
                               points=g['points'], round=number, iterations=g['iterations'], warmup=g['warmup'],
                               point_bytes=c['point_bytes'], normal_bytes=c['normal_bytes'],
                               output_fields=c['output_fields'], index_digest=seq['index_digest'],
                               offset_digest=0 if c['access']=='direct' else seq['offset_digests'][str(c['point_bytes'])],
                               normal_offset_digest=0 if c['access']=='direct' or not c['normal_bytes'] else seq['offset_digests'][str(c['normal_bytes'])],
                               total_ns=(100+c['methods'].index(method)+number)*g['points']*g['iterations'])
                    f.write(json.dumps(row)+'\n')
        save(run/'summary.json', summarize_run(run))
        return run


class SummaryTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.directory = tempfile.TemporaryDirectory(prefix='access-summary-test-')
        cls.root = Path(cls.directory.name)
        cls.fixture = Fixture(cls.root)
        def complete(name, groups):
            prepared = cls.fixture.prepared(name, groups)
            runs = [cls.fixture.run(name+'-'+part, prepared, part)
                    for part in dict.fromkeys(g['part'] for g in groups)]
            return prepared, runs
        cls.default, cls.default_runs = complete('default', planning.matrix())
        cls.indexed, cls.indexed_runs = complete('with-indexed', planning.matrix(include_indexed=True))
        cls.small = cls.fixture.prepared('small', planning.matrix()[:2])
        cls.small_run = cls.fixture.run('small-run', cls.small)

    @classmethod
    def tearDownClass(cls):
        cls.directory.cleanup()

    def args(self, name, prepared, runs):
        return SimpleNamespace(prepared=[prepared], run=runs, repeat_prepared=[], repeat_run=[],
                               output=self.root/name, plot=False)

    def repeat_args(self):
        args = self.args(self._testMethodName, self.small, [self.small_run])
        parent = read(self.small)
        for i, group in enumerate(parent['plan']['groups']):
            repeat = copy.deepcopy(group)
            repeat.update(group=f'check-{i}', part='repeat', rounds=9)
            repeat['cases'][0]['category'] = 'repeat'
            plan = dict(kind='matrix', groups=[repeat])
            path = self.root/f'{self._testMethodName}-{i}.json'
            save(path, dict(parent, plan=plan, parent_prepared_sha256=hash_file(self.small)))
            args.repeat_prepared.append(path)
            args.repeat_run.append(self.fixture.run(path.stem, path))
        return args

    def test_joint_repeat(self):
        args = self.repeat_args()
        aggregate(args)
        self.assertEqual(read(args.output/'repeat.json')['samples'], 54)
        self.assertEqual(len((args.output/'repeat-validated-samples.jsonl').read_text().splitlines()), 54)

    def test_duplicate_repeat_preserves_last_valid_output(self):
        args = self.repeat_args()
        aggregate(args)
        previous = (args.output/'repeat.json').read_bytes()
        args.repeat_run.append(args.repeat_run[0])
        with self.assertRaisesRegex(RuntimeError, 'duplicate run'):
            aggregate(args)
        self.assertEqual((args.output/'repeat.json').read_bytes(), previous)

    def test_duplicate_repeat_group_with_new_run_id(self):
        args = self.repeat_args()
        args.repeat_run.append(self.fixture.run('another-id', args.repeat_prepared[0]))
        with self.assertRaisesRegex(RuntimeError, 'duplicate group'):
            aggregate(args)

    def test_missing_repeat_run(self):
        args = self.repeat_args()
        args.repeat_run.pop()
        with self.assertRaisesRegex(RuntimeError, 'missing'):
            aggregate(args)
        self.assertFalse(args.output.exists())

    def test_unselected_repeat_source(self):
        args = self.repeat_args()
        args.repeat_prepared.pop()
        with self.assertRaisesRegex(RuntimeError, 'unselected prepared source'):
            aggregate(args)

    def test_wrong_repeat_parent(self):
        args = self.repeat_args()
        path = args.repeat_prepared[0]
        save(path, dict(read(path), parent_prepared_sha256=hash_file(self.default)))
        with self.assertRaisesRegex(RuntimeError, 'parent'):
            aggregate(args)

    def test_repeat_with_changed_elf(self):
        args = self.repeat_args()
        path = args.repeat_prepared[0]
        data = read(path)
        data['binaries']['rvv']['sha256'] = 'd'*64
        save(path, data)
        with self.assertRaisesRegex(RuntimeError, 'binaries'):
            aggregate(args)

    def test_missing_repeat_round(self):
        args = self.repeat_args()
        path = args.repeat_run[0]/'sample.jsonl'
        path.write_text('\n'.join(path.read_text().splitlines()[:-3])+'\n')
        with self.assertRaisesRegex(RuntimeError, 'sample count'):
            aggregate(args)

    def test_unplanned_repeat_case(self):
        args = self.repeat_args()
        path = args.repeat_prepared[0]
        data = read(path)
        data['plan']['groups'][0]['cases'][0]['access'] = 'shuffled'
        save(path, data)
        with self.assertRaisesRegex(ValueError, 'previously verified'):
            aggregate(args)

    def test_repeated_planned_group(self):
        args = self.repeat_args()
        path = args.repeat_prepared[0]
        data = read(path)
        data['plan']['groups'] *= 2
        save(path, data)
        with self.assertRaisesRegex(ValueError, 'duplicate planned group'):
            aggregate(args)

    def test_failed_repeat_status(self):
        args = self.repeat_args()
        path = args.repeat_run[0]/'context.json'
        save(path, dict(read(path), status='failed'))
        with self.assertRaisesRegex(RuntimeError, 'incomplete'):
            aggregate(args)

    def test_invalid_method_set(self):
        args = self.repeat_args()
        path = args.repeat_prepared[0]
        data = read(path)
        data['plan']['groups'][0]['cases'][0]['methods'].pop()
        save(path, data)
        with self.assertRaisesRegex(ValueError, 'method set'):
            aggregate(args)

    def test_default_complete_plan(self):
        args = self.args('default-summary', self.default, self.default_runs)
        aggregate(args)
        summary = read(args.output/'combined.json')
        self.assertEqual(summary['counts'], {'direct':1890,'cross-index':324,'nm':54,'multi':648})
        self.assertEqual(sum(summary['counts'].values()),2916)

    def test_complete_plan_with_optional_indexed(self):
        args = self.args('indexed-summary', self.indexed, self.indexed_runs)
        aggregate(args)
        self.assertEqual(read(args.output/'combined.json')['counts']['indexed'],3780)
        self.assertTrue((args.output/'indexed.tsv').is_file())

    def test_missing_group(self):
        args = self.args('missing-group-summary', self.default, self.default_runs[:-1])
        with self.assertRaisesRegex(RuntimeError,'missing'):
            aggregate(args)

    def test_duplicate_group(self):
        args = self.args('duplicate-group-summary', self.small,[self.small_run,self.small_run])
        with self.assertRaisesRegex(RuntimeError,'duplicate'):
            aggregate(args)

    def test_wrong_prepared_source(self):
        wrong = self.root/'wrong-prepared.json'
        data = read(self.small)
        data['binaries']['rvv']['sha256'] = 'c'*64
        save(wrong,data)
        with self.assertRaisesRegex(RuntimeError,'prepared|source'):
            aggregate(self.args('wrong-source-summary',wrong,[self.small_run]))

    def modified_run(self,name,change):
        import shutil
        dst=self.root/name
        shutil.copytree(self.small_run,dst)
        raw=(dst/'sample.jsonl').read_text().splitlines()
        (dst/'sample.jsonl').write_text('\n'.join(change(raw))+'\n')
        return dst

    def test_missing_round(self):
        bad=self.modified_run('missing-round',lambda rows:rows[:-3])
        with self.assertRaisesRegex((RuntimeError,ValueError),'sample count|missing|round'):
            summarize_run(bad)

    def test_duplicate_method_sample(self):
        bad=self.modified_run('duplicate-method',lambda rows:[rows[0],rows[0],*rows[2:]])
        with self.assertRaisesRegex((RuntimeError,ValueError),'method|duplicate'):
            summarize_run(bad)

    def test_changed_context_plan(self):
        bad=self.modified_run('changed-context',lambda rows:rows)
        context=read(bad/'context.json')
        context['groups'][0]['iterations']+=1
        save(bad/'context.json',context)
        with self.assertRaisesRegex((RuntimeError,ValueError),'plan|iterations'):
            summarize_run(bad)

    def test_single_run_detects_changed_point_ids(self):
        with tempfile.TemporaryDirectory() as folder:
            fixture = Fixture(Path(folder))
            prepared = fixture.prepared('original', planning.matrix()[:1])
            run = fixture.run('one-group', prepared)
            seq = next(iter(read(prepared)['sequences'].values()))
            Path(seq['file']).write_bytes(b'altered')
            with self.assertRaisesRegex(RuntimeError, 'ID sequence'):
                summarize_run(run)

    def test_single_run_report_uses_selected_part(self):
        report=summarize_run(self.default_runs[0])
        self.assertEqual(report['counts'],{'direct':1134,'cross-index':108})


if __name__=='__main__': unittest.main()
