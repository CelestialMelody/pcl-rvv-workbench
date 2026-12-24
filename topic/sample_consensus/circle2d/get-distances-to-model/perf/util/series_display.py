"""从核对过的同批组生成每项用时、逐轮倍率和并列图。
由 make series-report 或 series-plot 调用。见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/util/series_display.py.md。
"""
from pathlib import Path
from statistics import median

from vecorge_console import Report, Table
from util.lib.python.perf import config as cfg
from util.lib.python.perf.plotting import (Panel, publish_report, report_directory,
                                           save_plots, series_from_summary)
from util.lib.python.perf.workflow import ROOT, write
from presentation import CONFIG, METHODS, load_report_text

TOPIC = 'sample_consensus/circle2d/get-distances-to-model'


def result_tables(ctx, groups, text):
    if ctx['kind'] == 'events':
        rows = []
        for name, series in groups.items():
            window, event = name.split(':')
            for group in series:
                for method in METHODS[:3]:
                    values = [r['counters'][method]['per_index'] for r in group['rounds']]
                    rows.append((window.split('-')[0], event, text['methods'][method],
                                 f'{median(values):.6f}', f'{min(values):.6f}', f'{max(values):.6f}'))
        return [Table(*text['counters'], rows, right=(3, 4, 5))]

    rows, diagnostics = [], []
    for name, series in groups.items():
        for g in series:
            n = g['points']
            for m in METHODS[:3]:
                cost = g['median_ns_per_point'][m]
                ratios = [r['speedup'].get(m, 1.) for r in g['rounds']]
                rows.append((name, n, g['iterations'], text['methods'][m], f'{cost:.5f}',
                             f'{cost*n/1000:.5f}', f'{median(ratios):.5f}',
                             f'{min(ratios):.5f}', f'{max(ratios):.5f}'))
            # 各轮分母相同，每项耗时之比等于该轮总耗时之比。
            ratios = [r['ns_per_point']['fields']/r['ns_per_point']['segment'] for r in g['rounds']]
            diagnostics.append((name, n, f'{median(ratios):.5f}', f'{min(ratios):.5f}', f'{max(ratios):.5f}'))
    sections = [Table(*text['scale'], rows, right=(1,2,4,5,6,7,8)),
                Table(*text['direct'], diagnostics, right=(1,2,3,4))]
    return sections


def tables(ctx, groups, run):
    text = load_report_text(ctx['kind'])
    board = ctx['board']
    sections = result_tables(ctx, groups, text)
    notes = text['notes'] if ctx['kind'] != 'events' else [text['diagnostic']['note']]
    return Report(text['title'], [
        ('run', ctx['run_id']), ('PCL revision', ctx['revision']),
        (text['context']['board'], board['model']),
        (text['context']['cpu'], f"{board['cpu']} / {board['vlen_bits']} bits"),
        (text['context']['compiler'], ctx['compiler']),
        ('glibc', board['runtime']['glibc_version']),
        (text['context']['input'], ctx['kind']), ('Rounds', str(ctx['rounds'])), (text['context']['flags'], ' '.join(
            f for f in (run/'v1-compiler-auto-vec.command').read_text().split()
            if f.startswith(('-O','-march=','-mabi=','-mrvv-')))),
        (text['context']['warmup'], str(ctx['warmup'])),
    ], sections, notes)


def paired(stem, sizes, lines, *, x_axis, y_axis, reference, details, style, titles):
    from vecorge_plot import PlotPanel, save_two_panel_plot
    half = len(lines)//2
    left, right = (PlotPanel(sizes, section, x_axis, label)
                   for section, label in zip((lines[:half], lines[half:]), titles))
    return save_two_panel_plot(stem, left, right, y_axis=y_axis, reference=reference,
                               details=details, style=style)


def draw(ctx, groups, run):
    from functools import partial
    from vecorge_plot import Axis, Details, Style
    panels = []
    with cfg.configuration(CONFIG/'plot.toml') as data:
        cfg.table(data, ('style','series','axes','detail','comparison'), 'plot')
        lines = cfg.series_styles(data, METHODS)
        style = Style(**data['style'])
        a = data['axes']
        spec = cfg.table(data['comparison'], ('left','right','cost','cost_scale','title',
                                             'context','notes'), 'comparison')
        titles = [cfg.text(spec[s], s) for s in ('left','right')]
        rates = sorted({name.split('-')[1] for name in groups})
        for rate in rates:
            # 两栏从同一批次读取，各自使用本顺序的通用耗时。
            sides = [groups[order+'-'+rate] for order in ('ascending','shuffle')]
            sizes = [g['points'] for g in sides[0]]
            ticks = [(n, f'{n:,}') for n in sizes if n in (64,256,1024,4096,16384,65536)]
            x = Axis(cfg.text(a['x_label'],'x_label'),a['x_scale'],ticks=ticks)
            fields = dict(rate=rate,board=ctx['board']['model'],rounds=ctx['rounds'],
                          glibc=ctx['board']['runtime']['glibc_version'],run_id=ctx['run_id'])
            detail = Details(cfg.expand(spec['title'],fields,'title'),
                             cfg.paragraphs(spec['context'],fields,'context'),
                             cfg.paragraphs(spec['notes'],fields,'notes'))
            for metric, methods, y, ref in (
                ('ns_per_point', METHODS[:3], Axis(cfg.text(spec['cost'],'cost'),spec['cost_scale']), None),
                ('speedup', METHODS[1:3], Axis(cfg.text(a['speedup_label'],'speedup'),a['speedup_scale']),1)):
                values = [series_from_summary(side,m,metric,lines[m]) for side in sides for m in methods]
                panels.append(Panel(f'{metric}-{rate}', values, x, y, detail, ref))
        out, figures = save_plots(run,sizes,panels,style=style,
                                  render=partial(paired,titles=titles),paper_format='svg')
        for f in out.glob('*/*.svg'):
            write(f, ''.join(line.rstrip()+'\n' for line in f.read_text().splitlines()))
        return out, figures


def display(args, console, run, ctx, groups):
    report = tables(ctx,groups,run)
    if args.action == 'series-report':
        write(run/'report.txt',report.render())
        console.report(report)
        return
    if ctx['kind']!='scale':
        raise ValueError('only the full scale batch has matched access orders')
    out, figures = draw(ctx,groups,run)
    if args.publish_report:
        publish_report(report_directory(CONFIG,'scale'),report,ctx['run_id'],figures,
                       figure_directory=ROOT/'doc/topic'/TOPIC/'img/scale')
    console.status('ok','plot',TOPIC,str(out))
