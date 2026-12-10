// make verify TOPIC=common/rvv-math/acos TEST_FILTER='AcosAccuracy.*'
// 输入为旧网格、扩展网格、固定种子和相邻 float32；输出最大绝对误差与位型对照。
#include <precision.hpp>

#include <cfenv>
#include <random>

namespace workbench::rvv_math {
namespace {

void check_grid(const char* name, const std::vector<float>& x)
{
  ASSERT_EQ(std::fegetround(), FE_TONEAREST);
  std::vector<long double> reference;
  reference.reserve(x.size());
  for (const float value : x)
    reference.push_back(std::acos(static_cast<long double>(value)));

  double override_limit = 0.0;
  if (const auto* limit_text = std::getenv("PCL_MATH_ABS_LIMIT")) {
    char* end;
    override_limit = std::strtod(limit_text, &end);
    ASSERT_TRUE(end != limit_text && *end == '\0' && std::isfinite(override_limit) && override_limit > 0)
        << "PCL_MATH_ABS_LIMIT must be a finite positive value";
  }

  for (const auto& candidate : approximations) {
    SCOPED_TRACE(candidate.name);
    std::vector<float> out(x.size(), -1.0f);
    const auto run = checked_operation(candidate.method, false);
    if (run)
      run(Input{{x.data()}}, out.data(), x.size());
    Error stats;
    for (std::size_t i = 0; i < x.size(); ++i) {
      const float same_fma = scalar_acos(candidate.method, x[i]);
      if (!run)
        out[i] = same_fma;
      ASSERT_TRUE(std::isfinite(out[i]) && out[i] >= 0) << "index=" << i << " x=" << x[i];
      ASSERT_EQ(bits(out[i]), bits(same_fma)) << "index=" << i << " x_bits=" << bits(x[i]);
      if (x[i] == 1.0f && candidate.method != Method::nelder_mead_8)
        ASSERT_EQ(bits(out[i]), 0u);
      stats.add(i, x[i], out[i], reference[i]);
    }
    stats.print(name, candidate.name, x.size());
    EXPECT_LE(stats.maximum, override_limit > 0 ? override_limit : candidate.limit)
        << "x=" << stats.x << " x_bits=" << bits(stats.x)
        << " expected=" << stats.reference << " actual=" << stats.actual;
  }
}

TEST(AcosAccuracy, HistoricalGrid)
{
  std::vector<float> x(65536);
  for (std::size_t i = 0; i < x.size(); ++i)
    x[i] = (static_cast<float>(i) / static_cast<float>(x.size() - 1)) * 0.999f;
  check_grid("historical", x);
}

TEST(AcosAccuracy, Domain)
{
  std::vector<float> x(131073);
  for (std::size_t i = 0; i < x.size(); ++i)
    x[i] = static_cast<float>(i) / static_cast<float>(x.size() - 1);
  check_grid("uniform", x);

  std::mt19937 random(0x261126u);
  for (auto& value : x)
    value = static_cast<float>(random() >> 8u) * 0x1p-24f;
  check_grid("random", x);
}

TEST(AcosAccuracy, EndpointsAndAdjacentFloats)
{
  const auto inf = std::numeric_limits<float>::infinity();
  std::vector<float> x = {0.0f, -0.0f, std::nextafter(0.0f, 1.0f), 1.0f, 0.999f};
  float below = 1.0f, left = 0.999f, right = 0.999f;
  for (int i = 0; i < 4096; ++i) {
    below = std::nextafter(below, 0.0f);
    left = std::nextafter(left, 0.0f);
    right = std::nextafter(right, inf);
    x.insert(x.end(), {below, left, right});
  }
  check_grid("adjacent", x);
  const auto run = checked_operation(Method::powell_6, false);
  for (float value : {0.0f, 0.999f, std::nextafter(0.999f, 0.0f),
                      std::nextafter(0.999f, inf), std::nextafter(1.0f, 0.0f), 1.0f}) {
    float out = scalar_acos(Method::powell_6, value);
    if (run)
      run(Input{{&value}}, &out, 1);
    std::printf("boundary x=%.9g x_bits=%08x actual=%.9g actual_bits=%08x ref=%.21Lg\n",
                value, bits(value), out, bits(out), std::acos(static_cast<long double>(value)));
  }
}

TEST(AcosAccuracy, SpecialValues)
{
  const float inf = std::numeric_limits<float>::infinity();
  const std::vector<float> x = {0.5f, std::nextafter(1.0f, inf), -0.25f,
                                std::numeric_limits<float>::quiet_NaN(), inf, -inf, 1.0f};
  std::vector<float> out(x.size());
  const auto run = checked_operation(Method::powell_6, false);
  if (run)
    run(Input{{x.data()}}, out.data(), x.size());
  else
    std::transform(x.begin(), x.end(), out.begin(), [](float v) {
      return scalar_acos(Method::powell_6, v);
    });

  EXPECT_NEAR(out[0], std::acos(0.5L), 2e-6);
  EXPECT_EQ(bits(out[1]), 0u);
  EXPECT_TRUE(std::isfinite(out[2]) && out[2] > std::acos(0.0L));
  EXPECT_EQ(bits(out[3]), 0u);
  EXPECT_EQ(bits(out[4]), 0u);
  EXPECT_EQ(out[5], inf);
  EXPECT_EQ(bits(out[6]), 0u);
  for (std::size_t i = 0; i < out.size(); ++i)
    std::printf("acos_diagnostic x_bits=%08x output_bits=%08x\n", bits(x[i]), bits(out[i]));
}

} // namespace
} // namespace workbench::rvv_math
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/test/src/case/test_acos_accuracy.cpp.md。
