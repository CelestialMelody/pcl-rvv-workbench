"""根 make fit 用 mpmath 插值并核对冻结的 binary32，输出指定批次 JSON。"""
import json
from pathlib import Path
import platform
import re
import struct
import sys

import mpmath as mp


def word(x):
    return struct.pack('>f', float(x)).hex()


def residual(u):
    if abs(u) < mp.mpf('1e-40'):
        return -mp.mpf('.5')
    return (mp.log1p(u) - u) / (u*u)


def main(output, run):
    mp.mp.dps = 80
    bound = mp.mpf(1)/3
    c = mp.chebyfit(residual, [-bound, bound], 9)
    header = Path(__file__).resolve().parents[1]/'experiment/log_coefficients.hpp'
    body = re.search(r'center\[\]\s*=\s*\{([^}]+)\}', header.read_text())[1]
    frozen = [float.fromhex(x.strip().removesuffix('f')) for x in body.split(',') if x.strip()]
    generated = list(map(word, c))
    actual = list(map(word, frozen))
    grid = [bound*i/4096 for i in range(-4096, 4097)]
    errors = [max(abs(u+u*u*mp.polyval(table, u)-mp.log1p(u)) for u in grid)
              for table in (c, frozen)]
    result = dict(run=run, python=platform.python_version(), mpmath=mp.__version__,
                  digits=mp.mp.dps, recipe='chebyfit (log1p(u)-u)/u^2 [-1/3,1/3] N=9',
                  rounding='binary64 then binary32', descending=list(map(str, c)),
                  generated=generated, frozen=actual, samples=len(grid),
                  ideal_and_frozen_abs=list(map(str, errors)))
    Path(output).write_text(json.dumps(result, indent=2)+'\n')
    if generated != actual or len(c) != 9 or errors[1] > mp.mpf('5e-9'):
        raise SystemExit('coefficient or interpolation mismatch')
    print('Verified 9 binary32 coefficients')


if __name__ == '__main__':
    main(*sys.argv[1:])
# 文件说明见 doc/mirror/topic/common/rvv-math/log/fit/fit.py.md。
