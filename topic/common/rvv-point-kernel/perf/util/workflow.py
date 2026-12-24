#!/usr/bin/env python3
"""从工作台根用 make check-board、board-benchmark、report、report-detail 和 plot 查看或执行测量。

输入为板卡连接、采样计划或已有运行编号。原始数据、上下文、报告和图按运行编号保存。
文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/util/workflow.py.md
"""

import argparse
from hashlib import sha256
import json
from pathlib import Path
import re
import shlex
import signal
import subprocess
import sys
from tempfile import NamedTemporaryFile

ROOT = Path(__file__).resolve().parents[5]
sys.path.insert(0, str(ROOT))
from util.command.run import load_console
from util.lib.python.perf.plotting import publish_report, report_directory
from util.lib.python.perf.summary import summarize
from util.lib.python.perf.workflow import add_replay_options, check_run_version, version_pointer

import presentation

TOPIC = 'common/rvv-point-kernel'
BASELINE = 'compiler-auto-vec'
CANDIDATES = ('field-wise', 'segment')
PROGRESS_CONFIG = Path(__file__).parent.parent / 'config/progress.toml'


class _PlotInterrupted(KeyboardInterrupt):
    returncode = 128 + signal.SIGTERM


def _terminate_plot(signum, _frame):
    # 由绘图入口展开上下文并擦行，忽略收尾期间的重复 SIGTERM。
    signal.signal(signum, signal.SIG_IGN)
    raise _PlotInterrupted


def write_text(path, text):
    """同目录原子替换，离线读者看到完整状态或完整产物。"""
    with NamedTemporaryFile(mode='w', dir=path.parent, encoding='utf-8', delete=False) as stream:
        tmp = Path(stream.name)
        try:
            stream.write(text)
            stream.close()
            tmp.replace(path)
        finally:
            tmp.unlink(missing_ok=True)


def save(path, data):
    write_text(path, json.dumps(data, indent=2, ensure_ascii=False, allow_nan=False) + '\n')


def read(path):
    return json.loads(path.read_text(encoding='utf-8'))


def valid_id(token):
    if (token == 'latest-board' or token.startswith('latest-board-')
            or not re.fullmatch(r'[a-zA-Z0-9][a-zA-Z0-9_.-]{0,95}', token)):
        raise ValueError('RUN_ID must be a simple run name')
    return token


def plan(args):
    if args.sizes is None:
        low, high = args.size_log2_range
        if not 0 <= low <= high <= 22:
            raise ValueError('expected 0 <= BOARD_SIZE_LOG2_MIN <= BOARD_SIZE_LOG2_MAX <= 22')
        sizes = [2**exponent for exponent in range(low, high + 1)]
    else:
        sizes = [int(value) for value in args.sizes.split()]
        if (not sizes or len(sizes) != len(set(sizes)) or
                any(not 1 <= n <= 2**22 for n in sizes)):
            raise ValueError('BOARD_SIZES must list distinct point counts in 1..4194304')
    if not 1 <= args.rounds < 2**64 or not 1 <= args.iterations < 2**64:
        raise ValueError('BOARD_ROUNDS and BOARD_ITERATIONS must be positive benchmark counts')
    if not 0 <= args.warmup < 2**64:
        raise ValueError('BOARD_WARMUP must be a nonnegative unsigned 64-bit count')
    return dict(benchmark=args.benchmark, sizes=sizes, rounds=args.rounds,
                iterations=args.iterations, warmup=args.warmup)


def run_path(root, run_id, version):
    if run_id is None:
        pointer = root / version_pointer('latest-board', version)
        if not pointer.is_file():
            raise ValueError('no previous board attempt; choose RUN_ID or run board-benchmark')
        run_id = pointer.read_text(encoding='utf-8').strip()
    run_dir = root / valid_id(run_id) / 'board'
    if run_dir.parent.is_symlink() or run_dir.is_symlink():
        raise ValueError('run directory must be a real directory')
    return run_dir


