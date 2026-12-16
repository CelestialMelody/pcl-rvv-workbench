// 从 make verify 复跑短输入、非稠密、双精度及非标准布局路径。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/case/test_fallback.cpp.md。
#include "transform_cloud.hpp"

#include <cmath>
#include <limits>
#include <type_traits>

TEST(TransformPointCloud, ShortCloudAndTail)
{
  using namespace transform_test;
  for (const auto size : {0u, 1u, 15u, 16u, 17u, 33u}) {
    SCOPED_TRACE(size);
    auto cloud = make_cloud(size);
    const auto original = cloud;
    if (!cloud.empty())
      cloud.back().data[3] = -4.0f;
    pcl::transformPointCloud(cloud, cloud, matrix());
    ASSERT_EQ(cloud.size(), size);
    for (std::size_t i = 0; i < cloud.size(); ++i)
      expect_xyz(original[i], cloud[i]);
    if (size > 0 && size < 16)
      EXPECT_EQ(cloud.back().data[3], 1.0f);
  }
}

TEST(TransformPointCloud, NonDenseSkipsNonFinite)
{
  using namespace transform_test;
  auto input = make_cloud(7, 5);
  input.is_dense = false;
  input[1].x = std::numeric_limits<float>::quiet_NaN();
  input[33].y = -std::numeric_limits<float>::infinity();

  for (const bool copy_all_fields : {false, true}) {
    SCOPED_TRACE(copy_all_fields);
    auto output = make_cloud(7, 5);
    output[1] = output[33] = pcl::PointXYZI(6.0f, 7.0f, 8.0f, -9.0f);
    pcl::transformPointCloud(input, output, matrix(), copy_all_fields);

    expect_metadata(input, output);
    ASSERT_EQ(output.size(), input.size());
    for (std::size_t i = 0; i < input.size(); ++i) {
      SCOPED_TRACE(i);
      if (i != 1 && i != 33) {
        expect_xyz(input[i], output[i]);
      }
      else if (copy_all_fields) {
        if (i == 1)
          EXPECT_TRUE(std::isnan(output[i].x));
        else
          EXPECT_EQ(output[i].x, input[i].x);
        EXPECT_EQ(output[i].y, input[i].y);
        EXPECT_EQ(output[i].z, input[i].z);
        EXPECT_EQ(output[i].intensity, input[i].intensity);
      }
      else {
        EXPECT_EQ(output[i].x, 6.0f);
        EXPECT_EQ(output[i].y, 7.0f);
        EXPECT_EQ(output[i].z, 8.0f);
        EXPECT_EQ(output[i].intensity, -9.0f);
      }
    }
  }
}

TEST(TransformPointCloud, DoubleMatrixRetainsPrecision)
{
  auto cloud = transform_test::make_cloud(17);
  for (auto& point : cloud)
    point.x = 0x1p24f;
  Eigen::Matrix4d transform = Eigen::Matrix4d::Identity();
  transform(0, 0) = 1.0 + 0x1p-30;
  transform(0, 3) = -0x1p24;
  pcl::transformPointCloud(cloud, cloud, transform);
  // 把矩阵先舍入成 float 会把 1 + 2^-30 变成 1，抵消后得到 0。
  for (const auto& point : cloud)
    EXPECT_EQ(point.x, 0x1p-6f);
}

TEST(TransformPointCloud, NonStandardLayoutFallsBack)
{
  struct PointWithLabel : pcl::PointXYZ {
    int label = 53;
  };
  static_assert(!std::is_standard_layout_v<PointWithLabel>);

  pcl::PointCloud<PointWithLabel> cloud(17, 1);
  for (auto& point : cloud) {
    point.x = 2.0f;
    point.y = 3.0f;
    point.z = 4.0f;
    point.data[3] = -4.0f;
  }
  const auto original = cloud;
  pcl::transformPointCloud(cloud, cloud, transform_test::matrix());
  for (std::size_t i = 0; i < cloud.size(); ++i) {
    transform_test::expect_xyz(original[i], cloud[i]);
    EXPECT_EQ(cloud[i].data[3], 1.0f);
    EXPECT_EQ(cloud[i].label, original[i].label);
  }
}
