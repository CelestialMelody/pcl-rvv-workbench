// 检查跨批显式索引、容量、别名与非有限坐标的完整输出。
// 运行 PlaneClipper3DCloud.ClipsExplicitSubsetBatches 或 AppendsAliasedSubset。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_subset_batches.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <limits>

namespace {
const pcl::Indices prefix{7, 1, 64};
const pcl::Indices kept_points{1, 17, 33, 64, 128, 256};

pcl::PointCloud<pcl::PointXYZ> makeCloud()
{
  pcl::PointCloud<pcl::PointXYZ> cloud;
  cloud.resize(257, pcl::PointXYZ(-1, 0, 0));
  cloud[1].x = 1.0f;
  cloud[12].x = std::nextafter(1.0f, 0.0f);
  cloud[17].x = std::nextafter(1.0f, 2.0f);
  cloud[32].x = -std::numeric_limits<float>::infinity();
  cloud[33].x = std::numeric_limits<float>::infinity();
  cloud[34] = pcl::PointXYZ(2, std::numeric_limits<float>::infinity(), 0);
  cloud[35].x = std::numeric_limits<float>::quiet_NaN();
  cloud[36] = pcl::PointXYZ(2, 0, -std::numeric_limits<float>::infinity());
  cloud[64].x = cloud[128].x = cloud[256].x = 2.0f;
  cloud.is_dense = false;
  return cloud;
}

void appendExpected(pcl::Indices& expected, const pcl::Indices& subset)
{
  // The plane is x >= 1 with finite y,z. Even zero times infinity is NaN.
  for (auto index : subset)
    if (std::find(kept_points.begin(), kept_points.end(), index) != kept_points.end())
      expected.push_back(index);
}
} // namespace

TEST(PlaneClipper3DCloud, ClipsExplicitSubsetBatches)
{
  const auto cloud = makeCloud();
  const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(Eigen::Vector4f(1, 0, 0, -1));
  const pcl::Indices rejected{12, 32, 34, 35, 36, 0};
  const pcl::Indices mixed{256, 12, 1, 34, 17, 32, 33, 35, 64, 36, 128, 1, 0};
  for (std::size_t size : {63u, 64u, 65u, 129u, 513u}) {
    SCOPED_TRACE(size);
    for (const auto* pattern : {&kept_points, &rejected, &mixed}) {
      pcl::Indices subset;
      for (std::size_t i = 0; i < size; ++i)
        subset.push_back((*pattern)[i % pattern->size()]);
      if (pattern == &mixed)
        subset.back() = 256; // first and last lanes survive, including the partial final batch
      pcl::Indices expected = prefix;
      appendExpected(expected, subset);
      for (const bool reserve : {false, true}) {
        SCOPED_TRACE(reserve);
        pcl::Indices clipped = prefix;
        if (reserve)
          clipped.reserve(prefix.size() + subset.size());
        clipper.clipPointCloud3D(cloud, clipped, subset);
        EXPECT_EQ(clipped, expected);
      }
    }
  }

  // 17 is coprime to 257. The indices visit every record once in a different order.
  pcl::Indices permutation;
  for (std::size_t i = 0; i < cloud.size(); ++i)
    permutation.push_back(static_cast<pcl::index_t>((17 * i + 256) % cloud.size()));
  pcl::Indices clipped = prefix;
  pcl::Indices expected = prefix;
  appendExpected(expected, permutation);
  clipper.clipPointCloud3D(cloud, clipped, permutation);
  EXPECT_EQ(clipped, expected);
}

#if defined(PLANE_CLIP_TEST_ALIAS)
TEST(PlaneClipper3DCloud, AppendsAliasedSubset)
{
  const auto cloud = makeCloud();
  const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(Eigen::Vector4f(1, 0, 0, -1));
  const pcl::Indices pattern{256, 12, 1, 34, 17};
  for (std::size_t size : {5u, 129u}) {
    SCOPED_TRACE(size);
    pcl::Indices subset;
    for (std::size_t i = 0; i < size; ++i)
      subset.push_back(pattern[i % pattern.size()]);
    pcl::Indices expected = subset;
    appendExpected(expected, subset);
    for (const bool reserve : {false, true}) {
      pcl::Indices clipped = subset;
      if (reserve)
        clipped.reserve(expected.size());
      clipper.clipPointCloud3D(cloud, clipped, clipped);
      EXPECT_EQ(clipped, expected);
    }
  }
}
#endif
