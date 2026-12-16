// 从 make verify 运行，检查注册坐标的非标准布局点型能实例化并使用普通计数。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/guard/test_nonstandard_point.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <type_traits>

struct SpherePointWithDerivedField : pcl::PointXYZ {
  float intensity = 0;
};

static_assert(!std::is_standard_layout_v<SpherePointWithDerivedField>);

// 注册宏会为这个特意选用的非标准布局类型实例化 offsetof。
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalidoffsetof"
POINT_CLOUD_REGISTER_POINT_STRUCT(SpherePointWithDerivedField,
                                  (float, x, x)(float, y, y)(float, z, z))
#pragma GCC diagnostic pop

// 显式实例化也应只生成该点型可用的取数路径。
template class pcl::SampleConsensusModelSphere<SpherePointWithDerivedField>;

TEST(SphereCount, RegisteredNonStandardPointFallsBack)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<SpherePointWithDerivedField>>();
  cloud->resize(2);
  (*cloud)[0].getVector3fMap() << 1, 0, 0;
  // 零阈值下，普通求和将第二点放在单位球外。
  (*cloud)[1].getVector3fMap() << 1, 0x1p-12f, 0x1p-12f;
  const Eigen::Vector4f coefficients(0, 0, 0, 1);
  const pcl::SampleConsensusModelSphere<SpherePointWithDerivedField> model(cloud);
  EXPECT_EQ(1u, model.countWithinDistance(coefficients, 0.0));
}
