"""为两种编译模式和多种运行方法管理板卡批次、编译记录和离线重算。

主题的 Make 入口通过 BoardWorkflow 提供采样规模、源码归属和结果检查，
本文件共用批次状态、样本配对及报告与绘图的调用流程。
文件说明见 doc/mirror/util/lib/python/perf/workflow.py.md。
"""

import argparse
from dataclasses import dataclass
import json
from pathlib import Path
import re
import shlex
import signal
import subprocess
import sys
from tempfile import TemporaryDirectory
from types import ModuleType
from typing import Callable

from util.command.run import load_console
from util.lib.python.perf.board import BoardInterrupted, check_board, collect, sample_plan
from util.lib.python.perf.plotting import publish_report, report_directory
from util.lib.python.perf.summary import summarize

ROOT = Path(__file__).resolve().parents[4]
METHODS = ('compiler-auto-vec', 'rvv')
MODE_FLAGS = ('-U__RVV10__', '-D__RVV10__')


def write(path, text):
    with TemporaryDirectory(dir=path.parent) as stage:
        pending = Path(stage) / path.name
        pending.write_text(text, encoding='utf-8')
        pending.replace(path)


def save(path, data):
    write(path, json.dumps(data, indent=2, ensure_ascii=False, allow_nan=False) + '\n')


def read(path):
    return json.loads(path.read_text(encoding='utf-8'))


def run_dir(root, run_id, latest_board='latest-board', version_roots=()):
    if version_roots:
        if not run_id:
            raise ValueError('version lookup requires RUN_ID')
        # 多个版本可以共用目录。不同目录的同名批次不能按遍历顺序选择。
        roots = {Path(directory) for _, directory in version_roots}
        runs = [run_dir(directory, run_id, latest_board) for directory in roots]
        matches = [run for run in runs if run.is_dir()]
        if len(matches) > 1:
            raise ValueError(f'RUN_ID={run_id} matches multiple directories; specify the version')
        if not matches:
            raise ValueError(f'board run not found: {run_id}')
        return matches[0]
    if run_id is None:
        pointer = root / latest_board
        if not pointer.is_file():
            raise ValueError('no previous board attempt; choose RUN_ID or run board-benchmark')
        run_id = pointer.read_text(encoding='utf-8').strip()
    if run_id in ('latest-board', latest_board) or not re.fullmatch(r'[a-zA-Z0-9][a-zA-Z0-9_.-]{0,95}', run_id):
        raise ValueError('RUN_ID must be a simple run name')
    run = root / run_id / 'board'
    if run.parent.is_symlink() or run.is_symlink():
        raise ValueError('run directory must be a real directory')
    return run


def add_replay_options(parser, action):
    if action in ('report', 'report-detail', 'plot', 'print-run-id', 'print-run-dir'):
        parser.add_argument('--version-root', action='append', nargs=2, default=[], metavar=('VERSION', 'ROOT'))
    if action == 'plot':
        parser.add_argument('--publish-versions', nargs='+')


def check_run_version(args, console, run, requested, metadata, field='topic_version', aliases=None):
    """核对指定版本。仅凭编号回看时，从记录取得版本并核对所在目录。"""
    locating = args.action.startswith('print-run-')
    if locating and (not isinstance(metadata, dict) or not metadata.get(field)):
        return None
    if (args.version_root and args.action in ('report', 'report-detail')
            and isinstance(metadata, dict) and field not in metadata):
        console.status('warn', 'run', run.parent.name, f'{field.upper()} unknown; historical report only')
        return None
    recorded = metadata.get(field) if isinstance(metadata, dict) else None
    if not isinstance(recorded, str) or not recorded:
        raise ValueError(f'RUN_ID={run.parent.name}: missing or invalid {field}; use print-run-dir to inspect')
    version = aliases.get(recorded, recorded) if aliases else recorded
    if args.version_root:
        roots = dict(args.version_root)
        if version not in roots or Path(roots[version]) != run.parent.parent:
            raise ValueError(f'RUN_ID={run.parent.name}: unsupported or misplaced {field}={recorded}')
        label = version if version == recorded else f'{version} (recorded {recorded})'
        if not locating:
            console.status('info', 'run', run.parent.name, f'{field.upper()}={label}')
    elif version != requested:
        raise ValueError(f'RUN_ID={run.parent.name}: requested {field.upper()}={requested}, recorded {recorded}')
    return version


def cpu_index(value):
    if not value:
        return None
    if not re.fullmatch(r'[0-9]+', value):
        raise ValueError('BOARD_CPU must be a nonnegative integer')
    return int(value)


