// 在同一片点云上检查整云和显式子集按序追加下标。
// 运行 PlaneClipper3DCloud.AppendsInCloudOrder。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_append_order.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

TEST(PlaneClipper3DCloud, AppendsInCloudOrder)
{
  pcl::PointCloud<pcl::PointXYZ> cloud;
  cloud.resize(257, pcl::PointXYZ(1.0f, 1.0f, 0.0f));
  for (const auto index : {32, 64, 127, 254})
    cloud[index].x = 3.0f;
  cloud[17].x = 2.0f;
  cloud[31] = pcl::PointXYZ(2.0f, 1.0f, 2.0f);
  cloud[256].x = 2.0f;

  const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(Eigen::Vector4f(2, -1, 0.5f, -3));
  pcl::Indices clipped{101, 17};
  clipper.clipPointCloud3D(cloud, clipped);
  EXPECT_EQ(clipped, (pcl::Indices{101, 17, 17, 31, 32, 64, 127, 254, 256}));

  const pcl::Indices subset{256, 18, 17, 31, 17};
  clipped = {101, 17};
  clipper.clipPointCloud3D(cloud, clipped, subset);
  EXPECT_EQ(clipped, (pcl::Indices{101, 17, 256, 17, 31, 17}));
}
