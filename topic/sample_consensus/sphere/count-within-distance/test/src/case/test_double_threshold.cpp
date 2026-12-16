// 从 make verify 运行。用单轴点隔离 double 阈值向 float 提前转换的影响。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_double_threshold.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <cstdint>

TEST(SphereCount, DoubleThresholdBounds)
{
  constexpr double threshold = 1.5 - 0x1.4p-25;
  ASSERT_EQ(1.5f, static_cast<float>(threshold));

  // 两个单轴点分别命中舍入后的内界和外界，平方距离都能用 float 精确表示。
  const auto check_bound = [threshold](float radius, float x) {
    SCOPED_TRACE(radius);
    auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
    cloud->push_back(pcl::PointXYZ(x, 0, 0));
    pcl::SampleConsensusModelSphere<pcl::PointXYZ> model(cloud);
    const Eigen::Vector4f coefficients(0, 0, 0, radius);
    EXPECT_EQ(1u, model.countWithinDistance(coefficients, 1.5));
#if defined(SPHERE_COUNT_EXPECT_V1)
    constexpr std::size_t expected = sizeof(pcl::index_t) == sizeof(std::uint32_t) ? 1 : 0;
#else
    constexpr std::size_t expected = 0;
#endif
    EXPECT_EQ(expected, model.countWithinDistance(coefficients, threshold));
  };
  check_bound(2.0f, 0.5f);
  check_bound(0.5f, 2.0f);
}
