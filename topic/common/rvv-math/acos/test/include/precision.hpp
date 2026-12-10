// 共用输入夹具和精度统计。由 make verify TOPIC=common/rvv-math/acos 运行具名用例。
#pragma once

#include <acos.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <vector>

namespace workbench::rvv_math {

using Vec3 = std::array<float, 3>;
struct Pair { Vec3 a, b; };

struct Pairs {
  std::array<std::vector<float>, 6> columns;

  explicit Pairs(const std::vector<Pair>& pairs)
  {
    for (auto& column : columns)
      column.reserve(pairs.size());
    for (const auto& pair : pairs)
      for (std::size_t i = 0; i < 3; ++i) {
        columns[i].push_back(pair.a[i]);
        columns[i + 3].push_back(pair.b[i]);
      }
  }

  Input view() const
  {
    return {{columns[0].data(), columns[1].data(), columns[2].data(),
             columns[3].data(), columns[4].data(), columns[5].data()}};
  }
};

inline float dot(const Pair& p)
{
  return clamped_dot(p.a[0], p.a[1], p.a[2], p.b[0], p.b[1], p.b[2]);
}

inline long double geometric_angle(const Pair& p)
{
  const long double x = p.a[0], y = p.a[1], z = p.a[2];
  const long double a = p.b[0], b = p.b[1], c = p.b[2];
  const long double cx = y * c - z * b, cy = z * a - x * c, cz = x * b - y * a;
  return std::atan2(std::sqrt(cx * cx + cy * cy + cz * cz), std::abs(x * a + y * b + z * c));
}

inline Operation checked_operation(Method method, bool acute)
{
  const auto run = operation(method, acute);
#if defined(__RVV10__)
  EXPECT_NE(run, nullptr) << "missing RVV or baseline array operation";
#else
  EXPECT_EQ(run != nullptr, method == Method::compiler_auto_vec) << "unexpected gate-off operation";
#endif
  return run;
}

struct Error {
  long double maximum = -1;
  long double reference = 0;
  float actual = 0;
  float x = 0;
  std::size_t worst = 0;
  std::uint32_t ulp = 0;
  float ulp_x = 0;
  std::size_t ulp_worst = 0;

  void add(std::size_t i, float input, float observed, long double expected)
  {
    const long double error = std::abs(observed - expected);
    if (error > maximum) {
      maximum = error;
      reference = expected;
      actual = observed;
      x = input;
      worst = i;
    }
    // 两条路径在合同内均输出非负角度。正数位型按数值单调。
    const auto a = bits(observed), b = bits(static_cast<float>(expected));
    const auto distance = a > b ? a - b : b - a;
    if (distance > ulp) {
      ulp = distance;
      ulp_x = input;
      ulp_worst = i;
    }
  }

  void print(const char* group, std::string_view method, std::size_t n) const
  {
    std::printf("error group=%s method=%.*s count=%zu max_rad=%.21Lg index=%zu "
                "x=%.9g x_bits=%08x actual=%.9g actual_bits=%08x ref=%.21Lg "
                "max_ulp=%u ulp_index=%zu ulp_x_bits=%08x\n",
                group, static_cast<int>(method.size()), method.data(), n, maximum, worst,
                x, bits(x), actual, bits(actual), reference, ulp, ulp_worst, bits(ulp_x));
  }
};

} // namespace workbench::rvv_math
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/test/include/precision.hpp.md。
