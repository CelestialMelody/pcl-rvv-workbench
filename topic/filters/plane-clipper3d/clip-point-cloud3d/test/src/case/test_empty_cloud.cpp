// 检查空点云调用保留已有输出。
// 运行 PlaneClipper3DCloud.LeavesOutputForEmptyCloud。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_empty_cloud.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

TEST(PlaneClipper3DCloud, LeavesOutputForEmptyCloud)
{
  const pcl::PointCloud<pcl::PointXYZ> cloud;
  const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(Eigen::Vector4f(1, 0, 0, 0));
  pcl::Indices clipped{2, 1};
  clipper.clipPointCloud3D(cloud, clipped);
  EXPECT_EQ(clipped, (pcl::Indices{2, 1}));
}
