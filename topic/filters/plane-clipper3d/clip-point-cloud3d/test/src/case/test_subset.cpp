// 检查大云上的显式子集仍按子集次序逐点判定，并保留重复项。
// 运行 PlaneClipper3DCloud.AppendsSubsetInItsOwnOrder。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_subset.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

#include <cstdint>
#include <type_traits>

TEST(PlaneClipper3DCloud, AppendsSubsetInItsOwnOrder)
{
  pcl::PointCloud<pcl::PointXYZ> cloud;
  cloud.resize(130, pcl::PointXYZ(1.0f, 1.0f, 0.0f));
  cloud[4] = pcl::PointXYZ(0x1.000002p0f, -1.0f, 0.0f);
  cloud[12] = pcl::PointXYZ(0.0f, -1.0f, 0.0f);
  const pcl::Indices subset{129, 4, 12, 4, 0};

  const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(Eigen::Vector4f(0x1.fffffcp-1f, 1, 0, 0));
  pcl::Indices clipped{7, 8};
  clipper.clipPointCloud3D(cloud, clipped, subset);
#if defined(__RVV10__) && defined(PLANE_CLIP_EXPECT_LEGACY)
  // V1 的提前分流影响了常量折叠，运行时融合乘加使点 4 落在负侧。
  if constexpr (std::is_same_v<pcl::index_t, std::int32_t>) {
    EXPECT_EQ(clipped, (pcl::Indices{7, 8, 129, 0}));
    return;
  }
#endif
  EXPECT_EQ(clipped, (pcl::Indices{7, 8, 129, 4, 4, 0}));
}
