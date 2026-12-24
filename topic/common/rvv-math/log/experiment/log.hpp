// 独立数组接口。输入、输出是互不重叠的 n 项连续列，舍入到最近偶数。
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
namespace logarithm {
inline unsigned bits(float x) {
  unsigned b;
  std::memcpy(&b, &x, 4);
  return b;
}
inline float value(unsigned b) {
  float x;
  std::memcpy(&x, &b, 4);
  return x;
}
enum class Method { compiler_auto_vec, legacy, mask, horner, split };
struct Approximation {
  Method method;
  std::string_view name;
  double limit;
};
inline constexpr Approximation approximations[] = {
    {Method::compiler_auto_vec, "compiler-auto-vec", 8e-6},
    {Method::legacy, "rvv-legacy", 1.6e-5},
    {Method::mask, "rvv-mask", 8e-6},
    {Method::horner, "rvv-horner", 8e-6},
    {Method::split, "rvv-split", 8e-6}};
using Operation = void (*)(const float *, float *, std::size_t);
Operation operation(Method);
float scalar(Method, float);
std::size_t vector_lanes();
} // namespace logarithm
// 文件说明见 doc/mirror/topic/common/rvv-math/log/experiment/log.hpp.md。
