"""Host-only tests for the two original modes and the opt-in study protocol.

Run make access-tests. See doc/mirror/topic/common/rvv-point-kernel/perf/test/test_access_protocol.py.md.
"""
from contextlib import redirect_stdout
from hashlib import sha256
import io
import json
import os
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[5]))
from util.lib.python.perf import board_worker as worker


class BoardProtocolTest(unittest.TestCase):
    def execute(self, action, modes, other, runner=None):
        artifacts = {name: name.encode() for name in (*modes, *other)}
        packet = b''.join(artifacts.values())
        for name in modes:
            packet += f'{name} method 32 4 1 1\n'.encode()
        stdin = SimpleNamespace(buffer=io.BytesIO(packet+b'finish\n'))
        args = [action, '4', json.dumps({k:len(v) for k,v in artifacts.items()})]
        if action == 'collect-study':
            args.append(json.dumps(modes))
        observed = []
        runtime = {'launcher':runner, 'files':{}}
        prefix = ['taskset', '-c', '4'] + ([runner] if runner else [])
        def measure(cmd, env):
            self.assertEqual(cmd[:len(prefix)], prefix)
            elf = Path(cmd[len(prefix)])
            observed.append(elf.name)
            self.assertEqual(elf.read_bytes(), artifacts[elf.name])
            self.assertEqual(cmd[len(prefix)+1:], ['--measure', 'method', '32', '4', '1', '1'])
            if 'data/trace.bin' in artifacts:
                self.assertEqual(Path(env['PCL_POINT_ACCESS_TRACE']).read_bytes(), b'data/trace.bin')
            if 'lib/libtest.so' in artifacts:
                self.assertEqual((Path(env['LD_LIBRARY_PATH'])/'libtest.so').read_bytes(), b'lib/libtest.so')
        output = io.StringIO()
        with (patch.object(worker, 'board_info', return_value={'cpu':4, 'runtime':runtime}),
              patch.object(worker, 'runtime_files', return_value=({}, '')),
              patch.object(worker, 'environment', return_value={}),
              patch.object(worker, 'measure', side_effect=measure),
              patch.object(worker.signal, 'signal'), patch.object(worker.signal, 'alarm'),
              patch.object(worker.subprocess, 'check_output', return_value='256') as probe,
              patch.object(sys, 'stdin', stdin), redirect_stdout(output)):
            worker.main(args)
        ready, end = map(json.loads, output.getvalue().splitlines())
        self.assertEqual(probe.call_args.args[0][:len(prefix)], prefix)
        self.assertEqual(probe.call_args.args[0][-1], '--vlen')
        self.assertEqual(set(ready['ready']['runtime_files']), set(modes))
        self.assertEqual(ready['sha256'], {k:sha256(v).hexdigest() for k,v in artifacts.items()})
        self.assertEqual(end, {'environment_end':{}})
        self.assertEqual(observed, list(modes))
        self.assertFalse((Path.home()/ready['deployment']).exists())

    def test_original_with_and_without_library(self):
        for extra in ((), ('lib/libtest.so',)):
            self.execute('collect', worker.MODES, extra)

    def test_study_pair_and_trace(self):
        self.execute('collect-study', worker.MODES, ('data/trace.bin',))

    def test_three_public_call_programs(self):
        for mode in ('current', 'segment'):
            self.execute('collect-study', ('compiler-auto-vec', mode, 'field-wise'), ('lib/libtest.so',))

    def test_private_runtime_preserves_study_inputs(self):
        self.execute('collect-study', worker.MODES, ('lib/libtest.so','data/trace.bin'),
                     runner='/opt/test-runtime/run')

    def test_reject_unexpected_modes_or_files(self):
        with self.assertRaisesRegex(ValueError, 'invalid study'):
            self.execute('collect-study', ('compiler-auto-vec','bad'), ())
        for action, file in [('collect','data/trace.bin'), ('collect-study','data/other.bin')]:
            with self.assertRaisesRegex(ValueError, 'invalid deployment'):
                self.execute(action, worker.MODES, (file,))


class RuntimeTest(unittest.TestCase):
    def test_reject_invalid_root_or_missing_launcher(self):
        with tempfile.TemporaryDirectory() as root:
            for path in ('relative', root):
                with patch.dict(os.environ, BOARD_GLIBC_ROOT=path):
                    with self.assertRaisesRegex(ValueError, 'BOARD_GLIBC_ROOT'):
                        worker.runtime_info()

    def test_probe_rejects_incomplete_private_runtime(self):
        with tempfile.TemporaryDirectory() as root:
            runner = Path(root) / 'run'
            runner.touch(mode=0o700)
            with patch.dict(os.environ, BOARD_GLIBC_ROOT=root):
                with self.assertRaisesRegex(ValueError, 'missing lib/'):
                    worker.runtime_info()

    def test_deployment_must_match_probed_libc(self):
        board = {'runtime': {'files': {'libc.so.6': {'sha256': 'expected'}}}}
        with patch.object(worker, 'runtime_files', return_value=({'libc.so.6': {'sha256': 'other'}}, '')):
            with self.assertRaisesRegex(RuntimeError, 'different libc'):
                worker.inspect_program(board, './bench', None)
        self.assertNotIn('runtime_files', board)

    def test_list_and_hash_loaded_files(self):
        with tempfile.TemporaryDirectory() as name:
            root = Path(name)
            lib = root / 'lib'
            lib.mkdir()
            for file in worker.RUNTIME_FILES:
                (lib/file).write_bytes(file.encode())
            loader = lib/worker.LOADER
            listing = (f'libc.so.6 => {lib}/libc.so.6 (0x100)\n'
                       f'/lib/{worker.LOADER} => {loader} (0x200)\n')
            for runner in (None, str(root/'run')):
                runtime = {'root':name if runner else '', 'launcher':runner}
                text = listing if runner else listing.replace(f'/lib/{worker.LOADER} => ', '')
                with patch.object(worker.subprocess, 'check_output', return_value=text) as call:
                    files, _ = worker.runtime_files(runtime, './bench', {'LD_LIBRARY_PATH':'/tmp/support'})
                self.assertEqual(call.call_args.args[0],
                                 [runner, '--list', './bench'] if runner else ['ldd', './bench'])
                self.assertEqual(call.call_args.kwargs['env']['LD_LIBRARY_PATH'], '/tmp/support')
                self.assertEqual(set(files), {'libc.so.6',worker.LOADER})
                self.assertEqual(files[worker.LOADER]['path'], str(loader.resolve()))
                self.assertEqual(files['libc.so.6']['sha256'], sha256(b'libc.so.6').hexdigest())
            other = root/'libm.so.6'
            other.write_bytes(b'other')
            for extra in ('libm.so.6 => not found', f'libm.so.6 => {other} (0x300)'):
                with patch.object(worker.subprocess, 'check_output', return_value=listing+extra):
                    with self.assertRaises(RuntimeError):
                        worker.runtime_files(runtime, './bench', None)
