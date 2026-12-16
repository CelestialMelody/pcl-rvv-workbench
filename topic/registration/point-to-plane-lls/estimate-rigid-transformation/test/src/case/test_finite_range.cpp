// 区分历史的单精度部分和溢出与坐标差溢出。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_finite_range.cpp.md。
#include "lls_fixture.hpp"

#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

TEST(PointToPlaneLLS, LargeFiniteCoordinates)
{
  auto [source, target] = lls_test::make_pairs(65);
  constexpr float scale = 0x1p65f;
  for (std::size_t i = 0; i < source.size(); ++i) {
    source[i].getVector3fMap() *= scale;
    // 坐标相同使右端保持零，溢出只发生在系数矩阵。
    target[i].getVector3fMap() = source[i].getVector3fMap();
  }

  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal>
      estimate;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimate.estimateRigidTransformation(source, target, matrix);
#if defined(__RVV10__)
  pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
  ASSERT_TRUE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
      source, target, equation));
  EXPECT_EQ(equation.accepted_points, 65u);
#if defined(LLS_EXPECT_FLOAT_ACCUMULATION)
  EXPECT_FALSE(equation.ata.allFinite());
#else
  EXPECT_TRUE(equation.ata.allFinite());
#endif
  EXPECT_TRUE(equation.atb.isZero());
#endif
#if defined(LLS_EXPECT_LEGACY_OVERFLOW)
  EXPECT_FALSE(matrix.allFinite());
  EXPECT_EQ(matrix.row(3), Eigen::RowVector4f(0, 0, 0, 1));
#else
  EXPECT_EQ(matrix, Eigen::Matrix4f::Identity());
#endif
}

TEST(PointToPlaneLLS, LargeFiniteResidual)
{
  lls_test::Pairs<> pairs;
  pairs.source.resize(68);
  pairs.target.resize(68);
  constexpr float shift = 0x1p126f;
  for (std::size_t i = 0; i < pairs.source.size(); ++i) {
    const float sign = i % 2 ? -1 : 1;
    auto& source = pairs.source[i];
    auto& target = pairs.target[i];
    const int normal_axis = i < 64 ? 0 : (i < 66 ? 1 : 2);
    // 正负两侧配对使六列正交。只有 x 方向的 64 对生成大残差，
    // 所以 A^T A 保持有限，而 A^T b 超出 float 累加器的范围。
    source.getVector3fMap() = Eigen::Vector3f::Unit((normal_axis + 1) % 3) * sign;
    target.getVector3fMap() = source.getVector3fMap() + shift * Eigen::Vector3f::UnitX();
    target.getNormalVector3fMap() = Eigen::Vector3f::Unit(normal_axis);
  }

#if defined(__RVV10__)
  pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
  ASSERT_TRUE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
      pairs.source, pairs.target, equation));
  EXPECT_EQ(equation.accepted_points, 68u);
  EXPECT_TRUE(equation.ata.allFinite());
#if defined(LLS_EXPECT_FLOAT_ACCUMULATION)
  EXPECT_FALSE(equation.atb.allFinite());
#else
  EXPECT_EQ(equation.atb(3), 0x1p132);
#endif
#endif

  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal>
      estimate;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimate.estimateRigidTransformation(pairs.source, pairs.target, matrix);
#if defined(LLS_EXPECT_LEGACY_OVERFLOW)
  EXPECT_FALSE(matrix.allFinite());
#else
  Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
  expected(0, 3) = shift;
  EXPECT_EQ(matrix, expected);
#endif
}

TEST(PointToPlaneLLS, HandlesOppositeFiniteCoordinates)
{
  auto [source, target] = lls_test::make_pairs(65);
  // 零法线行在普通迭代器中贡献为零，向量侧先计算同轴坐标差会溢出。
  source[0].x = 0x1p127f;
  target[0].x = -0x1p127f;
  target[0].getNormalVector3fMap().setZero();

  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal>
      estimate;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimate.estimateRigidTransformation(source, target, matrix);
#if defined(__RVV10__)
  pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
  ASSERT_TRUE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
      source, target, equation));
  EXPECT_EQ(equation.accepted_points, 65u);
  EXPECT_TRUE(equation.ata.allFinite());
#if defined(LLS_SUBTRACT_COORDINATES)
  EXPECT_FALSE(equation.atb.allFinite());
#else
  EXPECT_TRUE(equation.atb.allFinite());
#endif
#endif
#if defined(LLS_EXPECT_LEGACY_OVERFLOW)
  EXPECT_FALSE(matrix.allFinite());
#else
  ASSERT_TRUE(matrix.allFinite());
  EXPECT_LE((matrix - lls_test::expected_matrix()).cwiseAbs().maxCoeff(),
            lls_test::matrix_tolerance);
#endif
}
