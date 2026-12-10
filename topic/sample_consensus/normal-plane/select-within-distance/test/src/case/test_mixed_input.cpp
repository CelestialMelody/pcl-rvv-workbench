// 在同次调用中核对单位、缩放、零和非有限法线，以及非典型曲率。
// 运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_mixed_input.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

TEST(NormalPlaneSelect, MixedNormalsAndCurvature)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>(11, 1);
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>(11, 1);
  const float nan = std::numeric_limits<float>::quiet_NaN();
  const float inf = std::numeric_limits<float>::infinity();
  (*points)[0].z = (*points)[1].z = 0.125f;
  (*points)[7].z = 0.5f;
  (*points)[8].z = 0.78125f;
  (*points)[9].x = nan;
  (*normals)[0] = pcl::Normal(0, 0, 1, 0);
  (*normals)[1] = pcl::Normal(0, 0, 8, 0);
  (*normals)[2] = pcl::Normal(0, 0, 0, 0);
  (*normals)[3] = pcl::Normal(0, 0, 0, 1);
  (*normals)[4] = pcl::Normal(nan, 0, 1, 1);
  (*normals)[5] = pcl::Normal(0, 0, 1, nan);
  (*normals)[6] = pcl::Normal(0, 0, inf, 0);
  (*normals)[7] = pcl::Normal(0, 0, 1, -3);
  (*normals)[8] = pcl::Normal(1, 0, 0, 5);
  (*normals)[9] = pcl::Normal(0, 0, 1, 0);
  (*normals)[10] = pcl::Normal(nan, 0, 1, -3);
  points->is_dense = normals->is_dense = false;

  normal_plane_select_test::Model<> model(points, pcl::Indices{8, 1, 2, 4, 7, 6, 3, 10, 0, 5, 9});
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.25);
  pcl::Indices inliers;
  model.selectWithinDistance(Eigen::Vector4f(0, 0, 1, 0), 0.125, inliers);
  // 曲率 -3 令索引 7 的权重为 1，曲率 5 令索引 8 的权重为 -1。
  const double mixed = std::abs(1.5625 - std::acos(0.0));
  EXPECT_EQ((pcl::Indices{8, 1, 7, 3, 0}), inliers);
  ASSERT_EQ(inliers.size(), model.error_sqr_dists_.size());
  constexpr double tolerance = normal_plane_select_test::direct_input_formula
      ? normal_plane_select_test::residual_tolerance : 0.0;
  EXPECT_NEAR(mixed, model.error_sqr_dists_.front(), tolerance);
  const std::vector<double> other_residuals(model.error_sqr_dists_.begin() + 1, model.error_sqr_dists_.end());
  EXPECT_EQ((std::vector<double>{0.09375, 0.0, 0.0, 0.09375}), other_residuals);
  EXPECT_NEAR(2.1981 * mixed, model.computeVariance(), 2.1981 * tolerance);
}