def version_pointer(pointer, version):
    return pointer if version == 'v1' else f'{pointer}-{version}'


def record_dependency(build_dir, run, mode, unit, headers):
    dependency = build_dir / mode / 'obj' / f'{unit}.o.d'
    contents = dependency.read_text()
    actual = set(contents.split())
    for header in headers:
        if str(header) not in actual:
            raise ValueError(f'{mode}/{unit}: expected dependency {header}')
    write(run / 'build' / f'{mode}-{unit}.d', contents)


def record_build(args, run, program, asm_stem, units, *, rvv_include_dirs=(), source_paths=None):
    evidence = run / 'build'
    common = {}
    rvv_includes = tuple(f'-I{directory}' for directory in rvv_include_dirs)
    source_paths = source_paths or {}
    for mode, flag in zip(METHODS, MODE_FLAGS):
        if not (evidence / f'{asm_stem}-{mode}.asm').is_file():
            raise ValueError(f'missing disassembly for {mode}')
        directory = args.build_dir / mode
        for unit in units:
            record = (directory / 'obj' / f'{unit}.o.command').read_text(encoding='utf-8')
            argv = shlex.split(record)
            flags = argv[argv.index('&&') + 1:argv.index('-MF')]
            if [value for value in flags if value in MODE_FLAGS] != [flag]:
                raise ValueError(f'expected only {flag} in {mode}/{unit}')
            comparable = [value for value in flags if value != flag]
            if mode == 'rvv':
                for include in rvv_includes:
                    if comparable.count(include) != 1:
                        raise ValueError(f'expected one {include} in {mode}/{unit}')
                    comparable.remove(include)
            source = Path(argv[argv.index('-c') + 1]).resolve()
            if unit in source_paths:
                expected = source_paths[unit][mode].resolve()
                if source != expected:
                    raise ValueError(f'{mode}/{unit}: expected compile source {expected}')
                source = source_paths[unit][METHODS[0]].resolve()
            if mode == METHODS[0]:
                common[unit] = comparable, source
            elif (comparable, source) != common[unit]:
                raise ValueError(f'compile source or options differ between modes for {unit}')
            write(evidence / f'{mode}-{unit}.command', record)
        write(evidence / f'{mode}-link.command', (directory / f'{program}.command').read_text(encoding='utf-8'))

    argv, _ = common[units[0]]
    compiler = subprocess.check_output([argv[0], '--version'], text=True).splitlines()[0]
    git = ['git', '--no-optional-locks', '-C', args.pcl]
    rev = subprocess.run([*git, 'rev-parse', 'HEAD'], capture_output=True, text=True)
    dirty = subprocess.check_output([*git, 'status', '--porcelain'], text=True) if rev.returncode == 0 else ''
    return dict(compiler=compiler, flags=[f for f in argv if f.startswith(('-O', '-march=', '-mabi=', '-mrvv-'))],
                pcl_revision=rev.stdout.strip() or 'unversioned', pcl_dirty=bool(dirty))


