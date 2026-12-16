// 从 make verify 运行，检查已注册但字段偏移未对齐的点型回退。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/guard/test_unaligned_point.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <cstddef>
#include <type_traits>

#pragma pack(push, 1)
struct PackedSpherePoint {
  char label = 0;
  float x = 0;
  float y = 0;
  float z = 0;

  Eigen::Vector3f getVector3fMap() const
  {
    // 从打包字段复制数值，普通路径无需建立指向未对齐地址的引用。
    return {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
  }
};
#pragma pack(pop)

static_assert(std::is_standard_layout_v<PackedSpherePoint>);
static_assert(offsetof(PackedSpherePoint, x) == 1);

POINT_CLOUD_REGISTER_POINT_STRUCT(PackedSpherePoint,
                                  (float, x, x)(float, y, y)(float, z, z))

TEST(SphereCount, RegisteredUnalignedPointFallsBack)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<PackedSpherePoint>>();
  cloud->resize(2);
  (*cloud)[0].x = 1;
  (*cloud)[1].x = 2;
  const Eigen::Vector4f coefficients(0, 0, 0, 1);
  const pcl::SampleConsensusModelSphere<PackedSpherePoint> model(cloud);
  EXPECT_EQ(1u, model.countWithinDistance(coefficients, 0.25));
}
