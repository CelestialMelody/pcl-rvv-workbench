// 检查尺寸拒绝、64 点分流以及普通实现的模板回退。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_dispatch.cpp.md。
#include "lls_fixture.hpp"

#include <pcl/register_point_struct.h>
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

struct LLSPointWithDoubleCoordinates {
  double x, y, z;
};
POINT_CLOUD_REGISTER_POINT_STRUCT(LLSPointWithDoubleCoordinates,
                                  (double, x, x)(double, y, y)(double, z, z))

TEST(PointToPlaneLLS, LeavesMatrixUnchangedForSizeMismatch)
{
  auto [source, target] = lls_test::make_pairs(65);
  target.resize(64);
  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal>
      estimate;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimate.estimateRigidTransformation(source, target, matrix);
  EXPECT_EQ(matrix, Eigen::Matrix4f::Constant(-7));
}

TEST(PointToPlaneLLS, KeepsThe64PointBoundary)
{
  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal>
      estimate;
  for (std::size_t count : {63u, 64u, 65u}) {
    SCOPED_TRACE(count);
    const auto [source, target] = lls_test::make_pairs(count);
#if defined(__RVV10__)
    pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
    EXPECT_EQ(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
                  source, target, equation), count >= 64);
#endif
    Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
    estimate.estimateRigidTransformation(source, target, matrix);
    ASSERT_TRUE(matrix.allFinite());
    EXPECT_LE((matrix - lls_test::expected_matrix()).cwiseAbs().maxCoeff(),
              lls_test::matrix_tolerance);
  }
}

TEST(PointToPlaneLLS, FallsBackForNonFloatCoordinatesOrMatrix)
{
  const auto [source, target] = lls_test::make_pairs<LLSPointWithDoubleCoordinates>(129);
#if defined(__RVV10__)
  pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
  EXPECT_FALSE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
      source, target, equation));
#endif
  pcl::registration::TransformationEstimationPointToPlaneLLS<
      LLSPointWithDoubleCoordinates, pcl::PointNormal> estimate;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimate.estimateRigidTransformation(source, target, matrix);
  ASSERT_TRUE(matrix.allFinite());
  EXPECT_LE((matrix - lls_test::expected_matrix()).cwiseAbs().maxCoeff(),
            lls_test::matrix_tolerance);

  const auto [float_source, float_target] = lls_test::make_pairs(129);
  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal,
                                                             double> estimate_double;
  Eigen::Matrix4d double_matrix = Eigen::Matrix4d::Constant(-7);
  estimate_double.estimateRigidTransformation(float_source, float_target, double_matrix);
  ASSERT_TRUE(double_matrix.allFinite());
  EXPECT_LE((double_matrix - lls_test::expected_matrix().cast<double>()).cwiseAbs().maxCoeff(),
            lls_test::matrix_tolerance);
}
