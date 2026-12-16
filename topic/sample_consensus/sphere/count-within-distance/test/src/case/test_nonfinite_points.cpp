// 从 make verify 运行。检查有限球壳内的 NaN 和无穷坐标不计入结果。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_nonfinite_points.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <limits>

TEST(SphereCount, NonFinitePoints)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->push_back(pcl::PointXYZ(1, 0, 0));
  cloud->push_back(pcl::PointXYZ(1, std::numeric_limits<float>::quiet_NaN(), 0));
  cloud->push_back(pcl::PointXYZ(0, 0, std::numeric_limits<float>::infinity()));
  cloud->is_dense = false;
  const Eigen::Vector4f coefficients(0, 0, 0, 1);
  pcl::SampleConsensusModelSphere<pcl::PointXYZ> model(cloud);
  EXPECT_EQ(1u, model.countWithinDistance(coefficients, 0.25));
}
