// 工作台 acos 和三维锐角的数组调用入口。用 make verify 或 make perf-check TOPIC=common/rvv-math/acos 检查。
#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace workbench::rvv_math {

enum class Method { compiler_auto_vec, powell_5, powell_6, powell_8, angle_lp_6, nelder_mead_8 };

struct Approximation {
  Method method;
  std::string_view name;
  double limit;
};

// 后缀计数包含 q0。约化模型的次数比系数个数少 1。
inline constexpr std::array approximations{
    Approximation{Method::compiler_auto_vec, "compiler-auto-vec", 1.3e-7},
    Approximation{Method::powell_5, "rvv-powell-5", 3e-5},
    Approximation{Method::powell_6, "rvv-powell-6", 2e-6},
    Approximation{Method::powell_8, "rvv-powell-8", 6e-7},
    Approximation{Method::angle_lp_6, "rvv-angle-lp-6", 1.3e-6},
    Approximation{Method::nelder_mead_8, "rvv-nelder-mead-8", 1.1e-2},
};

struct Input {
  // acos 使用第一列。acute 使用 ax、ay、az、bx、by、bz 六列。
  std::array<const float*, 6> column{};
};

using Operation = void (*)(const Input&, float*, std::size_t);

Operation operation(Method method, bool acute);
float scalar_acos(Method method, float x);
inline float clamped_dot(float ax, float ay, float az, float bx, float by, float bz)
{
  return std::fmin(1.0f, std::abs(std::fma(az, bz, std::fma(ay, by, ax * bx))));
}
std::size_t vector_lanes();
std::uint32_t bits(float x);

} // namespace workbench::rvv_math
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/experiment/acos.hpp.md。
