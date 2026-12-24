"""采集与 perf-asm 共用的方法名、符号后缀和融合乘加数。"""
KERNELS = {
    'compiler-auto-vec': ('auto', 0),
    'rvv-legacy': ('legacy', 9),
    'rvv-mask': ('mask', 11),
    'rvv-horner': ('horner', 11),
    'rvv-split': ('split', 11),
}
METHODS = tuple(KERNELS)
REFERENCE = 'rvv-horner'
BENCHMARKS = ('log',)
# 文件说明见 doc/mirror/topic/common/rvv-math/log/perf/util/methods.py.md。