def begin(args, console):
    run = run_path(args.root, args.run_id, args.version)
    conditions = plan(args)
    for origin in (ROOT / 'topic', args.pcl, args.install, args.deps):
        if run.resolve().is_relative_to(origin.resolve()):
            raise ValueError('board output overlaps a source or installation directory')
    if run.parent.exists():
        raise ValueError(f'board run already exists: {run.parent.name}')
    if args.dry_run:
        console.status('info', 'preview', args.benchmark,
                       f'{len(conditions["sizes"])} sizes x {args.rounds} rounds x 3 methods, '
                       f'{args.iterations} timed and {args.warmup} warmup passes per sample')
        return
    # 同一编号的 perf/ 保存编译及反汇编，也属于历史记录。
    run.parent.mkdir(parents=True, exist_ok=False)
    run.mkdir()
    save(run / 'context.json', dict(run_id=args.run_id, topic=TOPIC,
                                    topic_version=args.version, source_kind='board',
                                    status='building', **conditions))
    # 最近一次尝试由创建阶段登记。编译、连接或中途采样失败也能按编号定位。
    write_text(args.root / version_pointer('latest-board', args.version), args.run_id + '\n')
    console.status('info', 'run', args.run_id, console.path(run))


def build_info(build_dir, pcl, run, benchmark, topic_version):
    # 记录实际生成本次程序的命令，报告中用工具版本和源码版本定位构建。
    evidence = run / 'build'
    # 构建子 Make 已将反汇编和编译日志写入本次板卡尝试的私有证据目录。
    operation = benchmark.rsplit('_', 1)[-1]
    for method in ('auto', 'fields', 'segment'):
        name = f'{operation}_xyz_{method}.asm'
        if not (evidence / name).is_file():
            raise ValueError(f'missing board build evidence: {name}')
    program = f'bench_{benchmark}'
    root = pcl if topic_version == 'pcl' else build_dir / 'pcl-overlay'
    kernel = f'rvv_point_{operation}'
    headers = ('rvv_point_traits.h', f'{kernel}.h', f'impl/{kernel}.hpp')
    sources = {name: root / 'common/include/pcl' / name for name in headers}
    for mode in ('compiler-auto-vec', 'rvv'):
        prefix = build_dir / mode
        record = (prefix / 'obj' / f'{program}.o.command').read_text()
        dependencies = (prefix / 'obj' / f'{program}.o.d').read_text()
        if mode == 'rvv':
            actual = set(dependencies.split())
            for header in sources.values():
                if str(header) not in actual:
                    raise ValueError(f'{mode}/{program}: expected dependency {header}')
        (evidence / f'compile-{mode}.command').write_text(record)
        (evidence / f'compile-{mode}.d').write_text(dependencies)
        (evidence / f'link-{mode}.command').write_text((prefix / f'{program}.command').read_text())
    argv = shlex.split(record)
    compiler = argv[argv.index('&&') + 1]
    version = subprocess.check_output([compiler, '--version'], text=True).splitlines()[0]
    def revision(path):
        rev = subprocess.run(['git', '-C', path, 'rev-parse', '--short', 'HEAD'],
                             capture_output=True, text=True)
        if rev.returncode:
            return 'unversioned'
        dirty = subprocess.check_output(['git', '-C', path, 'status', '--porcelain'], text=True)
        return rev.stdout.strip() + (' (dirty)' if dirty else '')
    return dict(compiler=version, pcl_revision=revision(pcl),
                pcl_source_sha256={name: sha256(path.read_bytes()).hexdigest() for name, path in sources.items()},
                flags=[a for a in argv if a.startswith(('-march=', '-mabi=', '-mrvv-', '-O'))])


def validate_summary(summary, context):
    """文件内有全部三侧之外，还须覆盖冻结计划里的每个规模和每个轮号。"""
    if summary['benchmark'] != context['benchmark'] or summary['baseline'] != BASELINE:
        raise ValueError('unexpected benchmark or baseline in summary')
    groups = summary['groups']
    if sorted(g['points'] for g in groups) != sorted(context['sizes']):
        raise ValueError('summary point counts differ from the sampling plan')
    for group in groups:
        if (group['warmup'] != context['warmup'] or group['iterations'] != context['iterations']
                or group['round_count'] != context['rounds']
                or [r['round'] for r in group['rounds']] != list(range(1, context['rounds'] + 1))):
            raise ValueError(f'incomplete or mismatched rounds for {group["points"]} points')
        if set(group['median_speedup']) != set(CANDIDATES):
            raise ValueError('summary is missing the requested comparisons')


