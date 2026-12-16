// 在同一次整云调用中测试九个参与字段、有效点计数和点对顺序。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_pair_filter.cpp.md。
#include "lls_fixture.hpp"

#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

#include <limits>

TEST(PointToPlaneLLS, FiltersNineFieldsWithoutShiftingPairs)
{
  auto [source, target] = lls_test::make_pairs<pcl::PointNormal, pcl::PointXYZINormal>(131);
  const auto nan = std::numeric_limits<float>::quiet_NaN();
  const auto inf = std::numeric_limits<float>::infinity();
  source[0].x = nan;
  source[7].y = -inf;
  source[34].z = nan;
  target[63].x = inf;
  target[64].y = nan;
  target[65].z = -inf;
  target[95].normal_x = nan;
  target[127].normal_y = inf;
  target[130].normal_z = nan;

  // 重叠的坏字段只排除一对。源法线和目标强度不参与过滤。
  target[0].normal_z = -inf;
  source[9].normal_x = nan;
  target[12].intensity = nan;
  target[16].normal_x = target[16].normal_y = target[16].normal_z = 0;

  pcl::registration::TransformationEstimationPointToPlaneLLS<
      pcl::PointNormal, pcl::PointXYZINormal> estimate;
  for (bool dense : {true, false}) {
    SCOPED_TRACE(dense);
    source.is_dense = target.is_dense = dense;
#if defined(__RVV10__)
    pcl::registration::detail::PointToPlaneLLSNormalEquation equation;
    ASSERT_TRUE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
        source, target, equation));
    EXPECT_EQ(equation.accepted_points, 122u);
#endif
    Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
    estimate.estimateRigidTransformation(source, target, matrix);
    ASSERT_TRUE(matrix.allFinite());
    EXPECT_LE((matrix - lls_test::expected_matrix()).cwiseAbs().maxCoeff(),
              lls_test::matrix_tolerance);
  }
}
