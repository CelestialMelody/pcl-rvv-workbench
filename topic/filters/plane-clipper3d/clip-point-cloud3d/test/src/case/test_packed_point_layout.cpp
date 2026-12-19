// 检查坐标未对齐的紧凑点型能编译并保留普通裁剪结果。
// 运行 PlaneClipper3DCloud.ClipsPackedPointLayouts。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_packed_point_layout.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

#include <cstddef>

namespace {

#pragma pack(push, 1)
struct PackedPoint {
  char tag;
  float x, y, z;
};

struct alignas(float) PackedFieldsPoint {
  char tag;
  float x, y, z;
};
#pragma pack(pop)

static_assert(sizeof(PackedPoint) % alignof(float) != 0);
static_assert(alignof(PackedFieldsPoint) == alignof(float));
static_assert(offsetof(PackedFieldsPoint, x) % alignof(float) != 0);

template <typename PointT>
void checkPackedPointClipping()
{
  pcl::PointCloud<PointT> cloud;
  cloud.resize(65, PointT{'p', -1.0f, 0.0f, 0.0f});
  cloud[1].x = 1.0f;
  cloud[32].y = 1.0f;
  cloud[64].z = -3.0f;

  const pcl::PlaneClipper3D<PointT> clipper(Eigen::Vector4f(1, 2, -1, -1));
  pcl::Indices clipped{17};
  clipper.clipPointCloud3D(cloud, clipped);
  EXPECT_EQ(clipped, (pcl::Indices{17, 1, 32, 64}));

  const pcl::Indices subset{64, 2, 1, 64};
  clipped = {17};
  clipper.clipPointCloud3D(cloud, clipped, subset);
  EXPECT_EQ(clipped, (pcl::Indices{17, 64, 1, 64}));

  pcl::Indices long_subset;
  pcl::Indices expected{17};
  for (std::size_t i = 0; i < 33; ++i) {
    long_subset.insert(long_subset.end(), {64, 2, 1, 64});
    expected.insert(expected.end(), {64, 1, 64});
  }
  clipped = {17};
  clipper.clipPointCloud3D(cloud, clipped, long_subset);
  EXPECT_EQ(clipped, expected);
}

} // namespace

TEST(PlaneClipper3DCloud, ClipsPackedPointLayouts)
{
  {
    SCOPED_TRACE("packed record");
    checkPackedPointClipping<PackedPoint>();
  }
  {
    SCOPED_TRACE("aligned record with packed coordinates");
    checkPackedPointClipping<PackedFieldsPoint>();
  }
}
