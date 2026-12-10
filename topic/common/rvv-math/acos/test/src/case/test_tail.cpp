// make verify TOPIC=common/rvv-math/acos TEST_FILTER=VectorTail.LoadStore
// 用实际 e32m2 段长安排输入，检查各活跃通道和值域之外的输出哨兵。
#include <precision.hpp>

namespace workbench::rvv_math {
namespace {

TEST(VectorTail, LoadStore)
{
  const auto vl = vector_lanes();
  ASSERT_GT(vl, 1u);
  const auto inf = std::numeric_limits<float>::infinity();
  const auto nan = std::numeric_limits<float>::quiet_NaN();
  const std::array<float, 7> seeds = {
      0.0f, 1.0f, std::nextafter(1.0f, 0.0f), 0.999f, nan, inf, -0.25f,
  };
  std::vector<float> x;
  std::vector<Pair> pairs;
  for (std::size_t i = 0; i < 2 * vl + 3; ++i) {
    x.push_back(seeds[i % seeds.size()]);
    pairs.push_back({{x.back(), 0.25f, -0.25f}, {0.99f, x[(i+1)/2], 0.125f}});
  }
  const Pairs batch(pairs);
  for (bool acute : {false, true}) {
#if defined(__RVV10__)
    constexpr auto method = Method::powell_6;
#else
    constexpr auto method = Method::compiler_auto_vec;
#endif
    const auto run = checked_operation(method, acute);
    ASSERT_NE(run, nullptr);
    for (std::size_t n : {std::size_t{0}, std::size_t{1}, vl-1, vl, vl+1, 2*vl, 2*vl+3}) {
      SCOPED_TRACE(n);
      constexpr float guard = -123.0f;
      std::vector<float> out(x.size() + 2, guard);
      run(acute ? batch.view() : Input{{x.data()}}, out.data() + 1, n);
      EXPECT_EQ(out.front(), guard);
      for (std::size_t i = 0; i < n; ++i) {
        const float expected = scalar_acos(method, acute ? dot(pairs[i]) : x[i]);
        if (std::isnan(expected))
          EXPECT_TRUE(std::isnan(out[i+1])) << i;
        else
          EXPECT_EQ(bits(out[i+1]), bits(expected)) << i;
      }
      for (std::size_t i = n + 1; i < out.size(); ++i)
        EXPECT_EQ(out[i], guard) << i;
    }
  }
  std::printf("tail e32m2_lanes=%zu lengths=0,1,%zu,%zu,%zu,%zu,%zu\n",
              vl, vl-1, vl, vl+1, 2*vl, 2*vl+3);
}

} // namespace
} // namespace workbench::rvv_math
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/test/src/case/test_tail.cpp.md。
