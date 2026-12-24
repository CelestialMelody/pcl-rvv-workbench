// make verify 与 perf-build 编译数组入口和同序标量。旧算法许可见系数头。
// 文件说明见 doc/mirror/topic/common/rvv-math/exp/experiment/exp.cpp.md。
#include <cmath>
#include <exp.hpp>
#include <exp_coefficients.hpp>
#include <riscv_vector.h>
#include <stdexcept>

namespace exponential {
std::size_t vector_lanes() { return __riscv_vsetvlmax_e32m2(); }

float scalar(Method m, float x) {
  if (m == Method::compiler_auto_vec)
    return std::exp(x);
  if (m == Method::clamp)
    x = std::fmin(88.f, std::fmax(-88.f, x));
  else if (!(std::abs(x) <= 88.f))
    return std::exp(x);
  const float n = std::nearbyint(x * inverse);
  const float r = std::fma(-n, low, std::fma(-n, high, x));
  float p;
  if (m == Method::tail) {
    p = six[6];
    for (int j = 5; j >= 2; --j)
      p = std::fma(p, r, six[j]);
    p = std::fma(r * r, p, r) + 1.f;
  } else if (m == Method::split) {
    const float a = std::fma(six[3], r, six[2]);
    const float b = std::fma(std::fma(six[6], r, six[5]), r, six[4]);
    p = std::fma(std::fma(std::fma(r * r, b, a), r, six[1]), r, six[0]);
  } else {
    const bool reduced = m == Method::horner;
    const auto *c = reduced ? six : seven;
    int i = reduced ? 6 : 7;
    p = c[i];
    while (i > 0)
      p = std::fma(p, r, c[--i]);
  }
  return p * std::ldexp(1.f, int(n));
}

#ifndef __RVV10__
extern "C" void exp_auto(const float *in, float *out, std::size_t count) {
  for (std::size_t i = 0; i < count; ++i)
    out[i] = std::exp(in[i]);
}
#else
// 少数越界项单独覆盖。先把它们替换成零，避免无穷或 NaN 进入转整数指令。
static __attribute__((noinline)) void repair(const float *in, float *out,
                                             std::size_t vl) {
  for (std::size_t i = 0; i < vl; ++i)
    if (!(std::abs(in[i]) <= 88.f))
      out[i] = std::exp(in[i]);
}
template <Method M>
static inline __attribute__((always_inline)) void
evaluate(const float *in, float *out, std::size_t count) {
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    auto x = __riscv_vle32_v_f32m2(in + i, vl);
    bool exceptional = false;
    if constexpr (M == Method::clamp) {
      x = __riscv_vfmin(__riscv_vfmax(x, -88.f, vl), 88.f, vl);
    } else {
      const auto good = __riscv_vmfle(__riscv_vfabs(x, vl), 88.f, vl);
      exceptional = __riscv_vcpop(good, vl) != vl;
      x = __riscv_vfmerge(x, 0.f, __riscv_vmnot(good, vl), vl);
    }
    auto n = __riscv_vfcvt_x_f_v_i32m2(__riscv_vfmul(x, inverse, vl), vl);
    auto nf = __riscv_vfcvt_f_x_v_f32m2(n, vl);
    auto r = __riscv_vfnmsub(nf, high, x, vl);
    r = __riscv_vfnmsub(nf, low, r, vl);
    auto p = r;
    if constexpr (M == Method::tail) {
      // 先合并 r²Q 与 r，避免最后一步用负 r 乘舍入后的 1+rQ。
      p = __riscv_vfmv_v_f_f32m2(six[6], vl);
#pragma GCC unroll 4
      for (int j = 5; j >= 2; --j)
        p = __riscv_vfmadd(p, r, __riscv_vfmv_v_f_f32m2(six[j], vl), vl);
      p = __riscv_vfmacc(r, __riscv_vfmul(r, r, vl), p, vl);
      p = __riscv_vfadd(p, 1.f, vl);
    } else if constexpr (M == Method::split) {
      auto a =
          __riscv_vfmacc(__riscv_vfmv_v_f_f32m2(six[2], vl), six[3], r, vl);
      auto b =
          __riscv_vfmacc(__riscv_vfmv_v_f_f32m2(six[5], vl), six[6], r, vl);
      b = __riscv_vfmadd(b, r, __riscv_vfmv_v_f_f32m2(six[4], vl), vl);
      p = __riscv_vfmacc(a, __riscv_vfmul(r, r, vl), b, vl);
      p = __riscv_vfmadd(p, r, __riscv_vfmv_v_f_f32m2(six[1], vl), vl);
      p = __riscv_vfmadd(p, r, __riscv_vfmv_v_f_f32m2(six[0], vl), vl);
    } else {
      constexpr auto c = M == Method::horner ? six : seven;
      constexpr int degree = M == Method::horner ? 6 : 7;
      p = __riscv_vfmv_v_f_f32m2(c[degree], vl);
#pragma GCC unroll 7
      for (int j = degree - 1; j >= 0; --j)
        p = __riscv_vfmadd(p, r, __riscv_vfmv_v_f_f32m2(c[j], vl), vl);
    }
    auto biased = __riscv_vadd(n, 127, vl);
    if constexpr (M == Method::clamp)
      biased = __riscv_vmin(__riscv_vmax(biased, 0, vl), 255, vl);
    // n=-127 时指数域为零，必须在尾数中设置第 22 位。
    auto scale =
        __riscv_vreinterpret_v_i32m2_f32m2(__riscv_vsll(biased, 23, vl));
    scale = __riscv_vfmerge(scale, 0x1p-127f, __riscv_vmseq(n, -127, vl), vl);
    __riscv_vse32(out + i, __riscv_vfmul(p, scale, vl), vl);
    if (exceptional)
      repair(in + i, out + i, vl);
    i += vl;
  }
}
extern "C" void exp_clamp(const float *in, float *out, std::size_t n) {
  evaluate<Method::clamp>(in, out, n);
}
extern "C" void exp_guarded(const float *in, float *out, std::size_t n) {
  evaluate<Method::guarded>(in, out, n);
}
extern "C" void exp_horner(const float *in, float *out, std::size_t n) {
  evaluate<Method::horner>(in, out, n);
}
extern "C" void exp_split(const float *in, float *out, std::size_t n) {
  evaluate<Method::split>(in, out, n);
}
extern "C" void exp_tail(const float *in, float *out, std::size_t n) {
  evaluate<Method::tail>(in, out, n);
}
#endif
Operation operation(Method m) {
#ifndef __RVV10__
  if (m == Method::compiler_auto_vec)
    return exp_auto;
#else
  switch (m) {
  case Method::clamp:
    return exp_clamp;
  case Method::guarded:
    return exp_guarded;
  case Method::horner:
    return exp_horner;
  case Method::tail:
    return exp_tail;
  case Method::split:
    return exp_split;
  default:
    break;
  }
#endif
  throw std::invalid_argument("method unavailable in this build");
}
} // namespace exponential
