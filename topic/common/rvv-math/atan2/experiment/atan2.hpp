// 两列连续 float 输入和独立的输出列，长度以元素计。供 verify 与 perf-check
// 使用。 文件说明见
// doc/mirror/topic/common/rvv-math/atan2/experiment/atan2.hpp.md。
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <string_view>
namespace direction {
enum class Method { compiler_auto_vec, clamp, safe, horner, split };
struct Approximation {
  Method method;
  std::string_view name;
  double limit;
};
inline constexpr std::array<Approximation, 5> approximations{
    {{Method::compiler_auto_vec, "compiler-auto-vec", 5e-7},
     {Method::clamp, "rvv-clamp", 2.1e-6},
     {Method::safe, "rvv-safe", 2.1e-6},
     {Method::horner, "rvv-horner", 5e-7},
     {Method::split, "rvv-split", 5e-7}}};
struct Input {
  const float *y, *x;
};
using Operation = void (*)(Input, float *, std::size_t);
Operation operation(Method);
float scalar(Method, float y, float x);
std::size_t vector_lanes();
inline std::uint32_t bits(float x) {
  std::uint32_t u;
  std::memcpy(&u, &x, 4);
  return u;
}
} // namespace direction
