"""Import with scripts/ on sys.path. Generate and check real polynomial candidates.
NumPy handles tables, SciPy solves sampled linear problems, mpmath checks
finite binary32 outputs against an independent high-precision function.
"""
import struct


def minimax(basis, target, scale=1.0):
    """Minimize max(abs(B @ c - y) / scale). Return c and measured error."""
    import numpy as np
    from scipy.optimize import linprog

    b, y = np.asarray(basis, dtype=float), np.asarray(target, dtype=float)
    if b.ndim != 2 or not b.size or y.shape != (len(b),):
        raise ValueError("expected nonempty (samples, terms) and (samples,)")
    s = np.broadcast_to(np.asarray(scale, dtype=float), y.shape)
    if not all(np.isfinite(a).all() for a in (b, y, s)) or (s <= 0).any():
        raise ValueError("require finite data and strictly positive scale")
    n = b.shape[1]
    # Lower and upper bounds share the same nonnegative maximum error.
    result = linprog(np.r_[np.zeros(n), 1.],
                     A_ub=np.vstack((np.c_[b, -s], np.c_[-b, -s])),
                     b_ub=np.r_[y, -y], bounds=[(None, None)]*n + [(0, None)],
                     method="highs-ds", options={"primal_feasibility_tolerance": 1e-9,
                                                 "dual_feasibility_tolerance": 1e-9})
    if not result.success:
        raise ArithmeticError(result.message)
    c = result.x[:-1]
    observed = float(np.max(np.abs(b @ c - y) / s))
    if not np.isfinite(observed):
        raise ArithmeticError("non-finite residual")
    return c, observed


def float32_table(coefficients):
    """Return (Python float, hex bits) rows via binary64 then binary32."""
    import math
    rows = []
    for x in coefficients:
        raw = struct.pack(">f", float(x))
        v = struct.unpack(">f", raw)[0]
        if not math.isfinite(v):
            raise ValueError("finite values required")
        rows.append((v, raw.hex()))
    if not rows:
        raise ValueError("empty table")
    return rows


def check_abs32(inputs, outputs, reference, digits=70):
    """Check finite unary results. Inputs and outputs rounded to binary32."""
    import mpmath as mp
    worst = None
    with mp.workdps(digits):
        for i, ((x, _), (y, _)) in enumerate(zip(float32_table(inputs),
                                                 float32_table(outputs), strict=True)):
            expected = mp.mpf(reference(mp.mpf(x)))
            if not mp.isfinite(expected):
                raise ValueError("non-finite reference")
            err = abs(mp.mpf(y) - expected)
            if worst is None or err > worst["max_abs"]:
                worst = dict(index=i, x=x, y=y, reference=expected, max_abs=err)
    return dict(samples=i+1, **worst)
