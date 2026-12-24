"""从根 Makefile 采集、归一化或重放 selectWithinDistance。见 doc/mirror/topic/sample_consensus/circle2d/select-within-distance/perf/util/workflow.py.md。"""
from functools import partial
import sys

from util.lib.python.perf.workflow import ROOT
import archive
import evidence
import presentation

TOPIC = 'sample_consensus/circle2d/select-within-distance'


class Workflow(evidence.CircleWorkflow):
    def checked_summary(self, run, context):
        if self.benchmark.startswith(('main-', 'repeat-')):
            kind, bench = self.benchmark.split('-', 1)
            sizes, rounds, _, _ = archive.PLANS[kind]
            if (context['archive'] != kind or context['methods'] != list(archive.METHODS)
                    or context['sizes'] != list(sizes) or context['rounds'] != rounds
                    or context['warmup'] != 3):
                raise ValueError('archive context mismatch')
            lines = (run / 'sample.jsonl').read_text().splitlines()
            summary, checks = archive.compute(lines, kind, bench)
            if context['iterations'] != [g['iterations'] for g in summary['groups']]:
                raise ValueError('archive iteration mismatch')
            return summary, checks
        return super().checked_summary(run, context)


def main():
    version, bench, kind = sys.argv[1:4]
    del sys.argv[1:4]
    if kind != 'live' and kind not in archive.PLANS:
        raise ValueError('unknown ARCHIVE')
    if kind != 'live' and version != 'pcl':
        raise ValueError('archive contains all methods; omit TOPIC_VERSION')
    if sys.argv[1] == 'normalize':
        del sys.argv[1]
        archive.normalize(TOPIC, kind, bench, presentation)
        return 0
    benchmark = bench if kind == 'live' else f'{kind}-{bench}'
    workflow = Workflow(
        TOPIC, benchmark, presentation.CONFIG, 'indices', evidence.sizes,
        partial(evidence.build, archive.ENTRY, version, bench),
        partial(evidence.outputs, archive.ENTRY, bench), presentation, requires_libraries=True,
        figure_root=ROOT / 'doc' / 'topic' / TOPIC / 'img')
    return workflow.main()


if __name__ == '__main__':
    try:
        raise SystemExit(main())
    except (ValueError, OSError, KeyError, TypeError) as error:
        print(f'Circle2D: {error}', file=sys.stderr)
        raise SystemExit(1)
