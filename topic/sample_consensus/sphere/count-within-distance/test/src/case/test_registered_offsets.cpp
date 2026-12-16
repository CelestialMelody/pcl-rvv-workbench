// 从 make verify 运行，检查首字段偏移和坐标间隔对按索引取点的影响。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_registered_offsets.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <cstddef>

struct SpherePointWithPrefix {
  float tag = 100;
  float x = 0, y = 0, z = 0;

  Eigen::Vector3f getVector3fMap() const { return {x, y, z}; }
};

struct SpherePointWithGaps {
  float tag = 100;
  float x = 0;
  float gap_xy = 100;
  float y = 0;
  float gap_yz = 100;
  float z = 0;

  Eigen::Vector3f getVector3fMap() const { return {x, y, z}; }
};

POINT_CLOUD_REGISTER_POINT_STRUCT(SpherePointWithPrefix,
                                  (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(SpherePointWithGaps,
                                  (float, x, x)(float, y, y)(float, z, z))

static_assert(offsetof(SpherePointWithPrefix, x) == sizeof(float));
static_assert(offsetof(SpherePointWithGaps, y) == 3 * sizeof(float));
static_assert(offsetof(SpherePointWithGaps, z) == 5 * sizeof(float));

namespace {

template <typename PointT>
void
check_registered_offsets()
{
  auto cloud = pcl::make_shared<pcl::PointCloud<PointT>>();
  cloud->resize(6);
  // 绕非零球心分别沿 x、y、z 移动 2。误把标记或间隔当坐标就会读到 100。
  for (auto& point : *cloud) {
    point.x = 1;
    point.y = 2;
    point.z = 3;
  }
  (*cloud)[1].x += 2;
  (*cloud)[2].y -= 2;
  (*cloud)[3].z += 2;

  // 索引 0 对应球心，索引 3 出现两次，4 和 5 没有入选。
  const pcl::SampleConsensusModelSphere<PointT> model(cloud, pcl::Indices{3, 0, 2, 1, 3});
  EXPECT_EQ(4u, model.countWithinDistance(Eigen::Vector4f(1, 2, 3, 2), 0.25));
}

} // namespace

TEST(SphereCount, RegisteredCoordinateOffsets)
{
  check_registered_offsets<SpherePointWithPrefix>();
  check_registered_offsets<SpherePointWithGaps>();
}
