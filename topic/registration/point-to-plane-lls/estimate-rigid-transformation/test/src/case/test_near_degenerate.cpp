// 复现有限正规方程在近退化输入上的非有限矩阵和较大平移误差。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_near_degenerate.cpp.md。
#include <pcl/point_types.h>
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

#include <Eigen/Geometry>

#include <array>
#include <cstddef>

namespace {
using SourceCloud = pcl::PointCloud<pcl::PointXYZ>;
using TargetCloud = pcl::PointCloud<pcl::PointNormal>;
using Solver =
    pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ,
                                                              pcl::PointNormal>;
using Vector = Eigen::Vector3f;

const std::array<Vector, 3> normals{Vector::UnitZ(), Vector::UnitX(), Vector::UnitY()};
constexpr float offset_angle = 0x1p-13f;

void
fillOffsetPairs(SourceCloud& source, TargetCloud& target, float center, float spread)
{
  for (std::size_t i = 0; i < source.size(); ++i) {
    const float sign = i % 2 == 0 ? 1.f : -1.f;
    const std::size_t group = i < 16 ? 0u : (i < 40 ? 1u : 2u);
    const std::array<Vector, 3> positions{
        Vector(0, center + sign * spread, 0), sign * Vector::UnitZ(), sign * Vector::UnitX()};
    const float dz = group == 0 ? sign * spread * offset_angle : 0.f;
    source[i].getVector3fMap() = positions[group];
    target[i].getVector3fMap() = positions[group] + Vector(0, 0, dz);
    target[i].getNormalVector3fMap() = normals[group];
  }
}

Eigen::Matrix4f
expectedOffsetMotion(float center)
{
  Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
  expected.topLeftCorner<3, 3>() =
      Eigen::AngleAxisf(offset_angle, Vector::UnitX()).toRotationMatrix();
  expected(2, 3) = -(center * offset_angle);
  return expected;
}

#if defined(__RVV10__)
void
expectOrdinaryFallback(const SourceCloud& source, const TargetCloud& target)
{
  namespace detail = pcl::registration::detail;
  detail::PointToPlaneLLSNormalEquation equation;
  ASSERT_TRUE(
      detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(source, target, equation));
  EXPECT_EQ(equation.accepted_points, source.size());
  EXPECT_TRUE(equation.ata.allFinite());
  EXPECT_TRUE(equation.atb.allFinite());

  // 这两组方程已通过有限性检查，求解保护单独决定回退。
  const Eigen::Matrix4f sentinel = Eigen::Matrix4f::Constant(-7);
  Eigen::Matrix4f trial = sentinel;
  EXPECT_FALSE(
      detail::estimatePointToPlaneLLSFullCloudBlockRVVFusedFormula(source, target, trial));
  EXPECT_EQ(trial, sentinel);
}
#endif
} // namespace

TEST(PointToPlaneLLSConditioning, RestoresIdentityForNearlyDependentColumns)
{
  SourceCloud source(66, 1);
  TargetCloud target(66, 1);
  for (std::size_t i = 0; i < source.size(); ++i) {
    const float sign = i % 2 == 0 ? 1.f : -1.f;
    const std::size_t group = (i % 6) / 2;
    const std::array<Vector, 3> positions{
        Vector(0, 1.f + sign * 0x1p-13f, 0), sign * Vector::UnitZ(), sign * Vector::UnitX()};
    source[i].getVector3fMap() = positions[group];
    target[i].getVector3fMap() = positions[group];
    target[i].getNormalVector3fMap() = normals[group];
  }

  // 两云相同。只有 1 ± 2^-13 的微小差异区分绕 x 转动与沿 z 平移。
  Eigen::Matrix4f result = Eigen::Matrix4f::Constant(-7);
  Solver{}.estimateRigidTransformation(source, target, result);
  EXPECT_TRUE(result.allFinite());
  EXPECT_EQ(result, Eigen::Matrix4f::Identity());
#if defined(__RVV10__)
  expectOrdinaryFallback(source, target);
#endif
}

TEST(PointToPlaneLLSConditioning, RecoversFiniteMotionWithLargeOffset)
{
  SourceCloud source(64, 1);
  TargetCloud target(64, 1);
  fillOffsetPairs(source, target, 2048.f, 1.f);

  // 对 z 法线约束，angle * (2048 ± 1) - 1/4 应等于 ± angle。
  const Eigen::Matrix4f expected = expectedOffsetMotion(2048.f);
  Eigen::Matrix4f result = Eigen::Matrix4f::Constant(-7);
  Solver{}.estimateRigidTransformation(source, target, result);
  EXPECT_TRUE(result.allFinite());
  EXPECT_LE((result - expected).cwiseAbs().maxCoeff(), 1e-6f) << result;
#if defined(__RVV10__)
  expectOrdinaryFallback(source, target);
#endif
}

TEST(PointToPlaneLLSAccumulation, RecoversMotionAboveConditionCutoff)
{
  // 将整体坐标同比放大。归一化的条件相同，单精度块和丢失的平移量会放大。
  for (const float center : {2048.f, 0x1p20f}) {
    SCOPED_TRACE(center);
    SourceCloud source(64, 1);
    TargetCloud target(64, 1);
    fillOffsetPairs(source, target, center, center * (13.5f / 2048.f));

    const Eigen::Matrix4f expected = expectedOffsetMotion(center);
    Eigen::Matrix4f result = Eigen::Matrix4f::Constant(-7);
    Solver{}.estimateRigidTransformation(source, target, result);
    ASSERT_TRUE(result.allFinite());
    EXPECT_LE((result - expected).cwiseAbs().maxCoeff(), 1e-6f) << result;
#if defined(__RVV10__)
    EXPECT_TRUE(pcl::registration::detail::estimatePointToPlaneLLSFullCloudBlockRVVFusedFormula(
        source, target, result));
#endif
  }
}

TEST(PointToPlaneLLSAccumulation, PreservesTinyRightHandSide)
{
  constexpr float position_scale = 0x1p-74f;
  constexpr float angle = 0x1p-6f;
  SourceCloud source(68, 1);
  TargetCloud target(68, 1);
  const std::array<Vector, 3> positions{Vector::UnitY(), Vector::UnitZ(), Vector::UnitX()};
  const std::array<Vector, 3> directions{Vector::UnitX(), Vector::UnitY(), Vector::UnitZ()};
  for (std::size_t i = 0; i < source.size(); ++i) {
    const float sign = i % 2 == 0 ? 1.f : -1.f;
    const std::size_t group = i < 64 ? 0u : (i < 66 ? 1u : 2u);
    const Vector p = (sign * position_scale) * positions[group];
    const float dx = group == 0 ? -sign * position_scale * angle : 0.f;
    source[i].getVector3fMap() = p;
    target[i].getVector3fMap() = p + Vector(dx, 0, 0);
    target[i].getNormalVector3fMap() = directions[group];
  }

  // 归一化后的系数矩阵是单位阵。绕 z 项的单对贡献 2^-154 小于 float 可表示范围。
  Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
  expected.topLeftCorner<3, 3>() =
      Eigen::AngleAxisf(angle, Vector::UnitZ()).toRotationMatrix();
  Eigen::Matrix4f result = Eigen::Matrix4f::Constant(-7);
  Solver{}.estimateRigidTransformation(source, target, result);
  ASSERT_TRUE(result.allFinite());
  EXPECT_LE((result - expected).cwiseAbs().maxCoeff(), 1e-6f) << result;
#if defined(__RVV10__)
  pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
  ASSERT_TRUE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
      source, target, equation));
  EXPECT_EQ(equation.atb(2), 0x1p-148);
#endif
}
