// Check XYZ offsets with a leading field and with gaps between coordinates.
// Run PlaneClipper3DCloud.ReadsShiftedAndGappedCoordinates.
// See doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_coordinate_offsets.cpp.md.
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

#include <cstddef>

namespace {
struct ShiftedXYZ {
  float tag, x, y, z;
};

struct GappedXYZ {
  float tag, x, extra_y, y, extra_z, z;
};

static_assert(offsetof(ShiftedXYZ, x) == 4 && offsetof(ShiftedXYZ, y) == 8 &&
              offsetof(ShiftedXYZ, z) == 12);
static_assert(offsetof(GappedXYZ, x) == 4 && offsetof(GappedXYZ, y) == 12 &&
              offsetof(GappedXYZ, z) == 20);

template <typename PointT>
void checkCoordinateOffsets(const PointT& initial)
{
  pcl::PointCloud<PointT> cloud;
  cloud.resize(81, initial);
  cloud[1].x = 2.0f;
  cloud[16].y = 1.0f;
  cloud[80].z = 1.0f;

  const pcl::PlaneClipper3D<PointT> clipper(Eigen::Vector4f(1, 2, 3, -2));
  pcl::Indices clipped{42};
  clipper.clipPointCloud3D(cloud, clipped);
  EXPECT_EQ(clipped, (pcl::Indices{42, 1, 16, 80}));

  clipped = {42};
  clipper.clipPointCloud3D(cloud, clipped, pcl::Indices{80, 2, 16, 80, 1});
  EXPECT_EQ(clipped, (pcl::Indices{42, 80, 16, 80, 1}));

  pcl::Indices subset;
  pcl::Indices expected{42};
  for (std::size_t i = 0; i < 27; ++i) {
    subset.insert(subset.end(), {80, 2, 16, 80, 1});
    expected.insert(expected.end(), {80, 16, 80, 1});
  }
  clipped = {42};
  clipper.clipPointCloud3D(cloud, clipped, subset);
  EXPECT_EQ(clipped, expected);
}
} // namespace

TEST(PlaneClipper3DCloud, ReadsShiftedAndGappedCoordinates)
{
  // Reading a tag or padding field as a coordinate would select every point.
  checkCoordinateOffsets(ShiftedXYZ{100, 0, 0, 0});
  checkCoordinateOffsets(GappedXYZ{100, 0, 100, 0, 100, 0});
}
