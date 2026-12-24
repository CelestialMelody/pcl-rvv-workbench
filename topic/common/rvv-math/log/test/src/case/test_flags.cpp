// make verify，隔离检查大值、零和无效项的硬件标志，避免同批异常互相遮盖。
#include "log.hpp"
#include <cfenv>
#include <cmath>
#include <gtest/gtest.h>
#include <vector>
using namespace logarithm;
TEST(Logarithm, Flags) {
  for (auto a : approximations) {
#ifndef __RVV10__
    if (a.method != Method::compiler_auto_vec)
      continue;
#endif
    auto run = operation(a.method);
    for (unsigned b :
         {0u, 0x80000000u, 0xbf800000u, 0xff800000u, 0x7f800000u, 0x7fc00001u,
          0x7f800001u, 0x7f7fffffu, 1u, 0x3f800000u}) {
      float x = value(b), y;
      std::feclearexcept(FE_ALL_EXCEPT);
      run(&x, &y, 1);
      int flags = std::fetestexcept(FE_ALL_EXCEPT);
      if (a.method == Method::legacy) {
        if (b == 0x7f7fffffu)
          EXPECT_TRUE(flags & FE_OVERFLOW);
        continue;
      }
      if ((b & 0x7fffffff) == 0)
        EXPECT_EQ(bits(y), 0xff800000u);
      else if (b == 0x7f800000u)
        EXPECT_EQ(bits(y), b);
      else if (b == 0xbf800000u || b == 0xff800000u || b > 0x7f800000u)
        EXPECT_EQ(bits(y) & 0x7fc00000u, 0x7fc00000u);
      int expect = (b & 0x7fffffff) == 0 ? FE_DIVBYZERO
                   : (b == 0xbf800000u || b == 0xff800000u || b == 0x7f800001u)
                       ? FE_INVALID
                       : 0;
      EXPECT_EQ(flags & ~FE_INEXACT, expect) << a.name << b;
      if (b == 0x3f800000u)
        EXPECT_EQ(flags, 0);
    }
    // 一个通道需要放大，另一个通道做相同乘法就会溢出。
    if (a.method != Method::legacy) {
      float x[] = {value(1), value(0x7f7fffff), value(0x3f7fffff), 1.f};
      float y[4];
      std::feclearexcept(FE_ALL_EXCEPT);
      run(x, y, 4);
      EXPECT_EQ(std::fetestexcept(FE_ALL_EXCEPT) & ~FE_INEXACT, 0);
      EXPECT_EQ(bits(y[0]), 0xc2ce8ed0u);
      EXPECT_EQ(bits(y[1]), 0x42b17218u);
      EXPECT_EQ(bits(y[2]), 0xb3800000u);
      EXPECT_EQ(bits(y[3]), 0u);
    }
  }
  std::feclearexcept(FE_ALL_EXCEPT);
}
// 文件说明见 doc/mirror/topic/common/rvv-math/log/test/src/case/test_flags.cpp.md。
