"""Generate private width-dispatch sources from four overlays via make lmul-probes."""

from pathlib import Path
import sys

root = Path(sys.argv[1]).resolve()


def folder(m):
    return root / ('' if m == 'm8' else m) / 'perf'


methods = ['m1', 'm2', 'm4', 'm8']
forced = len(sys.argv) == 3 and sys.argv[2] == 'forced'
d = root / 'probes'
if forced:
    d = d / 'forced'
include = d / 'include/pcl/recognition'
include.mkdir(parents=True, exist_ok=True)
header = (folder('m8') / 'pcl-overlay/recognition/include/pcl/recognition/dotmod.h').read_text()
a = header.index('      void\n      detectTemplatesRVV (')
b = header.index(' const;', a) + 7
header = (
    header[:a]
    + '\n'.join(header[a:b].replace('detectTemplatesRVV', 'detectTemplates' + m) for m in methods)
    + header[b:]
)
(include / 'dotmod.h').write_text(header)


def source(m):
    return (folder(m) / 'pcl-overlay/recognition/src/dotmod.cpp').read_text()


s = source('m8')
for start, end in [
    ('std::size_t\ndotmodScoreWindowDirectRVV(', '\n} // namespace'),
    ('void\npcl::DOTMOD::\ndetectTemplatesRVV (', '\n#endif // defined(__RVV10__)'),
]:
    a = s.index(start)
    b = s.index(end, a)

    def part(m):
        orig = source(m)
        return (
            orig[orig.index(start) :]
            .split(end, 1)[0]
            .replace('detectTemplatesRVV', 'detectTemplates' + m)
            .replace('dotmodScoreWindowDirectRVV', 'scoreWindow' + m)
        )

    s = s[:a] + '\n'.join(part(m) for m in methods) + s[b:]
target = '  detectTemplatesRVV (modalities, template_response_threshold, detections, bin_size);'
if s.count(target) != 1:
    raise ValueError('unexpected public dispatch')
s = s.replace(
    target,
    """  const auto width = template_width_ / bin_size;
  if (width <= 32) return detectTemplatesm1(modalities, template_response_threshold, detections, bin_size);
  if (width <= 64) return detectTemplatesm2(modalities, template_response_threshold, detections, bin_size);
  if (width <= 128) return detectTemplatesm4(modalities, template_response_threshold, detections, bin_size);
  return detectTemplatesm8(modalities, template_response_threshold, detections, bin_size);""",
)
if forced:
    # Keep all four loop bodies, but remove the width decision in the public entry.
    start = s.index('  const auto width = template_width_')
    s = s[:start] + s[s.index('  return detectTemplatesm8', start):]
(d / 'dotmod.cpp').write_text(s)
bench = 'bench_dotmod_detect_templates'
drv = (
    (Path(__file__).resolve().parents[1] / 'perf' / 'src' / (bench + '.cpp'))
    .read_text()
    .replace('group = DOTMOD_STRING(DOTMOD_GROUP);', 'group = "select";')
)
# No configuration probe for a program with no single group.
drv = (
    drv[: drv.index('  if (argc == 3 && option == "--probe")')]
    + drv[drv.index('  if (argc == 10 && (option == "--window"') :]
)
if forced:
    drv = drv.replace('group = "select";','group = "forced";')
(d / (bench + '.cpp')).write_text(drv)