def _samples_with_order(lines, orders, context):
    for line in lines:
        # 汇总器先校验样本。之后用同一行记录对应规模和轮次内的实际顺序。
        yield line
        if line.strip():
            sample = json.loads(line)
            indexed_input = context.get('indexed_input')
            if indexed_input:
                for field in ('point_type', 'point_bytes', 'point_alignment', 'xyz_offsets',
                              'index_order', 'seed'):
                    if sample.get(field) != indexed_input[field]:
                        raise ValueError(f'indexed input differs at {field}')
                if sample.get('index_digest') != indexed_input['indices'][str(sample['points'])]['index_digest']:
                    raise ValueError('actual point sequence differs from the saved index file')
            rounds = orders.setdefault(sample['points'], {})
            rounds.setdefault(sample['round'], []).append(sample['method'])


def paired_summary(run, context):
    orders = {}
    with (run / 'sample.jsonl').open(encoding='utf-8') as stream:
        summary = summarize(_samples_with_order(stream, orders, context), benchmark=context['benchmark'],
                            baseline=BASELINE, candidates=CANDIDATES)
    validate_summary(summary, context)
    summary['source_file'] = 'sample.jsonl'
    return summary, orders


def board_cpu(value):
    if value == '':
        return None
    if not re.fullmatch(r'[0-9]+', value):
        raise ValueError('BOARD_CPU must be a nonnegative CPU index')
    return int(value)


def collect_run(args, console):
    run = run_path(args.root, args.run_id, args.version)
    expected = plan(args)
    if args.dry_run:
        console.status('info', 'preview', args.benchmark, 'SSH check, deploy, paired sampling and local report')
        return
    context = read(run / 'context.json')
    if (context['status'] != 'building' or context['topic_version'] != args.version
            or not all(context[k] == v for k, v in expected.items())):
        raise ValueError('this run is not awaiting the declared sampling plan')
    try:
        from util.lib.python.perf.board import collect
        report_text = presentation.load_report_text(args.benchmark, context)
        context['status'] = 'collecting'
        context['build'] = build_info(args.build_dir, args.pcl, run, args.benchmark, args.version)
        save(run / 'context.json', context)
        context['board'] = collect(console, args.target, board_cpu(args.cpu), args.build_dir,
                                   run, args.benchmark, expected['sizes'], args.rounds, args.iterations,
                                   args.warmup, methods=(BASELINE, *CANDIDATES), progress_config=PROGRESS_CONFIG)
        summary, orders = paired_summary(run, context)
        save(run / 'summary.json', summary)
        context['status'] = 'complete'
        report = presentation.build_report(summary, context, report_text, orders=orders)
        detail = presentation.build_report(summary, context, report_text, orders=orders, detail=True)
        write_text(run / 'report.txt', detail.render())
        save(run / 'context.json', context)
    except (Exception, KeyboardInterrupt) as error:
        context['status'] = 'failed'
        context['error'] = str(error) or 'interrupted'
        save(run / 'context.json', context)
        raise
    console.report(report)
    console.status('info', 'report', args.run_id, console.path(run / 'report.txt'))
    console.status('pass', 'board', args.benchmark)


def offline(args, console):
    run = run_path(args.root, args.run_id, args.version)
    if not run.is_dir():
        raise ValueError(f'board run not found: {run.parent.name}')
    if args.action in ('print-run-id', 'print-run-dir'):
        if (run / 'context.json').is_file():
            check_run_version(args, console, run, args.version, read(run / 'context.json'))
        print(run.parent.name if args.action == 'print-run-id' else run)
        return
    context = read(run / 'context.json')
    if context['status'] != 'complete':
        raise ValueError(f'run {run.parent.name} is {context["status"]}; inspect {console.path(run)}')
    if (context['run_id'] != run.parent.name or context['topic'] != TOPIC
            or context.get('benchmark') not in presentation.load_benchmarks()):
        raise ValueError('run context does not match the selected topic and run ID')
    if context.get('source_kind') not in ('board', 'synthetic'):
        raise ValueError('expected a physical board run or an explicitly labeled synthetic fixture')
    check_run_version(args, console, run, args.version, context)
    for filename in ('sample.jsonl', 'report.txt'):
        if not (run / filename).is_file():
            raise ValueError(f'missing {filename} in run {run.parent.name}')
    summary = read(run / 'summary.json')
    verified, orders = paired_summary(run, context)
    if summary != verified:
        raise ValueError('summary.json differs from the paired samples in sample.jsonl')
    publication = None
    if args.action == 'plot' and args.publish_report:
        if context['source_kind'] != 'board':
            raise ValueError('publication requires a physical board run')
        publication = report_directory(presentation.CONFIG, context['benchmark'])
    if args.dry_run:
        console.status('info', 'preview', args.action, console.path(run))
        if publication:
            console.status('info', 'preview', 'publish', console.path(publication))
    elif args.action == 'report':
        text = presentation.load_report_text(context['benchmark'], context)
        console.report(presentation.build_report(summary, context, text, orders=orders, detail=args.detail))
    else:
        previous = signal.signal(signal.SIGTERM, _terminate_plot)
        try:
            with console.progress('plot ' + run.parent.name):
                output, paper_pngs = presentation.plot(summary, context, run)
                if publication:
                    text = presentation.load_report_text(context['benchmark'], context)
                    report = presentation.build_report(summary, context, text, orders=orders)
                    publish_report(publication, report, context['run_id'], paper_pngs)
        except ImportError as error:
            raise RuntimeError('plotting requires vecorge-plot in the selected Python environment. '
                               'See doc/config/benchmark-plot.md.') from error
        finally:
            signal.signal(signal.SIGTERM, previous)
        console.status('ok', 'plot', run.parent.name,
                       f'{console.path(output)} (paper and detail in PNG, SVG, PDF)')
        if publication:
            console.status('ok', 'publish', context['benchmark'], console.path(publication))


