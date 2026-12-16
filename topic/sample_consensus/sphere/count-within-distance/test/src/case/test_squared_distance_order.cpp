// 从 make verify 运行。阈值取精确的零，用半个单位的末位检查平方距离求和次序。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_squared_distance_order.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <cstdint>

TEST(SphereCount, SquaredDistanceOrder)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->push_back(pcl::PointXYZ(1.0f, 0x1p-12f, 0x1p-12f));
  pcl::SampleConsensusModelSphere<pcl::PointXYZ> model(cloud);
  const Eigen::Vector4f coefficients(0, 0, 0, 1);
  // 先合并两个 2^-24，得到比 1 大一个单精度间隔的平方距离。
#ifdef SPHERE_COUNT_X_FIRST
  constexpr std::size_t expected = sizeof(pcl::index_t) == sizeof(std::uint32_t) ? 1 : 0;
#else
  constexpr std::size_t expected = 0;
#endif
  EXPECT_EQ(expected, model.countWithinDistance(coefficients, 0.0));
}
