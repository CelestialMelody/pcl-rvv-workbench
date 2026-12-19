// 核对派生类的逐点谓词在普通路径与 V1 整云路径中的行为。
// 运行 PlaneClipper3DCloud.UsesDerivedPredicateOnOrdinaryPath。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_virtual_predicate.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

#include <cstdint>
#include <type_traits>

TEST(PlaneClipper3DCloud, UsesDerivedPredicateOnOrdinaryPath)
{
  struct DerivedClipper : pcl::PlaneClipper3D<pcl::PointXYZ> {
    DerivedClipper() : pcl::PlaneClipper3D<pcl::PointXYZ>(Eigen::Vector4f(1, 0, 0, 0)) {}
    bool clipPoint3D(const pcl::PointXYZ& point) const override { return point.y > 0; }
  };

  const DerivedClipper clipper;
  const pcl::Clipper3D<pcl::PointXYZ>& interface = clipper;
  pcl::PointCloud<pcl::PointXYZ> cloud;
  cloud.resize(65, pcl::PointXYZ(-1.0f, -1.0f, 0.0f));
  cloud[3].x = 1.0f;
  cloud[4].y = 1.0f;

  pcl::Indices clipped;
  interface.clipPointCloud3D(cloud, clipped, pcl::Indices{3, 4});
  EXPECT_EQ(clipped, (pcl::Indices{4}));

  pcl::Indices subset;
  pcl::Indices expected{7, 8};
  for (std::size_t i = 0; i < 43; ++i) {
    subset.insert(subset.end(), {4, 3, 4});
    expected.insert(expected.end(), {4, 4});
  }
  clipped = {7, 8};
  interface.clipPointCloud3D(cloud, clipped, subset);
  EXPECT_EQ(clipped, expected);

  clipped.clear();
  interface.clipPointCloud3D(cloud, clipped);
#if defined(__RVV10__) && defined(PLANE_CLIP_EXPECT_LEGACY)
  if constexpr (std::is_same_v<pcl::index_t, std::int32_t>) {
    EXPECT_EQ(clipped, (pcl::Indices{3}));
    return;
  }
#endif
  EXPECT_EQ(clipped, (pcl::Indices{4}));
}
