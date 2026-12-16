// 从 make verify 运行。检查非空点云明确设为空索引时的计数。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_empty_indices.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

TEST(SphereCount, EmptyIndices)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->push_back(pcl::PointXYZ(1, 0, 0));
  pcl::SampleConsensusModelSphere<pcl::PointXYZ> model(cloud);
  const Eigen::Vector4f coefficients(0, 0, 0, 1);
  ASSERT_EQ(1u, model.countWithinDistance(coefficients, 0.0));
  model.setIndices(pcl::Indices{});
  EXPECT_EQ(0u, model.countWithinDistance(coefficients, 0.0));
}