@dataclass(frozen=True)
class BoardWorkflow:
    topic: str
    benchmark: str
    config: Path
    size_label: str
    parse_sizes: Callable[[str], list[int]]
    build_evidence: Callable[[argparse.Namespace, Path], dict]
    check_outputs: Callable[[list[dict]], dict]
    presentation: ModuleType
    requires_libraries: bool = False
    methods: tuple[str, ...] = METHODS
    latest_board: str = 'latest-board'
    archived_methods: tuple[str, ...] = ()
    figure_root: Path | None = None
    version: str | None = None
    version_field: str = 'topic_version'
    version_aliases: dict[str, str] | None = None

    def plan(self, args):
        sizes = self.parse_sizes(args.sizes)
        if not (1 <= args.rounds < 2**64 and 1 <= args.iterations < 2**64 and 0 <= args.warmup < 2**64):
            raise ValueError('BOARD_ROUNDS and BOARD_ITERATIONS must be positive; BOARD_WARMUP can be zero')
        conditions = dict(sizes=sizes, rounds=args.rounds, iterations=args.iterations, warmup=args.warmup)
        if self.archived_methods:
            conditions['methods'] = list(self.methods)
        return conditions

    def begin(self, args, console, run, conditions):
        if self.latest_board.startswith('latest-board-') and run.parent.name.startswith('latest-board-'):
            raise ValueError('RUN_ID must not start with latest-board-')
        for origin in (ROOT / 'topic', args.pcl, args.install, args.deps):
            if run.resolve().is_relative_to(origin.resolve()):
                raise ValueError('board output overlaps a source or installation directory')
        if run.parent.exists():
            raise ValueError(f'board run already exists: {run.parent.name}')
        if args.dry_run:
            console.status('info', 'preview', self.benchmark,
                           f'{len(conditions["sizes"])} sizes x {args.rounds} rounds x {len(self.methods)} methods, '
                           f'{args.iterations} timed and {args.warmup} warmup calls per sample')
            return
        run.parent.mkdir(parents=True, exist_ok=False)
        run.mkdir()
        save(run / 'context.json', dict(run_id=run.parent.name, topic=self.topic, benchmark=self.benchmark,
                                        source_kind='board', status='building', **conditions))
        write(args.root / self.latest_board, run.parent.name + '\n')
        console.status('info', 'run', run.parent.name, console.path(run))

    def checked_summary(self, run, context):
        raw = (run / 'sample.jsonl').read_text(encoding='utf-8').splitlines()
        rows = [json.loads(line) for line in raw]
        methods = tuple(context.get('methods', self.archived_methods or self.methods))
        if not methods or methods not in (self.methods, self.archived_methods):
            raise ValueError('unknown method list in the run context')
        expected = sample_plan(context['sizes'], context['rounds'], methods)
        for row, (size, number, method) in zip(rows, expected, strict=True):
            if (row['points'], row['round'], row['method'], row['iterations'], row['warmup']) != (
                    size, number, method, context['iterations'], context['warmup']):
                raise ValueError('sample order or conditions differ from the frozen plan')
        checks = self.check_outputs(rows)
        summary = summarize(raw, benchmark=self.benchmark, baseline=methods[0], candidates=methods[1:])
        summary['source_file'] = 'sample.jsonl'
        return summary, checks

    def report_text(self, context=None):
        """已接入配置的主题始终读当前文件。旧主题沿用采集时的说明。"""
        loader = getattr(self.presentation, 'load_report_text', None)
        if loader is not None:
            return loader(self.benchmark)
        if context is not None and 'report_notes' in context:
            return context['report_notes']
        return list(self.presentation.report_notes())

    def collect_run(self, args, console, run, conditions):
        if args.dry_run:
            console.status('info', 'preview', self.benchmark, 'SSH check, deploy, paired sampling and local report')
            return
        path = run / 'context.json'
        context = read(path)
        if context['status'] != 'building' or any(context[k] != v for k, v in conditions.items()):
            raise ValueError('this run is not awaiting the declared sampling plan')
        try:
            text = self.report_text()
            context['report_notes'] = text['notes'] if isinstance(text, dict) else text
            context['build'] = self.build_evidence(args, run)
            context['status'] = 'collecting'
            save(path, context)
            context['board'] = collect(console, args.target, cpu_index(args.cpu), args.build_dir,
                                       run, self.benchmark, conditions['sizes'], args.rounds, args.iterations,
                                       args.warmup, methods=self.methods, progress_config=self.config / 'progress.toml',
                                       libraries=args.library, size_label=self.size_label)
            summary, checks = self.checked_summary(run, context)
            context.update(checks)
            compact = self.presentation.report(summary, context, text)
            detail = self.presentation.report(summary, context, text, detail=True)
            save(run / 'summary.json', summary)
            write(run / 'report.txt', detail.render())
            context['status'] = 'complete'
            save(path, context)
        except (Exception, KeyboardInterrupt) as error:
            save(path, dict(context, status='failed', error=str(error) or 'interrupted'))
            raise
        console.report(compact)
        console.status('info', 'report', run.parent.name, console.path(run / 'report.txt'))
        console.status('pass', 'board', self.benchmark)

    def offline(self, args, console, run):
        if not run.is_dir():
            raise ValueError(f'board run not found: {run.parent.name}')
        context = read(run / 'context.json')
        if (context['topic'], context['benchmark'], context['run_id'], context['source_kind']) != (
                self.topic, self.benchmark, run.parent.name, 'board'):
            raise ValueError('run context does not match the selected board run')
        locating = args.action.startswith('print-run-')
        if not locating and context['status'] != 'complete':
            raise ValueError(f'run {run.parent.name} is {context["status"]}; inspect {console.path(run)}')
        publish = args.action == 'plot' and args.publish_report
        if self.version is not None:
            version = check_run_version(args, console, run, self.version, context.get('build'),
                                        self.version_field, self.version_aliases)
            if publish and args.publish_versions and version not in args.publish_versions:
                publish = False
        if locating:
            print(run.parent.name if args.action == 'print-run-id' else run)
            return
        summary, checks = self.checked_summary(run, context)
        if summary != read(run / 'summary.json') or any(context[key] != value for key, value in checks.items()):
            raise ValueError('recorded summary or output checks differ from sample.jsonl')
        if not (run / 'report.txt').is_file():
            raise ValueError('missing board report.txt')
        publication = report_directory(self.config, self.benchmark) if publish else None
        figure_directory = self.figure_root / self.benchmark if publication and self.figure_root else None
        if args.dry_run:
            console.status('info', 'preview', args.action, console.path(run))
            if publication:
                console.status('info', 'preview', 'publish', console.path(publication))
            if figure_directory:
                console.status('info', 'preview', 'figures', console.path(figure_directory))
        elif args.action == 'plot':
            try:
                if publication:
                    report = self.presentation.report(summary, context, self.report_text())
                with console.progress('plot ' + run.parent.name):
                    output, paper_figures = self.presentation.plot(summary, context, run)
                    if publication:
                        publish_report(publication, report, context['run_id'], paper_figures,
                                       figure_directory=figure_directory)
            except ImportError as error:
                raise RuntimeError('plotting requires vecorge-plot; see doc/config/benchmark-plot.md') from error
            console.status('ok', 'plot', run.parent.name, console.path(output) + ' (paper and detail)')
            if publication:
                console.status('ok', 'publish', self.benchmark, console.path(publication))
            if figure_directory:
                console.status('ok', 'figures', self.benchmark, console.path(figure_directory))
        else:
            text = self.report_text(context)
            console.report(self.presentation.report(summary, context, text, detail=args.action == 'report-detail'))

    def main(self):
        args = parse_args(self.requires_libraries, self.version is not None)
        try:
            console = load_console()
        except (OSError, ValueError, TypeError) as error:
            print(f'invalid console configuration: {error}', file=sys.stderr)
            return 2

        signal.signal(signal.SIGTERM, terminate)
        try:
            if args.action == 'check':
                if args.dry_run:
                    console.status('info', 'preview', 'check-board', 'read-only board and affinity check')
                else:
                    board = check_board(console, args.target, cpu_index(args.cpu))
                    console.status('ok', 'board', board['model'], f'CPU {board["cpu"]}, {board["kernel"]}')
                return 0
            run = run_dir(args.root, args.run_id, self.latest_board, getattr(args, 'version_root', ()))
            if args.action == 'begin':
                self.begin(args, console, run, self.plan(args))
            elif args.action == 'collect':
                self.collect_run(args, console, run, self.plan(args))
            elif args.action == 'build-failed':
                if not args.dry_run:
                    path = run / 'context.json'
                    save(path, dict(read(path), status='failed', error='benchmark build failed'))
            else:
                self.offline(args, console, run)
        except KeyboardInterrupt as error:
            console.status('warn', 'board', args.action, 'interrupted')
            return getattr(error, 'returncode', 130)
        except (OSError, ValueError, KeyError, TypeError, RuntimeError, subprocess.SubprocessError) as error:
            console.status('fail', 'board', args.action, str(error))
            return 1
        return 0


