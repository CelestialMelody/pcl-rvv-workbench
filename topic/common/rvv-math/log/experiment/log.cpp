/*
 * Software License Agreement (BSD License)
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *
 *  Copyright (c) 2026
 *
 *  All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *   * Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *   * Redistributions in binary form must reproduce the above
 *     copyright notice, this list of conditions and the following
 *     disclaimer in the documentation and/or other materials provided
 *     with the distribution.
 *   * Neither the name of the copyright holder(s) nor the names of its
 *     contributors may be used to endorse or promote products derived
 *     from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 *  FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 *  COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 *  INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 *  BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 *  LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 *  CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 *  LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 *  ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *  POSSIBILITY OF SUCH DAMAGE.
 */

// 从 make verify 或 perf-build 编译。历史核保留先算后选的异常行为。
#include "log.hpp"
#include "log_coefficients.hpp"
#include <cmath>
#include <limits>
#include <riscv_vector.h>
#include <stdexcept>
namespace logarithm {
using M = Method;
std::size_t vector_lanes() { return __riscv_vsetvlmax_e32m2(); }
float scalar(M method, float x) {
  unsigned b = bits(x);
  if (method == M::compiler_auto_vec || b == 0 || b >= 0x7f800000u) {
    if (method == M::legacy && (b & 0x7fffffff) > 0x7f800000)
      return x;
    return std::log(x);
  }
  bool sub = b < 0x800000;
  if (sub)
    b = bits(x * 0x1p24f);
  bool old = method == M::legacy;
  int e = (int(b) - (old ? 0x3f800000 : 0x3f2aaaab)) >> 23;
  float u = value(b - unsigned(e) * 0x800000u) - 1;
  float k = float(e - (sub ? 24 : 0));
  if (old) {
    float p = legacy[0];
    for (int i = 1; i < 8; i++)
      p = std::fma(p, u, legacy[i]);
    return std::fma(k, lo, k * hi) + p;
  }
  float p = center[0], t = u * u;
  if (method == M::split) {
    float q = center[1];
    for (int i = 2; i <= 8; i += 2)
      p = std::fma(p, t, center[i]);
    for (int i = 3; i <= 7; i += 2)
      q = std::fma(q, t, center[i]);
    p = std::fma(q, u, p);
  } else
    for (int i = 1; i <= 8; i++)
      p = std::fma(p, u, center[i]);
  return std::fma(k, hi, std::fma(k, lo, std::fma(t, p, u)));
}
extern "C" void log_auto(const float *x, float *y, std::size_t n) {
  for (std::size_t i = 0; i < n; i++)
    y[i] = std::log(x[i]);
}
#ifdef __RVV10__
inline vfloat32m2_t old_core(vfloat32m2_t x, const std::size_t vl) {
  // 次正规：x * 2^24 正规化，指数补偿 -24
  const vuint32m2_t ix0 = __riscv_vreinterpret_v_f32m2_u32m2(x);
  const vuint32m2_t e8_0 =
      __riscv_vand_vx_u32m2(__riscv_vsrl_vx_u32m2(ix0, 23, vl), 255, vl);
  const vuint32m2_t mbits0 = __riscv_vand_vx_u32m2(ix0, 0x7fffffu, vl);
  const vbool16_t is_sub =
      __riscv_vmand_mm_b16(__riscv_vmseq_vx_u32m2_b16(e8_0, 0, vl),
                           __riscv_vmsne_vx_u32m2_b16(mbits0, 0, vl), vl);
  const vfloat32m2_t x_scaled = __riscv_vfmul_vf_f32m2(x, 0x1p24f, vl);
  x = __riscv_vmerge_vvm_f32m2(x, x_scaled, is_sub, vl);
  const vuint32m2_t ix = __riscv_vreinterpret_v_f32m2_u32m2(x);
  const vuint32m2_t e8 =
      __riscv_vand_vx_u32m2(__riscv_vsrl_vx_u32m2(ix, 23, vl), 255, vl);
  const vint32m2_t e_bias = __riscv_vreinterpret_v_u32m2_i32m2(e8);
  vint32m2_t e = __riscv_vsub_vx_i32m2(e_bias, 127, vl);
  const vint32m2_t e_sub = __riscv_vsub_vx_i32m2(e, 24, vl);
  e = __riscv_vmerge_vvm_i32m2(e, e_sub, is_sub, vl);
  // m = 尾数|隐式前导 1.0，u = m-1
  const vuint32m2_t mi = __riscv_vor_vx_u32m2(
      __riscv_vand_vx_u32m2(ix, 0x7fffffu, vl), 0x3f800000, vl);
  const vfloat32m2_t m = __riscv_vreinterpret_v_u32m2_f32m2(mi);
  vfloat32m2_t u = __riscv_vfsub_vf_f32m2(m, 1.0f, vl);
  // Horner: log(1+u)
  vfloat32m2_t poly = __riscv_vfmv_v_f_f32m2(legacy[0], vl);
  poly = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(legacy[1], vl), u, poly,
                                 vl);
  poly = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(legacy[2], vl), u, poly,
                                 vl);
  poly = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(legacy[3], vl), u, poly,
                                 vl);
  poly = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(legacy[4], vl), u, poly,
                                 vl);
  poly = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(legacy[5], vl), u, poly,
                                 vl);
  poly = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(legacy[6], vl), u, poly,
                                 vl);
  const vfloat32m2_t log1p = __riscv_vfmacc_vv_f32m2(
      __riscv_vfmv_v_f_f32m2(legacy[7], vl), u, poly, vl);
  vfloat32m2_t fe = __riscv_vfcvt_f_x_v_f32m2(e, vl);
  vfloat32m2_t r = __riscv_vfmv_v_f_f32m2(0.f, vl);
  r = __riscv_vfmacc_vf_f32m2(r, hi, fe, vl);
  r = __riscv_vfmacc_vf_f32m2(r, lo, fe, vl);
  return __riscv_vfadd_vv_f32m2(r, log1p, vl);
}

