// 对照已知小转角和位移，检查三种代表点型的公开整云矩阵。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_public_matrix.cpp.md。
#include "lls_fixture.hpp"

#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

#include <iostream>

namespace {

template <typename Source, typename Target>
void
check_matrix(const char* label)
{
  SCOPED_TRACE(label);
  const auto [source, target] = lls_test::make_pairs<Source, Target>(2053);
  pcl::registration::TransformationEstimationPointToPlaneLLS<Source, Target> estimate;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimate.estimateRigidTransformation(source, target, matrix);
  ASSERT_TRUE(matrix.allFinite());
  const float error = (matrix - lls_test::expected_matrix()).cwiseAbs().maxCoeff();
  EXPECT_LE(error, lls_test::matrix_tolerance);
  EXPECT_EQ(matrix.row(3), Eigen::RowVector4f(0, 0, 0, 1));
  std::cout << label << " matrix_max_abs_error=" << error << '\n';
}

} // namespace

TEST(PointToPlaneLLS, EstimatesKnownRigidMatrix)
{
  check_matrix<pcl::PointNormal, pcl::PointNormal>("PointNormal -> PointNormal");
  check_matrix<pcl::PointXYZ, pcl::PointNormal>("PointXYZ -> PointNormal");
  check_matrix<pcl::PointXYZ, pcl::PointXYZINormal>("PointXYZ -> PointXYZINormal");
}
