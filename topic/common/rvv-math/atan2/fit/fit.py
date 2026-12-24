"""make fit reads the frozen table and writes a new fit.json under the run log."""
from decimal import Decimal as D, getcontext
import json
import math
from pathlib import Path
import platform
import re
import struct
import sys

getcontext().prec = 70


def residual(z):
    # 半角后在 [0, sqrt(2)-1] 上展开，恢复 (atan(t)/t-1)/z。
    t = z.sqrt()
    u = t / (1 + (1 + z).sqrt())
    p = D(0)
    for k in reversed(range(110)):
        p = 1 / D(2*k + 1) - u*u*p
    return (2*u*p/t - 1) / z


def fit():
    # T8 的零点由 T2 的逆映射生成。在 z 上作 Lagrange 插值。
    roots = [D(0)]
    for _ in range(3):
        roots = [sign*((1+x)/2).sqrt() for x in roots for sign in (-1, 1)]
    nodes = [(1+x)/2 for x in roots]
    coefficients = [D(1)] + [D(0)]*8
    for x in nodes:
        poly = [residual(x)]
        for y in nodes:
            if y != x:
                poly = [(a-b*y)/(x-y) for a, b in zip([0]+poly, poly+[0])]
        for i, a in enumerate(poly, 1):
            coefficients[i] += a
    return coefficients


def bits(x):
    return struct.pack('>f', float(x)).hex()


def evaluate(t, c):
    p = 0
    for a in reversed(c):
        p = a + t*t*p
    return t*p


if __name__ == '__main__':
    c = fit()
    binary = [bits(x) for x in c]
    frozen = [struct.unpack('>f', bytes.fromhex(x))[0] for x in binary]
    header = Path(__file__).resolve().parents[1] / 'experiment/atan2_coefficients.hpp'
    table = re.findall(r'[-+0-9.e]+f\b', header.read_text().split('interpolated[] =')[1])
    if [bits(x[:-1]) for x in table] != binary:
        raise SystemExit('frozen table differs from fit')
    patch = header.parents[1] / 'patch/v1/rvv_math.hpp.patch'
    literals = re.findall(r'-?0x1\.[0-9a-f]+p[+-]\d+f', patch.read_text().split('float c[] =')[1].split('};')[0])
    if [bits(float.fromhex(x[:-1])) for x in literals] != binary:
        raise SystemExit('Split-17 patch differs from fit')
    data = dict(run=sys.argv[2], python=platform.python_version(), digits=getcontext().prec,
                recipe='T8 roots on [0,1], z=t*t, interpolate (atan(t)/t-1)/z',
                coefficients=list(map(str, c)), bits=binary, grid=131073)
    for name, coeff in [('model', list(map(float, c))), ('rounded', frozen)]:
        data[name] = max((abs(evaluate(t, coeff)-math.atan(t)), t)
                         for t in (i/131072 for i in range(data['grid'])))
    with Path(sys.argv[1]).open('x') as out:
        json.dump(data, out, indent=2)
    print(binary, data['model'], data['rounded'])

# 文件说明见 doc/mirror/topic/common/rvv-math/atan2/fit/fit.py.md。
