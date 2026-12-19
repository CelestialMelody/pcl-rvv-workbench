"""Host-only tests for the two original modes and the opt-in study protocol.

Run make access-tests. See doc/mirror/topic/common/rvv-point-kernel/perf/test/test_access_protocol.py.md.
"""
from contextlib import redirect_stdout
from hashlib import sha256
import io
import json
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[5]))
from util.lib.python.perf import board_worker as worker


class BoardProtocolTest(unittest.TestCase):
    def execute(self, action, modes, other):
        artifacts = {name: name.encode() for name in (*modes, *other)}
        packet = b''.join(artifacts.values())
        for name in modes:
            packet += f'{name} method 32 4 1 1\n'.encode()
        stdin = SimpleNamespace(buffer=io.BytesIO(packet+b'finish\n'))
        args = [action, '4', json.dumps({k:len(v) for k,v in artifacts.items()})]
        if action == 'collect-study':
            args.append(json.dumps(modes))
        observed = []
        def measure(cmd, env):
            elf = Path(cmd[3])
            observed.append(elf.name)
            self.assertEqual(elf.read_bytes(), artifacts[elf.name])
            self.assertEqual(cmd[:3], ['taskset', '-c', '4'])
            self.assertEqual(cmd[4:], ['--measure', 'method', '32', '4', '1', '1'])
            if 'data/trace.bin' in artifacts:
                self.assertEqual(Path(env['PCL_POINT_ACCESS_TRACE']).read_bytes(), b'data/trace.bin')
            if 'lib/libtest.so' in artifacts:
                self.assertEqual((Path(env['LD_LIBRARY_PATH'])/'libtest.so').read_bytes(), b'lib/libtest.so')
        output = io.StringIO()
        with (patch.object(worker, 'board_info', return_value={'cpu':4}),
              patch.object(worker, 'environment', return_value={}),
              patch.object(worker, 'measure', side_effect=measure),
              patch.object(worker.signal, 'signal'), patch.object(worker.signal, 'alarm'),
              patch.object(worker.subprocess, 'check_output', return_value='256'),
              patch.object(sys, 'stdin', stdin), redirect_stdout(output)):
            worker.main(args)
        ready, end = map(json.loads, output.getvalue().splitlines())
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

    def test_reject_unexpected_modes_or_files(self):
        with self.assertRaisesRegex(ValueError, 'invalid study'):
            self.execute('collect-study', ('compiler-auto-vec','bad'), ())
        for action, file in [('collect','data/trace.bin'), ('collect-study','data/other.bin')]:
            with self.assertRaisesRegex(ValueError, 'invalid deployment'):
                self.execute(action, worker.MODES, (file,))
