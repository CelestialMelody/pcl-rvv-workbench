// 用两组阈值核对锐角误差导致的多选和漏选。运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_angle_threshold.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <cmath>

TEST(NormalPlaneSelect, AngleSensitiveSelection)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>(3, 1);
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>(3, 1);
  (*points)[0].z = (*points)[1].z = 0.125f;
  (*normals)[0] = pcl::Normal(0.6f, 0, 0.8f, 0);
  (*normals)[1] = pcl::Normal(1, 0, 0, 0);
  normal_plane_select_test::Model<> model(points, pcl::Indices{1, 0, 1});
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  constexpr bool direct = normal_plane_select_test::direct_threshold;

  pcl::Indices inliers;
  model.selectWithinDistance(plane, 0.847898, inliers);
  const pcl::Indices upper = direct ? pcl::Indices{1, 0, 1} : pcl::Indices{0};
  ASSERT_EQ(upper, inliers);
  ASSERT_EQ(inliers.size(), model.error_sqr_dists_.size());
  const double ordinary_distance[] = {0.0625 + 0.5 * std::acos(static_cast<double>(0.8f)),
                                     0.0625 + 0.5 * std::acos(0.0)};
  for (std::size_t i = 0; i < inliers.size(); ++i)
    EXPECT_NEAR(ordinary_distance[inliers[i]], model.error_sqr_dists_[i],
                normal_plane_select_test::residual_tolerance);

  model.selectWithinDistance(plane, 0.3842506, inliers);
  EXPECT_EQ(direct ? pcl::Indices{} : pcl::Indices{0}, inliers);
  EXPECT_EQ(inliers.size(), model.error_sqr_dists_.size());
}
