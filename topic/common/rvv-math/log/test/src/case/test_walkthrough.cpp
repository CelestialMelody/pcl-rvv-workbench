// make verify TEST_FILTER=Logarithm.Walkthrough。用教程的 17 项追踪同一输入列。
// 文件说明见 doc/mirror/topic/common/rvv-math/log/test/src/case/test_walkthrough.cpp.md。
#include "log.hpp"
#include <array>
#include <gtest/gtest.h>

using namespace logarithm;

TEST(Logarithm, Walkthrough) {
  std::array<float, 17> x;
  x.fill(1.f);
  x[0] = 0.75f;
  x[2] = 1.25f;
  x[3] = 3.f;
  x[4] = value(0x3f7fffff);
  x[16] = 2.f;

  // 高精度自然对数舍入到 float 的位模式。零与 1 的前驱单独精确断言。
  std::array<unsigned, 17> expected{};
  expected[0] = 0xbe934b11;
  expected[2] = 0x3e647fbe;
  expected[3] = 0x3f8c9f54;
  expected[4] = 0xb3800000;
  expected[16] = 0x3f317218;

  std::array<float, 17> y;
  auto check = [&](Method method) {
    y.fill(-73.f);
    operation(method)(x.data(), y.data(), x.size());
    for (std::size_t i = 0; i < x.size(); ++i) {
      SCOPED_TRACE(i);
      const unsigned b = bits(y[i]);
      const unsigned ref = expected[i];
      if (x[i] == 1.f || i == 4)
        EXPECT_EQ(b, ref);
      else
        EXPECT_LE(b > ref ? b - ref : ref - b, 1u);
    }
  };
  check(Method::compiler_auto_vec);
#ifdef __RVV10__
  check(Method::split);
  // 固定本版本的求值顺序。相同核心在 k=0 与 k=2 时，末位差的去向不同。
  EXPECT_EQ(bits(y[0]), 0xbe934b10u);
  EXPECT_EQ(bits(y[3]), 0x3f8c9f54u);
  operation(Method::legacy)(x.data(), y.data(), x.size());
  EXPECT_GT(y[4], 0.f);
  EXPECT_NE(bits(y[1]), 0u);
#endif
}
