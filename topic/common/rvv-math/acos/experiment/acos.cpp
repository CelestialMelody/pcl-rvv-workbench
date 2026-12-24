// 加载输入列、计算角度并写回。由测试、QEMU 性能检查和实板测量共同调用。
// 从根运行 make perf-asm TOPIC=common/rvv-math/acos 查最终内核。
#include <acos.hpp>
#include <acos_coefficients.hpp>

#include <cmath>
#include <cstring>
#include <stdexcept>

#if defined(__RVV10__)
#include <riscv_vector.h>
#endif

namespace workbench::rvv_math {
namespace {

float standard_acos(float x)
{
  return static_cast<float>(std::acos(static_cast<double>(x)));
}

template <Method method>
constexpr const auto& reduced_coefficients()
{
  if constexpr (method == Method::powell_5)
    return coefficients::powell_5;
  else if constexpr (method == Method::powell_6)
    return coefficients::powell_6;
  else if constexpr (method == Method::powell_8)
    return coefficients::powell_8;
  else {
    static_assert(method == Method::angle_lp_6);
    return coefficients::angle_lp_6;
  }
}

template <Method method>
float reduced_scalar(float x)
{
  constexpr auto& c = reduced_coefficients<method>();
  const float u = std::fmax(1.0f - x, 0.0f);
  float q = c.back();
  for (std::size_t i = c.size() - 1; i != 0; --i)
    q = std::fma(u, q, c[i-1]);
  return std::sqrt(u) * q;
}

float legacy_scalar(float x)
{
  const auto [a0, a1, a2, b0, b1, c0, c1, c2] = coefficients::nelder_mead_8;
  const float scale = std::fma(x, std::fma(x, a2, a1), a0);
  const float shift = std::fma(x, std::fma(x, c2, c1), c0);
  return std::fma(scale, std::sqrt(std::fma(x, b1, b0)), shift);
}

#if defined(__RVV10__)
vfloat32m2_t legacy_rvv(vfloat32m2_t x, std::size_t vl)
{
  // 用显式 FMA 求 PCL SIMD 的八常数结构。
  const auto [a0, a1, a2, b0, b1, c0, c1, c2] = coefficients::nelder_mead_8;
  const auto splat = [vl](float v) { return __riscv_vfmv_v_f_f32m2(v, vl); };
  const auto scale = __riscv_vfmacc_vv_f32m2(splat(a0), x,
                     __riscv_vfmacc_vv_f32m2(splat(a1), x, splat(a2), vl), vl);
  const auto shift = __riscv_vfmacc_vv_f32m2(splat(c0), x,
                     __riscv_vfmacc_vv_f32m2(splat(c1), x, splat(c2), vl), vl);
  const auto root = __riscv_vfsqrt_v_f32m2(__riscv_vfmacc_vv_f32m2(splat(b0), x, splat(b1), vl), vl);
  return __riscv_vfmacc_vv_f32m2(shift, scale, root, vl);
}

template <std::size_t i, std::size_t count>
vfloat32m2_t horner(const std::array<float, count>& c, vfloat32m2_t u, vfloat32m2_t q, std::size_t vl)
{
  q = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(c[i], vl), u, q, vl);
  if constexpr (i == 0)
    return q;
  else
    return horner<i-1>(c, u, q, vl);
}

template <Method method>
vfloat32m2_t acos_rvv(vfloat32m2_t x, std::size_t vl)
{
  if constexpr (method == Method::nelder_mead_8)
    return legacy_rvv(x, vl);
  else {
    constexpr auto& c = reduced_coefficients<method>();
    const auto one = __riscv_vfmv_v_f_f32m2(1.0f, vl);
    const auto u = __riscv_vfmax_vf_f32m2(__riscv_vfsub_vv_f32m2(one, x, vl), 0.0f, vl);
    const auto q = horner<c.size()-2>(c, u, __riscv_vfmv_v_f_f32m2(c.back(), vl), vl);
    return __riscv_vfmul_vv_f32m2(__riscv_vfsqrt_v_f32m2(u, vl), q, vl);
  }
}

template <Method method, bool acute>
__attribute__((always_inline)) inline void run_rvv(const Input& in, float* out, std::size_t count)
{
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    const auto load = [&](std::size_t column) {
      return __riscv_vle32_v_f32m2(in.column[column] + i, vl);
    };
    const auto ax = load(0);
    vfloat32m2_t angle;
    if constexpr (!acute) {
      angle = acos_rvv<method>(ax, vl);
    } else {
      const auto ay = load(1), az = load(2), bx = load(3), by = load(4), bz = load(5);
      const auto dot = __riscv_vfmacc_vv_f32m2(
          __riscv_vfmacc_vv_f32m2(__riscv_vfmul_vv_f32m2(ax, bx, vl), ay, by, vl), az, bz, vl);
      const auto x = __riscv_vfmin_vf_f32m2(__riscv_vfsgnjx_vv_f32m2(dot, dot, vl), 1.0f, vl);
      angle = acos_rvv<method>(x, vl);
    }
    __riscv_vse32_v_f32m2(out + i, angle, vl);
    i += vl;
  }
}
#endif

} // namespace

