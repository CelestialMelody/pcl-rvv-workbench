// 检查带强度的布局以及普通路径支持的双精度坐标。
// 运行 PlaneClipper3DCloud.ReadsXYZFromPointXYZI 或 PreservesDoubleCoordinates。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_point_layout.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

TEST(PlaneClipper3DCloud, ReadsXYZFromPointXYZI)
{
  pcl::PointCloud<pcl::PointXYZI> cloud;
  cloud.resize(131, pcl::PointXYZI(-1.0f, 1.0f, 1.0f, 91.0f));
  cloud[1].z = 3.0f;
  cloud[32].x = 1.0f;
  cloud[130].y = 3.0f;
  // 保留 ax+by+cz >= 3 的点。强度值刻意大于判定阈值。
  const pcl::PlaneClipper3D<pcl::PointXYZI> clipper(Eigen::Vector4f(1, 1, 1, -3));
  pcl::Indices clipped;
  clipper.clipPointCloud3D(cloud, clipped);
  EXPECT_EQ(clipped, (pcl::Indices{1, 32, 130}));
}

TEST(PlaneClipper3DCloud, PreservesDoubleCoordinates)
{
  struct Point {
    double x, y, z;
  };

  pcl::PointCloud<Point> cloud;
  cloud.resize(65, Point{1.0 - 0x1p-40, 0, 0});
  cloud[64].x = 1.0 + 0x1p-40;
  const pcl::PlaneClipper3D<Point> clipper(Eigen::Vector4f(1, 0, 0, -1));
  pcl::Indices clipped;
  clipper.clipPointCloud3D(cloud, clipped);
  EXPECT_EQ(clipped, (pcl::Indices{64}));
}
