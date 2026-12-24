// verify 和 perf-check 共用。RNE，输入输出为不重叠的连续 float 数组。
// 文件说明见 doc/mirror/topic/common/rvv-math/exp/experiment/exp.hpp.md。
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <string_view>
namespace exponential {
enum class Method { compiler_auto_vec, clamp, guarded, horner, split, tail };
struct Approximation {
  Method method;
  std::string_view name;
};
inline constexpr std::array<Approximation, 6> approximations{
    {{Method::compiler_auto_vec, "compiler-auto-vec"},
     {Method::clamp, "rvv-clamp"},
     {Method::guarded, "rvv-guarded"},
     {Method::horner, "rvv-horner"},
     {Method::split, "rvv-split"},
     {Method::tail, "rvv-tail"}}};
using Operation = void (*)(const float *, float *, std::size_t);
Operation operation(Method);
float scalar(Method, float);
std::size_t vector_lanes();
inline std::uint32_t bits(float x) {
  std::uint32_t u;
  std::memcpy(&u, &x, 4);
  return u;
}
} // namespace exponential