inline __attribute__((always_inline)) vfloat32m2_t
old_log(const vfloat32m2_t &x, const std::size_t vl) {
  const vfloat32m2_t v_one = __riscv_vfmv_v_f_f32m2(1.0f, vl);
  const vuint32m2_t ixu = __riscv_vreinterpret_v_f32m2_u32m2(x);
  const vbool16_t m_pos = __riscv_vmfgt_vf_f32m2_b16(x, 0.0f, vl);
  const vuint32m2_t absi = __riscv_vand_vx_u32m2(ixu, 0x7fffffffu, vl);
  const vbool16_t m_nzero = __riscv_vmsne_vx_u32m2_b16(absi, 0, vl);
  const vuint32m2_t e8 =
      __riscv_vand_vx_u32m2(__riscv_vsrl_vx_u32m2(ixu, 23, vl), 255, vl);
  const vbool16_t m_finite = __riscv_vmsne_vx_u32m2_b16(e8, 255, vl);
  vbool16_t m_ok = __riscv_vmand_mm_b16(m_pos, m_nzero, vl);
  m_ok = __riscv_vmand_mm_b16(m_ok, m_finite, vl);
  const vfloat32m2_t x_use = __riscv_vmerge_vvm_f32m2(v_one, x, m_ok, vl);
  vfloat32m2_t y = old_core(x_use, vl);
  // log(+0) = -inf
  const vbool16_t m_zero = __riscv_vmseq_vx_u32m2_b16(absi, 0, vl);
  y = __riscv_vmerge_vvm_f32m2(
      y, __riscv_vfmv_v_f_f32m2(-std::numeric_limits<float>::infinity(), vl),
      m_zero, vl);
  // log(负) = qNaN
  vbool16_t m_neg = __riscv_vmflt_vf_f32m2_b16(x, 0.0f, vl);
  y = __riscv_vmerge_vvm_f32m2(y, __riscv_vfmv_v_f_f32m2(std::nanf(""), vl),
                               m_neg, vl);
  // log(+inf) = +inf
  const vfloat32m2_t v_inf =
      __riscv_vfmv_v_f_f32m2(std::numeric_limits<float>::infinity(), vl);
  const vbool16_t m_pinf = __riscv_vmfeq_vv_f32m2_b16(x, v_inf, vl);
  y = __riscv_vmerge_vvm_f32m2(y, v_inf, m_pinf, vl);
  // 保留 NaN
  const vbool16_t m_nan = __riscv_vmfne_vv_f32m2_b16(x, x, vl);
  y = __riscv_vmerge_vvm_f32m2(y, x, m_nan, vl);
  return y;
}