def parse_args(requires_libraries, versioned=False):
    parser = argparse.ArgumentParser(description=__doc__)
    actions = parser.add_subparsers(dest='action', required=True)
    for action in ('check', 'begin', 'build-failed', 'collect', 'report', 'report-detail',
                   'plot', 'print-run-id', 'print-run-dir'):
        sub = actions.add_parser(action)
        if versioned:
            add_replay_options(sub, action)
        sub.add_argument('--dry-run', action='store_true')
        if action == 'plot':
            sub.add_argument('--publish-report', action='store_true')
        if action != 'check':
            sub.add_argument('--root', type=Path, required=True)
            sub.add_argument('--run-id', required=action in ('begin', 'build-failed', 'collect'))
        if action in ('check', 'collect'):
            sub.add_argument('--target', required=True)
            sub.add_argument('--cpu', default='')
        if action in ('begin', 'collect'):
            sub.add_argument('--pcl', required=True, type=Path)
            sub.add_argument('--sizes', required=True)
            for count in ('rounds', 'iterations', 'warmup'):
                sub.add_argument(f'--{count}', type=int, required=True)
        if action == 'begin':
            sub.add_argument('--install', required=True, type=Path)
            sub.add_argument('--deps', required=True, type=Path)
        if action == 'collect':
            sub.add_argument('--build-dir', required=True, type=Path)
            sub.add_argument('--library', required=requires_libraries, type=Path, action='append', default=[])
    return parser.parse_args()


def terminate(signum, _frame):
    signal.signal(signum, signal.SIG_IGN)
    raise BoardInterrupted(signum)
