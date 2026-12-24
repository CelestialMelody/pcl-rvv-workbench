"""从 make lmul-check、lmul-report、lmul-plot 或 lmul-board 核验三程序、配对和输出。
说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/util/lmul.py.md。
"""
import argparse
import json
from pathlib import Path
import subprocess

from pairs import METHODS as GROUPS, archive, inputs, read_lmul, summarize as aggregate, validate

PERF = Path(__file__).resolve().parents[1]
METHODS = GROUPS["lmul"]


def check_logs(root):
    for mode, method in [("compiler-auto-vec", "plain"), ("rvv", "m2"), ("m1/rvv", "m1")]:
        log = root / ("m1" if "/" in mode else "") / "study/perf/count"
        lines = (log / f"verify-{mode.split('/')[-1]}-study.log").read_text().splitlines()
        for spec, line in zip(inputs().values(), lines, strict=True):
            validate(json.loads(line), spec, method, 0, 0, 0)
    print("Verified 27 counts and index digests")


def summarize(raw):
    run, rows = read_lmul(raw)
    return aggregate("lmul", rows, run)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("count-history", "count-history-plot", "report", "report-detail", "plot", "check", "board", "smoke"))
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--samples", type=Path)
    parser.add_argument("--kind", choices=GROUPS, default="lmul")
    parser.add_argument("--publish-report", action="store_true")
    parser.add_argument("--build", type=Path)
    parser.add_argument("--target")
    parser.add_argument("--cpu", type=int)
    parser.add_argument("--library", type=Path)
    parser.add_argument("--lock", type=Path)
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()
    if args.dry_run:
        print(args)
        return
    if args.action.startswith("count-history"):
        from presentation import history
        history(args.output, args.action == "count-history-plot")
    elif args.action == "check":
        check_logs(args.output)
    elif args.action in ("board", "smoke"):
        from lmul_board import collect
        from presentation import display, load_report_text
        text = load_report_text("lmul")
        raw = collect(args)
        if args.action == "board":
            display(summarize(raw), args.output, text)
    else:
        from presentation import display, load_report_text
        if args.samples:
            if args.kind != "lmul":
                raise ValueError("access reads only frozen triples")
            result = summarize(args.samples.read_bytes())
        else:
            result = archive(args.kind)
        dest = args.output / ("history" if result["run"] is None else "replay")
        display(result, dest, load_report_text(args.kind), action=args.action,
                publish=args.publish_report)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, TypeError, OSError, RuntimeError, subprocess.SubprocessError) as exc:
        raise SystemExit(f"sphere comparison: {exc}")
