// 核对消去临界点在整云分流和显式子集中的去留。
// 运行 PlaneClipper3DCloud.ClassifiesCancellationAtDispatchBoundary。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/test/src/case/test_fused_boundary.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include <gtest/gtest.h>

#include <cmath>

TEST(PlaneClipper3DCloud, ClassifiesCancellationAtDispatchBoundary)
{
  // The exact product is 1 - 2^-46. Rounding it first gives 1.
  constexpr float below_one = 0x1.fffffcp-1f;
  constexpr float above_one = 0x1.000002p0f;
  constexpr float residual = -0x1p-46f;
  struct Example {
    const char* product;
    Eigen::Vector3f normal;
    pcl::PointXYZ boundary;
    float release_distance;
  };
  const Example examples[] = {
      {"ax", {below_one, 1, 0}, {above_one, -1, 0}, residual},
      {"by", {1, below_one, 0}, {-1, above_one, 0}, 0.0f},
      {"cz", {1, 0, below_one}, {-1, 0, above_one}, residual},
  };
  const float thresholds[] = {std::nextafter(residual, -1.0f),
                              residual,
                              std::nextafter(residual, 0.0f),
                              std::nextafter(0.0f, -1.0f),
                              0.0f,
                              std::nextafter(0.0f, 1.0f)};

  for (const auto& example : examples) {
    SCOPED_TRACE(example.product);
    for (const std::size_t size : {63u, 64u, 65u}) {
      SCOPED_TRACE(size);
      pcl::PointCloud<pcl::PointXYZ> cloud;
      cloud.resize(size, pcl::PointXYZ(-2.0f, -2.0f, -2.0f));
      cloud[1] = example.boundary;
      cloud.back() = pcl::PointXYZ(2.0f, 2.0f, 2.0f);
      const auto last = static_cast<pcl::index_t>(size - 1);
      const pcl::Indices subset{last, 1, 1};
      for (const float threshold : thresholds) {
        SCOPED_TRACE(threshold);
        const pcl::PlaneClipper3D<pcl::PointXYZ> clipper(
            Eigen::Vector4f(example.normal.x(), example.normal.y(), example.normal.z(),
                            -threshold));
        pcl::Indices clipped{9};
        pcl::Indices expected{9};
        if (example.release_distance >= threshold)
          expected.push_back(1);
        expected.push_back(last);
        clipper.clipPointCloud3D(cloud, clipped);
        EXPECT_EQ(clipped, expected);

        clipped = {9};
        expected = {9, last};
        if (example.release_distance >= threshold) {
          expected.push_back(1);
          expected.push_back(1);
        }
        clipper.clipPointCloud3D(cloud, clipped, subset);
        EXPECT_EQ(clipped, expected);

        // Repeat the same boundary points across several batches. The list can
        // be longer than the cloud and must retain the repeated accepted indices.
        for (std::size_t length : {63u, 64u, 65u, 129u}) {
          SCOPED_TRACE(length);
          pcl::Indices long_subset;
          clipped = {9};
          expected = {9};
          for (std::size_t i = 0; i < length; ++i) {
            const auto index = subset[i % subset.size()];
            long_subset.push_back(index);
            if (index == last || example.release_distance >= threshold)
              expected.push_back(index);
          }
          clipper.clipPointCloud3D(cloud, clipped, long_subset);
          EXPECT_EQ(clipped, expected);
        }
      }
    }
  }
}
