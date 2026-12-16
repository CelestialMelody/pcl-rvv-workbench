// 从 make verify 运行，用正阈值检查球壳外界处的平方距离累加次序。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_positive_threshold_order.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <cstdint>

TEST(SphereCount, PositiveThresholdSquaredDistanceOrder)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->push_back(pcl::PointXYZ(1.0f, 0x1p-12f, 0x1p-12f));
  pcl::SampleConsensusModelSphere<pcl::PointXYZ> model(cloud);
  const Eigen::Vector4f coefficients(0, 0, 0, 0.75f);
  // (0.75 + 0.25)^2 恰为 1。相邻两次检查分别将外界移到 1 的两侧。
  EXPECT_EQ(0u, model.countWithinDistance(coefficients, 0.25 - 0x1p-24));
  EXPECT_EQ(1u, model.countWithinDistance(coefficients, 0.25 + 0x1p-24));
#ifdef SPHERE_COUNT_X_FIRST
  constexpr std::size_t expected = sizeof(pcl::index_t) == sizeof(std::uint32_t) ? 1 : 0;
#else
  constexpr std::size_t expected = 0;
#endif
  EXPECT_EQ(expected, model.countWithinDistance(coefficients, 0.25));
}
