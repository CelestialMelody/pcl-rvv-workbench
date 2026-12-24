"""从工作台根用 python3 -B 运行本文件。检查分组选择、冲突和记录身份。
说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/util/test_lmul.py.md。
"""
import itertools
import json
import subprocess
import unittest

from lmul import METHODS, PERF, summarize
from pairs import archive, PLAN, inputs

TOPIC = PERF.parent.relative_to(PERF.parents[3])


class GroupTests(unittest.TestCase):
    def make(self, *args, fails=False):
        result = subprocess.run(["make", "--no-print-directory", f"TOPIC={TOPIC}", *args],
                                text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        self.assertEqual(result.returncode != 0, fails, result.stdout)
        return result.stdout

    def test_selection(self):
        for version in ("v0", "v1", "v2", "v3", "v4", "v5", "pcl"):
            self.make("help", f"TOPIC_VERSION={version}")
            if version != "v5":
                self.assertIn("requires TOPIC_VERSION=v5", self.make(
                    "help", f"TOPIC_VERSION={version}", "SPHERE_LMUL=m1", fails=True))
        self.make("help", "SPHERE_LMUL=m1")
        for value in ("", "m4", "m1 m2"):
            self.make("help", f"SPHERE_LMUL={value}", fails=True)
        for target in ("board-benchmark", "plot", "report", "print-run-id", "lmul-check"):
            self.make(target, "DRY_RUN=1", "SPHERE_LMUL=m1", fails=True)

    def test_archive(self):
        data = archive("lmul")
        self.assertIsNone(data["run"])
        self.assertEqual(len(data["groups"]), 9)
        self.assertEqual(sum(len(g["pairs"]) for g in archive("access")["groups"].values()), 684)

    def test_denominators(self):
        # 两个候选先各自与本轮普通计时配对。刻意让比值中位数不同于中位数之比。
        from pairs import plan, summarize as calculate
        rows = []
        for order, n, rounds, it, warm in plan("access"):
            for r in range(1, rounds + 1):
                a, b, c = [(10, 10, 5), (100, 20, 10), (200, 200, 100)][r % 3]
                rows.append((order, n, r, it, warm, 0, a, b, c))
        med = calculate("access", rows)["groups"]["ascending-8"]["median"]
        self.assertEqual(med["plain/fields"], 1)
        self.assertEqual(med["plain/segment"], 2)
        with self.assertRaises(ValueError):
            calculate("access", rows[1:])

    def test_pairing(self):
        # 合成相同的总耗时，仅检查方法、批次和分组归属。
        rows = []
        for key, spec in inputs().items():
            it, warm = PLAN[spec["n"]]
            for r, order in enumerate(itertools.permutations(METHODS), 1):
                for m in order:
                    row = dict(benchmark="count", method=m, order=spec["order"], points=spec["n"],
                               iterations=it, warmup=warm, round=r, index_digest=spec["digest"],
                               inliers=spec["count"], expected_inliers=spec["count"], total_ns=1)
                    rows.append(dict(run="synthetic", event="sample", key=key, variant=m, row=row))

        def replay(events):
            return summarize(b"\n".join(json.dumps(e).encode() for e in events))

        self.assertEqual(replay(rows)["run"], "synthetic")
        for bad in (rows[:-1], [rows[1], *rows[1:]], [dict(rows[0], run="other"), *rows[1:]],
                    [dict(rows[0], row=dict(rows[0]["row"], method="m1")), *rows[1:]]):
            with self.assertRaises(ValueError):
                replay(bad)


if __name__ == "__main__":
    unittest.main()