def parse_args():
    parser = argparse.ArgumentParser(description='Physical board workflow for xyz point benchmarks.')
    parser.add_argument('--version', default='v1')
    try:
        benchmarks = tuple(presentation.load_benchmarks())
    except ValueError as error:
        parser.error(str(error))
    actions = parser.add_subparsers(dest='action', required=True)
    for action in ('check', 'begin', 'collect', 'build-failed', 'report', 'plot', 'print-run-id', 'print-run-dir'):
        p = actions.add_parser(action)
        add_replay_options(p, action)
        p.add_argument('--dry-run', action='store_true')
        if action == 'plot':
            p.add_argument('--publish-report', action='store_true')
        if action == 'report':
            p.add_argument('--detail', action='store_true', help='show paired ranges and per-round measurements')
        if action != 'check':
            p.add_argument('--root', type=Path, required=True)
            p.add_argument('--run-id', required=action in ('begin','collect','build-failed'))
        if action in ('check','collect'):
            p.add_argument('--target', required=True)
            p.add_argument('--cpu', default='')
        if action in ('begin','collect'):
            p.add_argument('--benchmark', choices=benchmarks, required=True)
            sizes = p.add_mutually_exclusive_group(required=True)
            sizes.add_argument('--sizes')
            sizes.add_argument('--size-log2-range', nargs=2, type=int, metavar=('MIN', 'MAX'))
            p.add_argument('--rounds', type=int, required=True)
            p.add_argument('--iterations', type=int, required=True)
            p.add_argument('--warmup', type=int, required=True)
            p.add_argument('--pcl', type=Path, required=True)
        if action == 'begin':
            p.add_argument('--install', type=Path, required=True)
            p.add_argument('--deps', type=Path, required=True)
        if action == 'collect':
            p.add_argument('--build-dir', type=Path, required=True)
    return parser.parse_args()


def main():
    args = parse_args()
    try:
        console = load_console()
    except (OSError, ValueError, TypeError) as error:
        print(f'invalid console configuration: {error}', file=sys.stderr)
        return 2
    try:
        if args.action == 'check':
            if args.dry_run:
                console.status('info','preview','check-board','read-only physical board and affinity check')
            else:
                from util.lib.python.perf.board import check_board
                info = check_board(console, args.target, board_cpu(args.cpu))
                console.status('ok','board',str(info['model']),f'CPU {info["cpu"]}, {info["kernel"]}')
        elif args.action == 'begin':
            begin(args, console)
        elif args.action == 'collect':
            collect_run(args, console)
        elif args.action == 'build-failed':
            if not args.dry_run:
                path = run_path(args.root, args.run_id, args.version) / 'context.json'
                data = read(path)
                if data['status'] == 'building':
                    save(path, dict(data, status='failed', error='benchmark build failed'))
        else:
            offline(args, console)
    except KeyboardInterrupt as error:
        console.status('warn', 'board', args.action, 'interrupted')
        return getattr(error, 'returncode', 130)
    except (OSError, ValueError, KeyError, TypeError, RuntimeError, subprocess.SubprocessError) as error:
        code = getattr(error, 'returncode', 1)
        console.status('warn' if code in (130, 143) else 'fail', 'board', args.action, str(error))
        return code if code in (130, 143) else 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