std::size_t vector_lanes()
{
  std::size_t bytes;
  asm volatile("csrr %0, vlenb" : "=r"(bytes));
  const std::size_t vlen = bytes * 8;
  if (vlen < __riscv_v_min_vlen)
    throw std::runtime_error("hardware VLEN is below the compiled minimum");
#if defined(__riscv_v_fixed_vlen)
  if (vlen != __riscv_v_fixed_vlen)
    throw std::runtime_error("hardware VLEN differs from the compiled fixed VLEN");
#endif
  return bytes / sizeof(float) * 2;
}

std::uint32_t bits(float x)
{
  std::uint32_t repr;
  static_assert(sizeof(repr) == sizeof(x));
  std::memcpy(&repr, &x, sizeof(x));
  return repr;
}

float scalar_acos(Method method, float x)
{
  switch (method) {
  case Method::compiler_auto_vec: return standard_acos(x);
  case Method::powell_5: return reduced_scalar<Method::powell_5>(x);
  case Method::powell_6: return reduced_scalar<Method::powell_6>(x);
  case Method::powell_8: return reduced_scalar<Method::powell_8>(x);
  case Method::angle_lp_6: return reduced_scalar<Method::angle_lp_6>(x);
  case Method::nelder_mead_8: return legacy_scalar(x);
  }
  throw std::invalid_argument("unknown acos method");
}

// 保留独立热函数的可检查边界，跨遍调用可由计时器观察。
extern "C" __attribute__((noipa))
void acos_auto(const Input& in, float* out, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
    out[i] = standard_acos(in.column[0][i]);
}

extern "C" __attribute__((noipa))
void acute_auto(const Input& in, float* out, std::size_t count)
{
  const auto& c = in.column;
  for (std::size_t i = 0; i < count; ++i)
    out[i] = standard_acos(clamped_dot(c[0][i], c[1][i], c[2][i], c[3][i], c[4][i], c[5][i]));
}

#if defined(__RVV10__)
#define RVV_KERNELS(name, method)                                                      \
  extern "C" __attribute__((noipa))                                                   \
  void acos_##name(const Input& in, float* out, std::size_t count)                      \
  { run_rvv<Method::method, false>(in, out, count); }                                   \
  extern "C" __attribute__((noipa))                                                   \
  void acute_##name(const Input& in, float* out, std::size_t count)                     \
  { run_rvv<Method::method, true>(in, out, count); }

RVV_KERNELS(powell_5, powell_5)
RVV_KERNELS(powell_6, powell_6)
RVV_KERNELS(powell_8, powell_8)
RVV_KERNELS(angle_lp_6, angle_lp_6)
RVV_KERNELS(nelder_mead_8, nelder_mead_8)
#undef RVV_KERNELS
#endif

Operation operation(Method method, bool acute)
{
  if (method == Method::compiler_auto_vec)
    return acute ? acute_auto : acos_auto;
#if defined(__RVV10__)
  switch (method) {
  case Method::powell_5: return acute ? acute_powell_5 : acos_powell_5;
  case Method::powell_6: return acute ? acute_powell_6 : acos_powell_6;
  case Method::powell_8: return acute ? acute_powell_8 : acos_powell_8;
  case Method::angle_lp_6: return acute ? acute_angle_lp_6 : acos_angle_lp_6;
  case Method::nelder_mead_8: return acute ? acute_nelder_mead_8 : acos_nelder_mead_8;
  case Method::compiler_auto_vec: break;
  }
#endif
  return nullptr;
}

} // namespace workbench::rvv_math
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/experiment/acos.cpp.md。
