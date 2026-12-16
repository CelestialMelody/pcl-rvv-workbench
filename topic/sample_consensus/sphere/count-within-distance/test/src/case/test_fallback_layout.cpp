// 从 make verify 运行。用未注册 xyz 的点型检查普通计数回退。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_fallback_layout.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

struct PointWithUnregisteredCoordinates {
  PCL_ADD_POINT4D;
  float intensity = 0;
};

POINT_CLOUD_REGISTER_POINT_STRUCT(PointWithUnregisteredCoordinates,
                                  (float, intensity, intensity))

TEST(SphereCount, FallbackLayout)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<PointWithUnregisteredCoordinates>>();
  PointWithUnregisteredCoordinates point{};
  point.getVector4fMap() << 2, 0, 0, 1;
  cloud->push_back(point);
  pcl::SampleConsensusModelSphere<PointWithUnregisteredCoordinates> model(cloud);
  const Eigen::Vector4f coefficients(0, 0, 0, 0.5f);
  ASSERT_EQ(1u, model.countWithinDistance(coefficients, 1.5));
  EXPECT_EQ(0u, model.countWithinDistance(coefficients, 1.5 - 0x1.4p-25));
}
