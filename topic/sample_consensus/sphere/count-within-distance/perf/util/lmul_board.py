"""make lmul-smoke 或 lmul-board 调用，在一把锁内部署、计时并清理。
说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/util/lmul_board.py.md。
"""
import fcntl
import hashlib
import io
import itertools
import json
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tarfile
import time

from lmul import METHODS, PERF, summarize
from pairs import DATA, PLAN, inputs, validate


def remote(cpu, run, smoke):
    from board_worker import board_command, board_info, environment, inspect_program

    def emit(event, **fields):
        print(json.dumps(dict(event=event, run=run, **fields)), flush=True)

    info = board_info(cpu)
    env = dict(os.environ, LD_LIBRARY_PATH=str(Path.cwd()), OMP_NUM_THREADS="1",
               OPENBLAS_NUM_THREADS="1", MKL_NUM_THREADS="1")

    def call(method, *args):
        return subprocess.check_output(board_command(info, "./" + method, *args),
                                       timeout=120, env=env, text=True)

    def ticks():
        line = next(x for x in Path("/proc/stat").read_text().splitlines()
                    if x.startswith(f"cpu{cpu} "))
        return list(map(int, line.split()[1:9]))

    before = ticks()
    time.sleep(1)
    after = ticks()
    if after[3] - before[3] <= 0.9 * (sum(after) - sum(before)):
        raise RuntimeError("requested CPU busy")
    for method in METHODS:
        inspect_program(info, "./" + method, env)
    if any(int(call(m, "--vlen")) != 256 for m in METHODS):
        raise RuntimeError("expected VLEN 256")
    emit("start", board=info)
    for key, spec in inputs().items():
        it, warm = (2, 1) if smoke else PLAN[spec["n"]]
        for number, perm in enumerate(itertools.permutations(METHODS), 1):
            for method in perm:
                row = json.loads(call(method, "--study", spec["order"], spec["n"], it, number, warm))
                validate(row, spec, method, number, it, warm)
                emit("smoke" if smoke else "sample", key=key, variant=method, row=row,
                     state=environment(cpu))
            if smoke:
                emit("done")
                return
    emit("done")


def collect(args):
    from util.lib.python.perf.board import save_study_context

    if not args.lock.is_absolute():
        raise ValueError("SPHERE_LOCK must be absolute")
    names = {"plain": "study/perf/count/compiler-auto-vec", "m2": "study/perf/count/rvv",
             "m1": "m1/study/perf/count/rvv"}
    files = {name: args.build / directory / "bench_count" for name, directory in names.items()}
    files.update({args.library.name: args.library.resolve(),
                  "board_worker.py": PERF.parents[4] / "util/lib/python/perf/board_worker.py",
                  "util/pairs.py": PERF / "util/pairs.py",
                  "util/lmul.py": PERF / "util/lmul.py", "util/lmul_board.py": Path(__file__),
                  "data/inputs.json": DATA / "inputs.json"})
    run = args.output.name
    args.output.mkdir(parents=True, exist_ok=False)
    hashes = "".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {name}\n"
                     for name, p in files.items())
    manifest = args.output / "hashes"
    manifest.write_text(hashes)
    payload = io.BytesIO()
    with tarfile.open(fileobj=payload, mode="w", dereference=True) as tar:
        for name, path in files.items():
            tar.add(path, arcname=name)
        tar.add(manifest, arcname="hashes")
    command = shlex.join(["env", "BOARD_GLIBC_ROOT=" + os.environ.get("BOARD_GLIBC_ROOT", ""),
                          "python3", "-B", "util/lmul_board.py", str(args.cpu), run, args.action])
    script = """set -eu
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
cd "$d"
tar -xf -
sha256sum -c hashes >&2
export PYTHONPATH="$d"
""" + command
    ssh = ["ssh", "-T", "-oBatchMode=yes", "-oStrictHostKeyChecking=yes", "-oUpdateHostKeys=no",
           "-oConnectTimeout=8", "--", args.target, script]
    events = args.output / "events.jsonl"
    args.lock.parent.mkdir(parents=True, exist_ok=True)
    with args.lock.open("a") as lock, events.open("xb") as out, (args.output / "board.log").open("xb") as log:
        fcntl.flock(lock, fcntl.LOCK_EX)
        subprocess.run(ssh, input=payload.getvalue(), stdout=out, stderr=log, check=True)
    lines = events.read_bytes().splitlines(keepends=True)
    if json.loads(lines[0])["event"] != "start" or json.loads(lines[-1])["event"] != "done":
        raise ValueError("incomplete board session")
    raw = b"".join(lines[1:-1])
    if args.action == "board":
        summarize(raw)
        (args.output / "sample.jsonl").write_bytes(raw)
    elif len(lines) != 5:
        raise ValueError("expected three smoke samples")
    save_study_context(args.output, run)
    print(events)
    return raw


if __name__ == "__main__":
    remote(int(sys.argv[1]), sys.argv[2], sys.argv[3] == "smoke")
