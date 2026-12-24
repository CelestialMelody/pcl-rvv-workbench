"""校验 Circle2D 采集的编译归属、热点和输入摘要。
见 doc/mirror/topic/sample_consensus/circle2d/select-within-distance/perf/util/evidence.py.md。
"""
from pathlib import Path
import subprocess
from hashlib import sha256
from util.lib.python.perf.workflow import BoardWorkflow, read, record_build, record_dependency


def sizes(text):
    values = [int(s) for s in text.split()]
    if not values or len(set(values)) != len(values) or not all(1 <= n <= 2**22 for n in values):
        raise ValueError("choose distinct sizes in 1..4194304")
    return values


def build(entry, version, bench, args, run):
    # Make 已取得采样锁。部署前用两次内核计数检查绑定核，保留原始记录。
    if args.cpu:
        cpu = int(args.cpu)
        command = f"grep '^cpu{cpu} ' /proc/stat; sleep 1; grep '^cpu{cpu} ' /proc/stat"
        text = subprocess.check_output(
            ["ssh", "-o", "BatchMode=yes", "-o", "StrictHostKeyChecking=yes",
             "-o", "UpdateHostKeys=no", "--", args.target, command], timeout=15, text=True)
        (run / "build/idle.txt").write_text(text)
        before, after = [list(map(int, row.split()[1:9])) for row in text.splitlines()]
        ticks = sum(after) - sum(before)
        if ticks <= 0 or (after[3]-before[3]) < 0.8*ticks:
            raise ValueError("selected CPU is busy")
    module = Path("sample_consensus/include")
    impl = module / "pcl/sample_consensus/impl/sac_model_circle.hpp"
    overlay = args.pcl if version == "pcl" else args.build_dir / "pcl-overlay"
    includes = () if version == "pcl" else (overlay / module,)
    unit = "bench_" + entry
    info = record_build(args, run, "bench_"+bench, "bench", (unit,), rvv_include_dirs=includes)
    decl = module / "pcl/sample_consensus/sac_model_circle.h"
    record_dependency(args.build_dir, run, "compiler-auto-vec", unit, (args.pcl / decl, args.pcl / impl))
    record_dependency(args.build_dir, run, "rvv", unit, (overlay / decl, overlay / impl))
    asm = (run / "build/bench-rvv.asm").read_text()
    load = {"v1":"vluxei32.v", "v2":"vluxseg2ei32.v"}.get(version)
    if load and load not in asm:
        raise ValueError("missing XY load for selected version")
    return dict(info, topic_version=version, xy_load=load or "PCL source",
                header_sha256=sha256((overlay / impl).read_bytes()).hexdigest())


def outputs(entry, bench, rows):
    order, rate = bench.split("-")
    counts, digests = {}, {}
    for row in rows:
        size = row["points"]
        count = size * int(rate) // 100
        if type(row["inliers"]) is not int or (row["entry"],row["order"],row["rate"],row["inliers"]) != (entry,order,int(rate),count):
            raise ValueError("incorrect entry, order, rate or output")
        pair = [row["cloud_digest"],row["index_digest"]]
        if not all(type(x) is int and 0 <= x < 2**64 for x in pair) or pair != digests.setdefault(str(size),pair):
            raise ValueError("input mismatch")
        counts[str(size)] = count
    return dict(inliers_by_size=counts, input_digests=digests)


class CircleWorkflow(BoardWorkflow):
    def offline(self, args, console, run):
        if run.is_dir():
            context = read(run / "context.json")
            if context["status"] != "complete" or context["build"]["topic_version"] != args.root.parent.name:
                raise ValueError("incomplete run or wrong version")
        super().offline(args, console, run)
