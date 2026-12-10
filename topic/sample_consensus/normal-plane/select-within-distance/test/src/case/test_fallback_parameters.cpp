// 核对权重 1 与非有限阈值按普通路径选择。运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_fallback_parameters.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <limits>

TEST(NormalPlaneSelect, FallbackParameters)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0, 0, 100));
  normals->push_back(pcl::Normal(0, 0, 1, 0));
  normal_plane_select_test::Model<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(1.0);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  pcl::Indices inliers;
  model.selectWithinDistance(plane, 0.125, inliers);
  EXPECT_EQ((pcl::Indices{0}), inliers);
  EXPECT_EQ((std::vector<double>{0.0}), model.error_sqr_dists_);

  model.setNormalDistanceWeight(0.0);
  model.selectWithinDistance(plane, std::numeric_limits<double>::infinity(), inliers);
  EXPECT_EQ((pcl::Indices{0}), inliers);
  EXPECT_EQ((std::vector<double>{100.0}), model.error_sqr_dists_);
  model.selectWithinDistance(plane, std::numeric_limits<double>::quiet_NaN(), inliers);
  EXPECT_TRUE(inliers.empty());
  EXPECT_TRUE(model.error_sqr_dists_.empty());
}