using V = vfloat32m2_t;
template <M method>
inline __attribute__((always_inline)) void batch(const float *x, float *y,
                                                 std::size_t n) {
  while (n) {
    auto l = __riscv_vsetvl_e32m2(n);
    V a = __riscv_vle32_v_f32m2(x, l);
    if constexpr (method == M::legacy) {
      __riscv_vse32_v_f32m2(y, old_log(a, l), l);
    } else {
      auto b = __riscv_vreinterpret_v_f32m2_u32m2(a);
      // 无符号区间一次排除负数、零和非有限项。整批回退仍按同一算法处理合法项。
      constexpr unsigned low = method == M::mask ? 1 : 0x800000;
      auto bad = __riscv_vmsgeu_vx_u32m2_b16(__riscv_vsub_vx_u32m2(b, low, l),
                                             0x7f800000 - low, l);
      if (__riscv_vfirst_m_b16(bad, l) >= 0) {
        for (std::size_t i = 0; i < l; i++)
          y[i] = scalar(method, x[i]);
      } else {
        auto sub = __riscv_vmsltu_vx_u32m2_b16(b, 0x800000, l);
        if constexpr (method == M::mask) {
          a = __riscv_vfmul_vf_f32m2_mu(sub, a, a, 0x1p24f, l);
          b = __riscv_vreinterpret_v_f32m2_u32m2(a);
        }
        // 用最小的 >=2/3 的 float 作指数偏置，余数直接落在一个二倍区间。
        auto d = __riscv_vsub_vx_u32m2(b, 0x3f2aaaab, l);
        auto e =
            __riscv_vsra_vx_i32m2(__riscv_vreinterpret_v_u32m2_i32m2(d), 23, l);
        auto m = __riscv_vadd_vx_u32m2(__riscv_vand_vx_u32m2(d, 0x7fffff, l),
                                       0x3f2aaaab, l);
        if constexpr (method == M::mask)
          e = __riscv_vsub_vx_i32m2_mu(sub, e, e, 24, l);
        V k = __riscv_vfcvt_f_x_v_f32m2(e, l);
        V u =
            __riscv_vfsub_vf_f32m2(__riscv_vreinterpret_v_u32m2_f32m2(m), 1, l);
        V t = __riscv_vfmul_vv_f32m2(u, u, l);
        V p = __riscv_vfmv_v_f_f32m2(center[0], l);
        if constexpr (method == M::split) {
          V q = __riscv_vfmv_v_f_f32m2(center[1], l);
#pragma GCC unroll 4
          for (int i = 2; i <= 8; i += 2)
            p = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(center[i], l), p,
                                        t, l);
#pragma GCC unroll 3
          for (int i = 3; i <= 7; i += 2)
            q = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(center[i], l), q,
                                        t, l);
          p = __riscv_vfmacc_vv_f32m2(p, q, u, l);
        } else {
#pragma GCC unroll 8
          for (int i = 1; i <= 8; i++)
            p = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(center[i], l), p,
                                        u, l);
        }
        V r = __riscv_vfmacc_vv_f32m2(u, p, t, l);
        r = __riscv_vfmacc_vf_f32m2(r, lo, k, l);
        __riscv_vse32_v_f32m2(y, __riscv_vfmacc_vf_f32m2(r, hi, k, l), l);
      }
    }
    x += l;
    y += l;
    n -= l;
  }
}
extern "C" void log_legacy(const float *x, float *y, std::size_t n) {
  batch<M::legacy>(x, y, n);
}
extern "C" void log_mask(const float *x, float *y, std::size_t n) {
  batch<M::mask>(x, y, n);
}
extern "C" void log_horner(const float *x, float *y, std::size_t n) {
  batch<M::horner>(x, y, n);
}
extern "C" void log_split(const float *x, float *y, std::size_t n) {
  batch<M::split>(x, y, n);
}
#endif
Operation operation(M m) {
  if (m == M::compiler_auto_vec)
    return log_auto;
#ifdef __RVV10__
  if (m == M::legacy)
    return log_legacy;
  if (m == M::mask)
    return log_mask;
  if (m == M::horner)
    return log_horner;
  if (m == M::split)
    return log_split;
#endif
  throw std::invalid_argument("method unavailable");
}
} // namespace logarithm
// 文件说明见 doc/mirror/topic/common/rvv-math/log/experiment/log.cpp.md。
