"""从球模型冻结记录生成公开配对表，供 lmul-report 与 access-report 使用。
根目录执行 python3 -B topic/sample_consensus/sphere/count-within-distance/perf/util/pairs.py --help。
说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/util/pairs.py.md。
"""
import argparse
import csv
import hashlib
import io
import itertools
import json
from pathlib import Path
from statistics import median

DATA = Path(__file__).resolve().parents[1] / "data"
PRIMARY = (8, 15, 16, 17, 32, 33, 64, 256, 1024, 8192, 65536, 262144, 1000000)
TAIL = (8, 14, 15, 16, 17, 18, 19, 24, 31, 32, 33, 34, 48, 63, 64, 65, 66, 128, 256, 1024, 8192)
RANDOM = (8192, 12288, 16384, 24576, 32768, 49152, 65536, 131072, 262144)
ACCESS = {"ascending": ("ordered", PRIMARY, 9, 32), "local_swap": ("local", PRIMARY, 9, 32),
          "shuffled": ("shuffled", PRIMARY, 9, 32), "tail": ("local", TAIL, 12, 512),
          "random": ("shuffled", RANDOM, 9, 8)}
METHODS = {"access": ("plain", "fields", "segment"), "lmul": ("plain", "m2", "m1")}
KEYS = ("order", "points", "round", "iterations", "warmup", "inliers")
ORIGINAL = "da861346e15aeb450e32af2c11b2dc4aff7ddf785d7ea390bd06dc9121c01739"


PLAN = {65536: (68, 5), 1024: (4352, 12), 1048576: (4, 2)}
ORDERS = ("local_swap", "ascending", "shuffled")


def inputs():
    data = json.loads((DATA / "inputs.json").read_text())
    keys = [f"{order}-{n}" for n in PLAN for order in ORDERS]
    if set(data) != set(keys):
        raise ValueError("expected nine input sequences")
    return {key: data[key] for key in keys}


def validate(row, spec, method, number, iterations, warmup, historical=False):
    expected = dict(benchmark="count", points=spec["n"], round=number,
                    iterations=iterations, warmup=warmup, inliers=spec["count"],
                    expected_inliers=spec["count"], index_digest=spec["digest"])
    if historical:
        expected["method"] = "compiler-auto-vec" if method == "plain" else "rvv"
    else:
        expected.update(method=method, order=spec["order"])
    for field, value in expected.items():
        if row.get(field) != value:
            raise ValueError(f"{method} round {number}: expected {field}={value}")
    ns = row["total_ns"]
    if type(ns) is not int or (ns <= 0 if iterations else ns != 0):
        raise ValueError("invalid elapsed time")
    return ns


def plan(kind):
    if kind == "lmul":
        for spec in inputs().values():
            it, warm = PLAN[spec["n"]]
            yield spec["order"], spec["n"], 6, it, warm
    else:
        for order, (_, sizes, rounds, it) in ACCESS.items():
            for size in sizes:
                yield order, size, rounds, it, 5


def read_access(paths):
    # 原三程序按轮轮换首位。当地运行编号仅用于比对，永不写入归一化表。
    methods = ["compiler-auto-vec", "fields", "segment"]
    for path, (order, (original, sizes, rounds, it)) in zip(paths, ACCESS.items(), strict=True):
        context = json.loads((path / "context.json").read_text())
        if (context["order"], context["sizes"], context["rounds"], context["iterations"],
                context["warmup"], context["methods"]) != (original, list(sizes), rounds, it, 5, methods):
            raise ValueError(f"wrong context for {order}")
        lines = (path / "sample.jsonl").read_text().splitlines()
        if len(lines) != len(sizes) * rounds * 3:
            raise ValueError(f"incomplete batch for {order}")
        stream = iter(lines)
        for n in sizes:
            count = None
            for r in range(1, rounds + 1):
                offset = (r - 1) % 3
                ns = {}
                for method in methods[offset:] + methods[:offset]:
                    row = json.loads(next(stream))
                    if count is None:
                        count = row["expected_inliers"]
                    if (row["benchmark"], row["points"], row["round"], row["method"],
                            row["iterations"], row["warmup"], row["inliers"], row["expected_inliers"]) != (
                            "count", n, r, method, it, 5, count, count):
                        raise ValueError(f"invalid {order} {n} round {r} {method}")
                    ns[method] = row["total_ns"]
                yield (order, n, r, it, 5, count, *(ns[m] for m in methods))


