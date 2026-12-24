// make verify，按位生成 1 附近的相邻序列、幂次和换段点两侧。
#include "log.hpp"
#include <algorithm>
#include <cmath>
#include <gtest/gtest.h>
#include <vector>
using namespace logarithm;
TEST(Logarithm, Order) {
  std::vector<float> x;
  for (unsigned b = 0x3f7f0000; b <= 0x3f810000; b++)
    x.push_back(value(b));
  for (int e = -149; e <= 127; e++) {
    for (float t : {std::ldexp(1.f, e), std::ldexp(value(0x3f2aaaab), e)}) {
      for (int i = -3; i <= 3; i++) {
        unsigned b = bits(t) + i;
        if (b && b < 0x7f800000)
          x.push_back(value(b));
      }
    }
  }
  unsigned r = 0x72f5d631;
  for (int i = 0; i < 32768; i++) {
    r = r * 1664525 + 1013904223;
    x.push_back(value(1 + r % 0x7f7fffff));
  }
  x.push_back(value(0x7f7fffff));
  std::sort(x.begin(), x.end());
  for (auto a : approximations) {
#ifndef __RVV10__
    if (a.method != Method::compiler_auto_vec)
      continue;
#endif
    auto y = x;
    operation(a.method)(x.data(), y.data(), y.size());
    unsigned drops = 0;
    for (std::size_t i = 0; i < x.size(); i++) {
      float ref = float(std::log(double(x[i])));
      ASSERT_EQ(bits(y[i]), bits(scalar(a.method, x[i]))) << a.name << i;
      if (i && y[i] < y[i - 1])
        drops++;
      if (a.method == Method::legacy)
        continue;
      ASSERT_LE(std::abs(long(bits(ref)) - long(bits(y[i]))), 2) << bits(x[i]);
      if (x[i] == 1)
        ASSERT_EQ(bits(y[i]), 0u);
    }
    if (a.method == Method::legacy)
      EXPECT_GT(drops, 0u);
    else
      EXPECT_EQ(drops, 0u);
  }
}
// 文件说明见 doc/mirror/topic/common/rvv-math/log/test/src/case/test_order.cpp.md。
