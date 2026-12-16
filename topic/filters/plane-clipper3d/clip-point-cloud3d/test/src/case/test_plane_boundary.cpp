// 用恰在平面上及相邻的可表示坐标检查闭半空间。
// 运行 PlaneClipper3DCloud.IncludesPlaneAndPositiveSide。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_plane_boundary.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

TEST(PlaneClipper3DCloud, IncludesPlaneAndPositiveSide)
{
  pcl::PointCloud<pcl::PointXYZ> cloud;
  cloud.resize(69, pcl::PointXYZ(0.0f, 1.0f, 0.0f));
  cloud[3].x = std::nextafter(2.0f, 0.0f);
  cloud[4].x = 2.0f;
  cloud[5].x = std::nextafter(2.0f, 3.0f);
  cloud[65].x = 2.0f;
  cloud[67].x = std::numeric_limits<float>::quiet_NaN();
  cloud.is_dense = false;

  // 在 y=1、z=0 时，2x-y+z/2 >= 3 等价于 x >= 2。
  const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(Eigen::Vector4f(2, -1, 0.5f, -3));
  pcl::Indices clipped;
  clipper.clipPointCloud3D(cloud, clipped);
  EXPECT_EQ(clipped, (pcl::Indices{4, 5, 65}));
}
