// make verify TOPIC=common/rvv-math/acos TEST_FILTER='AcuteAngle.*'
// 输入为 float32 向量对；分别检查点积约化、方向角及目标 PCL 的普通角度。
#include <precision.hpp>

#include <pcl/common/common.h>

#include <random>

namespace workbench::rvv_math {
namespace {

Vec3 normalized(double x, double y, double z)
{
  const double length = std::sqrt(x*x + y*y + z*z);
  return {static_cast<float>(x/length), static_cast<float>(y/length), static_cast<float>(z/length)};
}

double target_acute(const Pair& p, bool normal_plane)
{
  const auto& a = p.a;
  const auto& b = p.b;
  const double angle = normal_plane ?
      pcl::getAngle3D(Eigen::Vector4f(a[0], a[1], a[2], 0), Eigen::Vector4f(b[0], b[1], b[2], 0)) :
      pcl::getAngle3D(Eigen::Vector3f(a[0], a[1], a[2]), Eigen::Vector3f(b[0], b[1], b[2]));
  return std::min(angle, std::acos(-1.0) - angle);
}

TEST(AcuteAngle, UnitVectors)
{
  const Vec3 axis{1, 0, 0};
  const Vec3 diagonal = normalized(1, 1, 1);
  const std::vector<Pair> anchored = {
      {axis, axis}, {axis, {-1, 0, 0}}, {axis, {0, 1, 0}}, {axis, normalized(-1, 1, 0)},
      {axis, normalized(1, 1e-5, 0)}, {axis, normalized(1, 0.001, 0)},
      {diagonal, normalized(1, 1.0001, 1)}, {diagonal, diagonal},
  };
  auto pairs = anchored;
  std::mt19937 random(0x261126u);
  const auto value = [&] { return 2.0 * static_cast<double>(random() >> 8u) * 0x1p-24 - 1.0; };
  const auto direction = [&] {
    const double x = value(), y = value(), z = value();
    return normalized(x, y, z);
  };
  for (std::size_t i = 0; i < 4096; ++i)
    pairs.push_back({direction(), direction()});

  const Pairs batch(pairs);
  std::vector<long double> ref, geom;
  std::vector<double> pcl3, pcl4;
  std::vector<float> x;
  Error reduction, target3, target4;
  for (const auto& p : pairs) {
    x.push_back(dot(p));
    ref.push_back(std::acos(static_cast<long double>(x.back())));
    geom.push_back(geometric_angle(p));
    pcl3.push_back(target_acute(p, false));
    pcl4.push_back(target_acute(p, true));
    const auto i = x.size() - 1;
    reduction.add(i, x[i], static_cast<float>(ref[i]), geom[i]);
    target3.add(i, x[i], static_cast<float>(pcl3[i]), geom[i]);
    target4.add(i, x[i], static_cast<float>(pcl4[i]), geom[i]);
  }
  reduction.print("unit-geometric", "rounded-dot-acos", pairs.size());
  target3.print("unit-geometric", "pcl-vector3-rounded", pairs.size());
  target4.print("unit-geometric", "pcl-vector4-rounded", pairs.size());
  EXPECT_LE(reduction.maximum, 8e-4);
  EXPECT_LE(target3.maximum, 8e-4);
  EXPECT_LE(target4.maximum, 8e-4);

  for (const auto& candidate : approximations) {
    SCOPED_TRACE(candidate.name);
    std::vector<float> out(pairs.size(), -1.0f);
    const auto run = checked_operation(candidate.method, true);
    if (run)
      run(batch.view(), out.data(), out.size());
    Error raw, geometry, target;
    for (std::size_t i = 0; i < pairs.size(); ++i) {
      const float same_fma = scalar_acos(candidate.method, x[i]);
      if (!run)
        out[i] = same_fma;
      ASSERT_TRUE(std::isfinite(out[i]) && out[i] >= 0) << "index=" << i;
      ASSERT_EQ(bits(out[i]), bits(same_fma)) << "index=" << i;
      raw.add(i, x[i], out[i], ref[i]);
      geometry.add(i, x[i], out[i], geom[i]);
      target.add(i, x[i], out[i], pcl4[i]);
      if (candidate.method == Method::powell_6 && i < anchored.size()) {
        const auto& a = pairs[i].a;
        const auto& b = pairs[i].b;
        std::printf("unit_fixture index=%zu a_bits=%08x,%08x,%08x b_bits=%08x,%08x,%08x "
                    "dot=%.9g actual=%.9g geom=%.21Lg pcl3=%.17g pcl4=%.17g\n",
                    i, bits(a[0]), bits(a[1]), bits(a[2]), bits(b[0]), bits(b[1]), bits(b[2]),
                    x[i], out[i], geom[i], pcl3[i], pcl4[i]);
      }
    }
    raw.print("unit-dot", candidate.name, out.size());
    geometry.print("unit-geometric", candidate.name, out.size());
    target.print("unit-target4", candidate.name, out.size());
    EXPECT_LE(raw.maximum, candidate.limit);
    EXPECT_LE(geometry.maximum, candidate.limit + 8e-4);
    EXPECT_LE(target.maximum, candidate.limit + 1.6e-3);
  }
}

TEST(AcuteAngle, NonUnitAndInvalid)
{
  const Vec3 axis{1, 0, 0};
  const float nan = std::numeric_limits<float>::quiet_NaN(), inf = std::numeric_limits<float>::infinity();
  const std::vector<Pair> pairs = {
      {{2, 0, 0}, normalized(1, std::sqrt(3.0), 0)},
      {{0.5f, 0, 0}, {-0.5f, 0, 0}},
      {{0, 0, 0}, axis},
      {{nan, 0, 0}, axis},
      {{inf, 0, 0}, axis},
      {axis, {0, -inf, 0}},
  };
  const Pairs batch(pairs);
  std::vector<float> out(pairs.size(), -1.0f);
  const auto run = checked_operation(Method::powell_6, true);
  if (run)
    run(batch.view(), out.data(), out.size());
  else
    for (std::size_t i = 0; i < pairs.size(); ++i)
      out[i] = scalar_acos(Method::powell_6, dot(pairs[i]));

  EXPECT_EQ(bits(out[0]), 0u);
  EXPECT_NEAR(target_acute(pairs[0], true), std::acos(0.5), 3e-7);
  EXPECT_NEAR(geometric_angle(pairs[0]), std::acos(0.5L), 3e-7);
  EXPECT_NEAR(out[1], std::acos(0.25L), 2e-6);
  EXPECT_EQ(target_acute(pairs[1], true), 0);
  EXPECT_NEAR(out[2], std::acos(0.0L), 2e-6);
  EXPECT_EQ(bits(out[3]), 0u);
  EXPECT_EQ(bits(out[4]), 0u);
  EXPECT_EQ(bits(out[5]), 0u);
  for (std::size_t i = 0; i < pairs.size(); ++i)
    std::printf("acute_diagnostic index=%zu dot=%.9g output=%.9g output_bits=%08x pcl4=%.17g\n",
                i, dot(pairs[i]), out[i], bits(out[i]), target_acute(pairs[i], true));
}

} // namespace
} // namespace workbench::rvv_math
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/test/src/case/test_acute_angle.cpp.md。
