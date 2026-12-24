// make verify，混合有效项、次正规和特殊项，哨兵检查空调用和尾写。
#include "log.hpp"
#include <cmath>
#include <gtest/gtest.h>
#include <vector>
using namespace logarithm;
TEST(Logarithm, MixedTail) {
  auto l = vector_lanes();
  for (auto n : {std::size_t(0), l - 1, l, l + 1, 2 * l + 3}) {
    std::vector<float> x(n, 2.f);
    float cases[] = {1.f,
                     value(1),
                     value(0x7fffff),
                     value(0x7f7fffff),
                     -0.f,
                     0.f,
                     -1.f,
                     INFINITY,
                     -INFINITY,
                     NAN,
                     value(0x7f800001),
                     value(0x3f7fffff)};
    for (std::size_t i = 0; i < n; i++)
      x[i] = cases[i % 12];
    for (auto a : approximations) {
#ifndef __RVV10__
      if (a.method != Method::compiler_auto_vec)
        continue;
#endif
      std::vector<float> y(n + 2, 73.f);
      operation(a.method)(x.data(), y.data() + 1, n);
      EXPECT_EQ(y.front(), 73);
      EXPECT_EQ(y.back(), 73);
      for (std::size_t i = 0; i < n; i++) {
        float z = scalar(a.method, x[i]);
        if (std::isnan(z))
          EXPECT_TRUE(std::isnan(y[i + 1]));
        else
          EXPECT_EQ(bits(z), bits(y[i + 1]));
      }
    }
  }
}
// 文件说明见 doc/mirror/topic/common/rvv-math/log/test/src/case/test_tail.cpp.md。
