"""Plan, collect and replay five DOTMOD methods. Run via the lmul-* Make targets."""

import argparse
import fcntl
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tarfile
import time

ROOT = Path(__file__).resolve().parents[5]
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
METHODS = ['plain', 'm1', 'm2', 'm4', 'm8']
WIDTHS = [24, 32, 48, 64, 96, 128, 192, 256]


def cases(profile):
    if profile == 'narrow':
        return [
            [w, w * 3 // 4, 24, 16, n] for w, n in [(32, 64), (64, 6), (96, 3), (128, 3), (256, 1)]
        ]
    if profile == 'pilot':
        return [[32, 24, 24, 16, 2], [48, 24, 33, 11, 1]]
    if profile == 'height':
        return [[80, h + 32, 24, h, 3] for h in [4, 8, 16, 32]]
    if profile == 'shallow':
        return [[w + 32, 20, w, 4, 3] for w in WIDTHS]
    if profile == 'controlled':
        return [[w + 32, 32, w, 16, 1] for w in WIDTHS]
    if profile == 'edges':
        return [
            [w + 32, 32, w, 16, 2] for w in [31, 32, 33, 63, 64, 65, 127, 128, 129, 255, 256, 257]
        ]
    if profile == 'holdout':
        return [[w + 32, 32, w, 16, 2] for w in [40, 56, 80, 112, 160, 224]]
    if profile == 'fixed':
        return [[272, 24, w, 16, 1] for w in WIDTHS]
    raise ValueError('unknown study profile')


def orders(batch, profile):
    base = [METHODS, METHODS[::2] + METHODS[1::2], METHODS[2:] + METHODS[:2]][batch - 1]
    rotations = [base[i:] + base[:i] for i in range(5)]
    seq = rotations + [r[::-1] for r in rotations]
    if batch == 2:
        seq.reverse()
    if batch == 3:
        seq = seq[1::2] + seq[::2]
    return seq[: 1 if profile == 'pilot' else 10 if profile == 'narrow' else 5]


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def collect(args, run):
    from util.lib.python.perf.board import save_study_context

    if (
        not args.lock
        or not args.lock.is_absolute()
        or not args.target
        or args.target.startswith('-')
    ):
        raise ValueError('set an absolute DOTMOD_LOCK and BOARD_TARGET')
    shapes = cases(args.profile)
    run.mkdir(parents=True)
    stage = run / 'build'
    stage.mkdir()
    for m in METHODS:
        b = args.build / (m if m not in ('plain', 'm8') else '') / 'perf'
        mode = 'compiler-auto-vec' if m == 'plain' else 'rvv'
        folder = b / mode
        shutil.copy2(folder / 'bench_dotmod_detect_templates', stage / m)
        shutil.copytree(folder / 'obj', run / 'objects' / m / 'obj')
        shutil.copy2(
            folder / 'bench_dotmod_detect_templates.command', run / 'objects' / m / 'link.command'
        )
        if m != 'plain':
            shutil.copy2(b / 'pcl-overlay/recognition/src/dotmod.cpp', run / 'objects' / m)
    shutil.copy2(HERE / 'collect_groups.py', stage)
    shutil.copy2(ROOT / 'util/lib/python/perf/board_worker.py', stage)
    plan = dict(
        run=args.run,
        profile=args.profile,
        batch=args.batch,
        version='v1',
        cases=shapes,
        orders=orders(args.batch, args.profile),
        cpu=args.cpu,
        glibc_root=os.environ.get('BOARD_GLIBC_ROOT', ''),
        elf={m: sha(stage / m) for m in METHODS},
    )
    plan['sources'] = {m: sha(run / 'objects' / m / 'dotmod.cpp') for m in METHODS[1:]}
    plan['objects'] = {m: sha(run / 'objects' / m / 'obj' / 'dotmod.o') for m in METHODS}
    plan['driver'] = sha(HERE.parent / 'src' / 'bench_dotmod_detect_templates.cpp')
    (stage / 'plan.json').write_text(json.dumps(plan))
    shutil.copy2(stage / 'plan.json', run)
    with tarfile.open(run / 'deploy.tar', 'w') as archive:
        for f in stage.iterdir():
            archive.add(f, arcname=f.name)
    command = """set -eu
d=$(mktemp -d /tmp/dotmod-XXXXXXXX)
trap 'rm -rf -- "$d"' EXIT
cd "$d"
tar -xf -
python3 -B collect_groups.py"""
    with (
        args.lock.open('a') as lock,
        (run / 'events.jsonl').open('x') as out,
        (run / 'deploy.tar').open('rb') as src,
    ):
        start = time.monotonic()
        fcntl.flock(lock, fcntl.LOCK_EX)
        acquired = time.monotonic()
        try:
            subprocess.run(
                [
                    'ssh',
                    '-T',
                    '-oBatchMode=yes',
                    '-oConnectTimeout=10',
                    '-oUpdateHostKeys=no',
                    args.target,
                    command,
                ],
                stdin=src,
                stdout=out,
                check=True,
            )
        finally:
            fcntl.flock(lock, fcntl.LOCK_UN)
            (run / 'time.json').write_text(
                json.dumps(dict(wait=acquired - start, held=time.monotonic() - acquired))
            )
    save_study_context(run, args.run)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('action')
    ap.add_argument('--root', type=Path, required=True)
    ap.add_argument('--run', required=True)
    ap.add_argument('--archive', default='')
    ap.add_argument('--profile', default='narrow')
    ap.add_argument('--batch', type=int, choices=[1, 2, 3], default=1)
    ap.add_argument('--target')
    ap.add_argument('--cpu', type=int)
    ap.add_argument('--build', type=Path)
    ap.add_argument('--lock', type=Path)
    a = ap.parse_args()
    if not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_.-]*', a.run):
        raise ValueError('invalid RUN_ID')
    run = a.root / a.run / 'lmul'
    if a.archive:
        if a.action == 'lmul-board' or not re.fullmatch(r'[a-z]+-[123]', a.archive):
            raise ValueError('DOTMOD_ARCHIVE requires a saved profile-batch and a replay goal')
        run = run / 'archive' / a.archive
    if a.action == 'lmul-board':
        collect(a, run)
        from group_report import replay

        replay(run, 'lmul-report')
    elif a.action == 'lmul-dir':
        print(run)
    else:
        from group_report import replay

        replay(run, a.action, a.archive)


if __name__ == '__main__':
    try:
        main()
    except (OSError, KeyError, ValueError, TypeError, subprocess.CalledProcessError) as error:
        sys.exit(f'DOTMOD study failed: {error}')
