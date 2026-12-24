// make verify 与 perf-build 对同一份二维方向实现分别编译。
// 文件说明见 doc/mirror/topic/common/rvv-math/atan2/experiment/atan2.cpp.md。
#include "atan2.hpp"
#include "atan2_coefficients.hpp"
#include <algorithm>
#include <cmath>
#include <riscv_vector.h>
#include <stdexcept>
namespace direction {
constexpr float pi = 3.14159265358979323846f, half = pi / 2;
std::size_t vector_lanes() { return __riscv_vsetvlmax_e32m2(); }
float scalar(Method m, float y, float x) {
  if (m == Method::compiler_auto_vec ||
      (m != Method::clamp && (!std::isfinite(y) || !std::isfinite(x))))
    return std::atan2(y, x);
  float a = std::abs(y), b = std::abs(x);
  bool swap = a > b;
  float t;
  if (m == Method::clamp) {
    float d = swap ? y : x;
    t = std::fmin(
        1.f,
        std::fmax(-1.f, (swap ? x : y) /
                            std::copysign(std::fmax(std::abs(d), 1e-20f), d)));
  } else
    t = std::max(a, b) == 0 ? 0 : std::min(a, b) / std::max(a, b);
  float z = t * t, p;
  if (m == Method::split) {
    float even = interpolated[8], odd = interpolated[7];
    for (int i = 6; i >= 0; i -= 2)
      even = std::fma(even, z * z, interpolated[i]);
    for (int i = 5; i >= 1; i -= 2)
      odd = std::fma(odd, z * z, interpolated[i]);
    p = std::fma(odd, z, even);
  } else {
    auto c = m == Method::horner ? interpolated : hastings;
    int i = m == Method::horner ? 8 : 5;
    p = c[i];
    while (i)
      p = std::fma(p, z, c[--i]);
  }
  float r = t * p;
  if (m == Method::clamp) {
    if (swap)
      r = (t >= 0 ? half : -half) - r;
    return x < 0 ? r + (y >= 0 ? pi : -pi) : r;
  }
  if (swap)
    r = half - r;
  return std::copysign(std::signbit(x) ? pi - r : r, y);
}
extern "C" void atan2_auto(Input in, float *out, size_t n) {
  for (size_t i = 0; i < n; i++)
    out[i] = std::atan2(in.y[i], in.x[i]);
}
#ifdef __RVV10__
using V = vfloat32m2_t;
inline V fill(float x, size_t l) { return __riscv_vfmv_v_f_f32m2(x, l); }
inline V step(V p, V z, float c, size_t l) {
  return __riscv_vfmacc_vv_f32m2(fill(c, l), z, p, l);
}
template <Method M>
__attribute__((always_inline)) inline void batch(Input in, float *out,
                                                 size_t n) {
  for (size_t i = 0, l; i < n; i += l) {
    l = __riscv_vsetvl_e32m2(n - i);
    V y = __riscv_vle32_v_f32m2(in.y + i, l),
      x = __riscv_vle32_v_f32m2(in.x + i, l);
    V a = __riscv_vfabs(y, l), b = __riscv_vfabs(x, l);
    auto swap = __riscv_vmfgt(a, b, l);
    V t;
    if constexpr (M == Method::clamp) {
      // 保留历史比值和比较，专用于反例与成本诊断。
      V d = __riscv_vmerge(x, y, swap, l);
      V safe =
          __riscv_vfsgnj(__riscv_vfmax(__riscv_vfabs(d, l), 1e-20f, l), d, l);
      t = __riscv_vfdiv(__riscv_vmerge(y, x, swap, l), safe, l);
      t = __riscv_vfmin(__riscv_vfmax(t, -1.f, l), 1.f, l);
    } else {
      // 绝对值的 vfclass 位 7..9 对应 +Inf 与两类
      // NaN。混合批逐项处理，有限邻项保持相同求值顺序。
      auto classes =
          __riscv_vor(__riscv_vfclass(a, l), __riscv_vfclass(b, l), l);
      if (__riscv_vfirst(__riscv_vmsgtu(classes, 127u, l), l) >= 0) {
        for (size_t j = i; j < i + l; ++j)
          out[j] = scalar(M, in.y[j], in.x[j]);
        continue;
      }
      V d = __riscv_vfmax(a, b, l);
      d = __riscv_vfmerge(d, 1.f, __riscv_vmfeq(d, 0.f, l), l);
      t = __riscv_vfdiv(__riscv_vfmin(a, b, l), d, l);
    }
    V z = __riscv_vfmul(t, t, l), p;
    if constexpr (M == Method::split) {
      // 按 z 的奇偶幂分成两条独立依赖链。
      V w = __riscv_vfmul(z, z, l);
      V even = fill(interpolated[8], l), odd = fill(interpolated[7], l);
#pragma GCC unroll 4
      for (int j = 6; j >= 0; j -= 2)
        even = step(even, w, interpolated[j], l);
#pragma GCC unroll 3
      for (int j = 5; j >= 1; j -= 2)
        odd = step(odd, w, interpolated[j], l);
      p = __riscv_vfmacc(even, z, odd, l);
    } else {
      constexpr bool high = M == Method::horner;
      constexpr int last = high ? 8 : 5;
      auto c = high ? interpolated : hastings;
      p = fill(c[last], l);
#pragma GCC unroll 8
      for (int j = last - 1; j >= 0; --j)
        p = step(p, z, c[j], l);
    }
    V r = __riscv_vfmul(t, p, l);
    if constexpr (M == Method::clamp) {
      V adj =
          __riscv_vfmerge(fill(-half, l), half, __riscv_vmfge(t, 0.f, l), l);
      r = __riscv_vmerge(r, __riscv_vfsub(adj, r, l), swap, l);
      V add = __riscv_vfmerge(fill(-pi, l), pi, __riscv_vmfge(y, 0.f, l), l);
      r = __riscv_vmerge(r, __riscv_vfadd(r, add, l), __riscv_vmflt(x, 0.f, l),
                         l);
    } else {
      r = __riscv_vmerge(r, __riscv_vfrsub(r, half, l), swap, l);
      auto neg = __riscv_vmslt(__riscv_vreinterpret_v_f32m2_i32m2(x), 0, l);
      r = __riscv_vmerge(r, __riscv_vfrsub(r, pi, l), neg, l);
      r = __riscv_vfsgnj(r, y, l);
    }
    __riscv_vse32_v_f32m2(out + i, r, l);
  }
}
extern "C" void atan2_clamp(Input in, float *out, size_t n) {
  batch<Method::clamp>(in, out, n);
}
extern "C" void atan2_safe(Input in, float *out, size_t n) {
  batch<Method::safe>(in, out, n);
}
extern "C" void atan2_horner(Input in, float *out, size_t n) {
  batch<Method::horner>(in, out, n);
}
extern "C" void atan2_split(Input in, float *out, size_t n) {
  batch<Method::split>(in, out, n);
}
#endif
Operation operation(Method m) {
  if (m == Method::compiler_auto_vec)
    return atan2_auto;
#ifdef __RVV10__
  if (m == Method::clamp)
    return atan2_clamp;
  if (m == Method::safe)
    return atan2_safe;
  if (m == Method::horner)
    return atan2_horner;
  if (m == Method::split)
    return atan2_split;
#endif
  throw std::invalid_argument("unavailable method");
}
} // namespace direction
