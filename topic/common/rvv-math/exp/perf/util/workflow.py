"""由根 Make 的板卡、报告和汇总入口管理数学实测与构建证据。"""
from functools import partial
from hashlib import sha256
import json
import math
from pathlib import Path
import sys

from methods import ARRAY, BENCHMARKS, REGISTER, methods_for, reference_for
import presentation

ROOT = Path(__file__).resolve().parents[6]
TOPIC = 'common/rvv-math/exp'
sys.path.insert(0, str(ROOT))
from util.lib.python.perf.summary import summarize
from util.lib.python.perf.workflow import BoardWorkflow, record_build, save, write


def parse_sizes(text):
    sizes = [int(value) for value in text.split()]
    if not sizes or len(sizes) != len(set(sizes)) or any(not 1 <= n <= 2**22 for n in sizes):
        raise ValueError('BOARD_SIZES must list distinct element counts in 1..4194304')
    return sizes


def build_evidence(benchmark, args, run):
    program = f'bench_{benchmark}'
    units = ('bench_math', 'exp')
    info = record_build(args, run, program, benchmark, units)
    evidence = run / 'build'
    for mode in ('compiler-auto-vec', 'rvv'):
        obj = args.build_dir / mode / 'obj'
        for unit in units:
            dependencies = (obj / f'{unit}.o.d').read_text()
            if unit == 'exp':
                for name in ('exp.hpp', 'exp_coefficients.hpp'):
                    if str(ROOT / 'topic' / TOPIC / 'experiment' / name) not in dependencies:
                        raise ValueError(f'{mode}: missing experiment dependency {name}')
            write(evidence / f'{mode}-{unit}.d', dependencies)
    paths = ('experiment/exp.cpp', 'experiment/exp.hpp', 'experiment/exp_coefficients.hpp',
             'perf/src/bench_math.cpp')
    sources = [f'topic/{TOPIC}/{path}' for path in paths] + ['util/lib/cpp/perf/timer.hpp']
    info['workbench_source_sha256'] = {
        path: sha256((ROOT / path).read_bytes()).hexdigest() for path in sources
    }
    if benchmark != BENCHMARKS[0]:
        # 记录真实包含的数学头，避免把数组近似误记为寄存器实现。
        deps = (evidence / 'rvv-bench_math.d').read_text().split()
        headers = [Path(p) for p in deps if p.endswith('/pcl/common/impl/rvv_math.hpp')]
        expected = args.pcl / 'common/include/pcl/common/impl/rvv_math.hpp'
        if len(headers) != 1 or headers[0].resolve() != expected.resolve():
            raise ValueError(f'expected register header {expected}, found {headers}')
        info['register_header_sha256'] = sha256(expected.read_bytes()).hexdigest()
        write(evidence / 'rvv_math.hpp', expected.read_text())
    return info


def method_order(benchmark, rows):
    methods = methods_for(benchmark)
    names = {row['method'] for row in rows}
    if names != set(methods):
        raise ValueError('unexpected sample methods')
    return methods


def reference_summary(rows, benchmark, methods):
    reference = reference_for(benchmark)
    candidates = tuple(method for method in methods[1:] if method != reference)
    return summarize((json.dumps(row) for row in rows if row['method'] != methods[0]),
                     benchmark=benchmark, baseline=reference, candidates=candidates)


def check_outputs(benchmark, rows):
    if len({(row['iterations'], row['warmup']) for row in rows}) != 1:
        raise ValueError('expected one run with common iterations and warmup')
    inputs, outputs = {}, {}
    for row in rows:
        size, method = str(row['points']), row['method']
        inp, out, error = (row[k] for k in ('input_checksum', 'checksum', 'max_relative'))
        if any(type(code) is not int or not 0 <= code < 2**64 for code in (inp, out)):
            raise ValueError(f'invalid checksum at {size}/{method}')
        if type(error) not in (int, float) or not math.isfinite(error) or error < 0:
            raise ValueError(f'invalid relative error at {size}/{method}')
        if error > 2.5e-7:
            raise ValueError('relative error exceeds diagnostic budget')
        if inputs.setdefault(size, inp) != inp:
            raise ValueError(f'different input checksum at {size}/{method}')
        result = dict(checksum=out, max_relative=error)
        if outputs.setdefault(size, {}).setdefault(method, result) != result:
            raise ValueError(f'output changed across rounds at {size}/{method}')

    for size, methods in outputs.items():
        if benchmark in (BENCHMARKS[0], 'expf') and methods['rvv-clamp'] != methods['rvv-guarded']:
            raise ValueError(f'in-domain seven-degree mismatch at {size}')
    if benchmark not in (BENCHMARKS[0], 'expf'):
        for size, results in outputs.items():
            if results[ARRAY] != results[REGISTER]:
                raise ValueError(f'array and register outputs disagree at {size}')
    measures = {}
    for group in reference_summary(rows, benchmark, method_order(benchmark, rows))['groups']:
        by_method = {}
        for method, median in group['median_speedup'].items():
            values = [round_['speedup'][method] for round_ in group['rounds']]
            by_method[method] = [median, min(values), max(values)]
        measures[str(group['points'])] = by_method
    return dict(output_checks=outputs, input_checksums=inputs, reference_ratios=measures)


def summarize_file(benchmark, source):
    lines = source.read_text().splitlines()
    rows = [json.loads(line) for line in lines if line.strip()]
    methods = method_order(benchmark, rows)
    summary = summarize(lines, benchmark=benchmark, baseline=methods[0], candidates=methods[1:])
    summary['source_file'] = source.name
    checks = check_outputs(benchmark, rows)
    save(source.with_name('summary.json'), summary)
    save(source.with_name('rvv-reference-ratios.json'), checks['reference_ratios'])
    print(source.with_name('summary.json'))
    print(source.with_name('rvv-reference-ratios.json'))


def main():
    if len(sys.argv) < 3:
        raise SystemExit('expected BENCHMARK ACTION')
    benchmark = sys.argv.pop(1)
    topic = TOPIC
    if benchmark == 'expf':
        offline = ('report', 'report-detail', 'plot', 'print-run-dir', 'print-run-id', 'summarize')
        if sys.argv[1] not in offline or '--publish-report' in sys.argv:
            raise SystemExit('archived input is for offline review only')
        topic = 'common/rvv-math/expf'
    elif benchmark not in BENCHMARKS:
        raise SystemExit(f'expected one of {BENCHMARKS}')
    if sys.argv[1:] and sys.argv[1] == 'summarize':
        if len(sys.argv) != 3:
            raise SystemExit('expected summarize SAMPLE_FILE')
        try:
            summarize_file(benchmark, Path(sys.argv[2]))
        except (OSError, ValueError, KeyError, TypeError) as error:
            raise SystemExit(str(error)) from error
        return 0
    workflow = BoardWorkflow(topic, benchmark, presentation.CONFIG, 'elements', parse_sizes,
                             partial(build_evidence, benchmark), partial(check_outputs, benchmark),
                             presentation, methods=methods_for(benchmark), figure_root=ROOT / 'doc' / 'topic' / TOPIC / 'img', latest_board=f'latest-board-{benchmark}')
    return workflow.main()


if __name__ == '__main__':
    raise SystemExit(main())

# 文件说明见 doc/mirror/topic/common/rvv-math/exp/perf/util/workflow.py.md。
