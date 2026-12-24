"""Run make lmul-test. Synthetic times exercise rejection and pairing only."""

from copy import deepcopy
import struct
import unittest

from groups import METHODS, cases, orders
from group_report import analyze, reference, validate_vl


def synthetic():
    profile = 'narrow'
    p = dict(
        run='synthetic',
        version='v1',
        profile=profile,
        batch=1,
        cpu=4,
        cases=cases(profile),
        orders=orders(1, profile),
        elf={m: m * 16 for m in METHODS},
    )
    board = dict(cpu=4, boot_id='synthetic')
    events = [dict(event='start', run=p['run'], idle=1, board=board)]
    for m in METHODS:
        vl = {}
        for w in (24, 31, 32, 33, 63, 64, 65, 127, 128, 129, 255, 256, 257):
            cap = 32 * int(m[1:]) if m != 'plain' else 1
            vl[str(w)] = [] if m == 'plain' else [min(w - i, cap) for i in range(0, w, cap)]
        events.append(dict(event='binary', method=m, sha=p['elf'][m], vl=vl))
    for i, (w, h, tw, th, it) in enumerate(p['cases']):
        n, d = reference(w, h, tw, th)
        for r, order in enumerate(p['orders'], 1):
            for m in order:
                row = dict(
                    method=m,
                    benchmark='dotmod_lmul',
                    points=w,
                    image_height=h,
                    tw=tw,
                    th=th,
                    scope='clear+detect',
                    iterations=it,
                    round=r,
                    warmup=1,
                    detections=n,
                    checksum=d,
                    total_ns=(100 if m == 'plain' else 20 + METHODS.index(m) * r),
                )
                events.append(dict(event='sample', case=i, run=p['run'], sha=p['elf'][m], row=row))
    events.append(dict(event='done', board=board))
    return p, events


class Groups(unittest.TestCase):
    def test_pairing(self):
        p, e = synthetic()
        g = analyze(p, e, 'synthetic')[0]
        self.assertEqual(g['speedup']['m1'][0], (100 / 25 + 100 / 26) / 2)
        for i in (1, 2, 3):
            rows = orders(i, 'narrow')
            self.assertEqual(len(set(map(tuple, rows))), 10)
            for col in zip(*rows):
                self.assertTrue(all(col.count(m) == 2 for m in METHODS))

    def test_rejection(self):
        p, events = synthetic()
        for key in (
            'tw',
            'th',
            'scope',
            'round',
            'iterations',
            'warmup',
            'points',
            'image_height',
            'checksum',
            'detections',
            'benchmark',
            'method',
            'total_ns',
            'sha',
            'run',
            'case',
            'duplicate',
            'missing',
        ):
            e = deepcopy(events)
            if key == 'missing':
                del e[6:11]
            elif key == 'duplicate':
                e[6] = e[7]
            elif key in e[6]:
                e[6][key] = 'wrong'
            else:
                e[6]['row'][key] = 'wrong'
            with self.subTest(key=key), self.assertRaises(ValueError):
                analyze(p, e, 'synthetic')

    def test_split(self):
        # A machine may balance the last two batches instead of filling the first.
        for method in METHODS[1:]:
            cap = 32 * int(method[1:])
            half = cap // 2
            with self.subTest(method=method):
                validate_vl(method, cap, [cap])
                validate_vl(method, cap + 1, [half + 1, half])
                validate_vl(method, cap + 1, [cap, 1])
                validate_vl(method, 2 * cap + 1, [cap, cap, 1])
                for bad in ([half, half + 1], [cap + 1], [cap - 1, 1], [cap, 0, 1]):
                    with self.subTest(bad=bad), self.assertRaises(ValueError):
                        validate_vl(method, cap + 1, bad)
                with self.assertRaises(ValueError):
                    validate_vl(method, 2 * cap + 1, [cap - 1, cap, 2])

    def test_probe_identity(self):
        p, events = synthetic()
        # A correct score alone does not prove which LMUL ran.
        probes = next(e for e in events if e.get('method') == 'm4')
        probes['vl']['257'] = [256, 1]
        with self.assertRaisesRegex(ValueError, 'invalid vl'):
            analyze(p, events, 'synthetic')

    def test_irregular_window(self):
        # Pixel positions repeat every eight cells, but neither window dimension does.
        # Cross-check the weighted reference with an explicit visit to every cell.
        w, h, tw, th = 48, 24, 33, 11
        count, digest = 0, 14695981039346656037

        scale = struct.unpack('<f', struct.pack('<f', 1 / (tw * th)))[0]
        threshold = struct.unpack('<f', struct.pack('<f', 0.9))[0]

        def orientation(x, y, salt):
            return (3 * y + 5 * x + x * y + salt * (1 + x)) % 8

        for y in range(h - th):
            for x in range(w - tw):
                for k in range(8):
                    hits = sum(
                        orientation(x + i, y + j, salt) == orientation(k + i, j, salt)
                        for j in range(th) for i in range(tw) for salt in (1, 2)
                    )
                    score = struct.pack('<f', hits * scale)
                    if struct.unpack('<f', score)[0] > threshold:
                        count += 1
                        for value in (x, y, k, struct.unpack('<I', score)[0]):
                            digest = ((digest ^ value) * 1099511628211) % 2**64
        self.assertGreater(count, 0)
        self.assertEqual(reference(w, h, tw, th), (count, digest))


if __name__ == '__main__':
    unittest.main()
