// 核对有效空结果与无效调用对两份输出的影响。运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_output_state.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

TEST(NormalPlaneSelect, PreservesEarlyExitState)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0, 0, 0.125f));
  normals->push_back(pcl::Normal(0, 0, 1, 0));
  normal_plane_select_test::Model<> model(points);
  model.setInputNormals(normals);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  pcl::Indices inliers;
  const std::vector<double> previous{0.125};
  model.selectWithinDistance(plane, 0.25, inliers);
  ASSERT_EQ((pcl::Indices{0}), inliers);
  ASSERT_EQ(previous, model.error_sqr_dists_);

  // V0 的早退清空调用者的内点，保留上次成功调用留下的残差。
  model.setInputNormals(nullptr);
  model.selectWithinDistance(plane, 0.25, inliers);
  EXPECT_TRUE(inliers.empty());
  EXPECT_EQ(previous, model.error_sqr_dists_);
  model.setInputNormals(normals);
  inliers = {0};
  model.selectWithinDistance(Eigen::Vector3f(0, 0, 1), 0.25, inliers);
  EXPECT_TRUE(inliers.empty());
  EXPECT_EQ(previous, model.error_sqr_dists_);
  model.setModelConstraints([](const Eigen::VectorXf&) { return false; });
  inliers = {0};
  model.selectWithinDistance(plane, 0.25, inliers);
  EXPECT_TRUE(inliers.empty());
  EXPECT_EQ(previous, model.error_sqr_dists_);

  model.setModelConstraints([](const Eigen::VectorXf&) { return true; });
  model.setIndices(pcl::Indices{});
  inliers = {0};
  model.selectWithinDistance(plane, 0.25, inliers);
  EXPECT_TRUE(inliers.empty());
  EXPECT_TRUE(model.error_sqr_dists_.empty());
}

TEST(NormalPlaneSelect, PreservesAliasedOutput)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->emplace_back(0, 0, 0);
  normals->emplace_back(0, 0, 1, 0);
  normal_plane_select_test::Model<> model(points);
  model.setInputNormals(normals);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  pcl::Indices inliers;
  model.selectWithinDistance(plane, 0.25, inliers);
  ASSERT_EQ((pcl::Indices{0}), inliers);
  ASSERT_EQ(1u, model.error_sqr_dists_.size());

  // 普通入口清空输出时也清空了别名指向的模型索引。
  const auto indices = model.getIndices();
  model.selectWithinDistance(plane, 0.25, *indices);
  EXPECT_TRUE(indices->empty());
  EXPECT_TRUE(model.error_sqr_dists_.empty());
}