def read_lmul(raw):
    historical = hashlib.sha256(raw).hexdigest() == ORIGINAL
    events = [json.loads(line) for line in raw.splitlines()]
    if len(events) != 162:
        raise ValueError("expected 162 samples")
    run = None if historical else events[0].get("run")
    if not historical and (not isinstance(run, str) or not run):
        raise ValueError("unrecognized archive or missing replay run")
    stream = iter(events)
    pairs = []
    methods = METHODS["lmul"]
    for key, spec in inputs().items():
        it, warm = PLAN[spec["n"]]
        for r, order in enumerate(itertools.permutations(methods), 1):
            ns = {}
            for method in order:
                event = next(stream)
                if (event["event"], event["key"], event["variant"], event.get("run")) != (
                        "sample", key, method, run):
                    raise ValueError(f"wrong sample identity at {key}/{r}/{method}")
                ns[method] = validate(event["row"], spec, method, r, it, warm, historical)
            pairs.append((spec["order"], spec["n"], r, it, warm, spec["count"], *(ns[m] for m in methods)))
    return run, pairs


def table(kind, rows):
    out = io.StringIO()
    writer = csv.writer(out, lineterminator="\n")
    writer.writerow((*KEYS, *(m + "_ns" for m in METHODS[kind])))
    writer.writerows(rows)
    return out.getvalue()


def summarize(kind, rows, run=None):
    methods = METHODS[kind]
    first, second = methods[1:]
    groups = {}
    stream = iter(rows)
    counts = {spec["n"]: spec["count"] for spec in inputs().values()} if kind == "lmul" else {}
    for order, n, rounds, it, warm in plan(kind):
        pairs = []
        for r in range(1, rounds + 1):
            record = next(stream, None)
            if not record or tuple(record[:5]) != (order, n, r, it, warm) or len(record) != 9:
                raise ValueError(f"expected {order} {n} round {r}, {it} timed and {warm} warmup")
            count, a, b, c = record[5:]
            if (any(type(x) is not int for x in record[1:]) or not 0 <= count <= n
                    or count != counts.setdefault(n, count) or min(a, b, c) <= 0):
                raise ValueError(f"invalid count or time at {order} {n} round {r}")
            ratios = {f"plain/{first}": a / b, f"plain/{second}": a / c, f"{first}/{second}": b / c}
            pairs.append({**{m: value / it / 1000 for m, value in zip(methods, (a, b, c))}, **ratios})
        groups[f"{order}-{n}"] = dict(order=order, points=n, iterations=it, warmup=warm,
                                     count=count, pairs=pairs,
                                     median={k: median(p[k] for p in pairs) for k in pairs[0]})
    if next(stream, None) is not None:
        raise ValueError("unexpected extra records")
    return dict(run=run, kind=kind, groups=groups)


def frozen(kind):
    path = DATA / (kind + ".csv")
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != (DATA / (kind + ".sha256")).read_text().strip():
        raise ValueError(f"{path}: changed frozen pairs")
    reader = csv.reader(io.StringIO(raw.decode()))
    return reader


def archive(kind):
    reader = frozen(kind)
    if next(reader) != next(csv.reader([table(kind, [])])):
        raise ValueError(f"{kind}: wrong method columns")
    return summarize(kind, ((row[0], *map(int, row[1:])) for row in reader))


BATCHES = ("float", "double", "checked", "fields", "direct-fields-30",
           "direct-fields-200", "segment", "tail")


def count_history():
    # 同规模也必须分批交给公共汇总。普通侧只能与本批的向量侧配对。
    from util.lib.python.perf.summary import summarize as paired_summary

    rows = frozen("count")
    fields = next(rows)
    samples = {batch: [] for batch in BATCHES}
    for values in rows:
        row = dict(zip(fields, values, strict=True))
        for method, column in (("compiler-auto-vec", "plain_ns"), ("rvv", "rvv_ns")):
            settings = {k: int(row[k]) for k in ("points", "round", "iterations", "warmup")}
            samples[row["series"]].append(json.dumps(dict(benchmark="count", method=method,
                                                         total_ns=int(row[column]), **settings)))
    return {name: paired_summary(lines, benchmark="count", baseline="compiler-auto-vec",
                                 candidates=("rvv",)) for name, lines in samples.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("kind", choices=METHODS)
    parser.add_argument("output", type=Path)
    parser.add_argument("sources", nargs="+", type=Path,
                        help="original LMUL file or five access directories: ordered local shuffled tail random")
    args = parser.parse_args()
    if args.kind == "lmul":
        source, = args.sources
        run, rows = read_lmul(source.read_bytes())
        if run is not None:
            raise ValueError("expected the archived PCL direct run")
    else:
        rows = list(read_access(args.sources))
    summarize(args.kind, rows)
    with args.output.open("x", encoding="utf-8", newline="") as out:
        out.write(table(args.kind, rows))


if __name__ == "__main__":
    main()
