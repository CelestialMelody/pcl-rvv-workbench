// 从 make verify 运行 TransformPointCloud.CoordinateStorage，核对坐标区的偏移与写回范围。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/layout/test_coordinate_storage.cpp.md。
#include "transform_cloud.hpp"

#include <limits>

namespace {

// 普通 se3 以 data 为准，单独的同名成员必须保留。
struct SeparateCoordinates {
  float x = 101, y = 102, z = 103;
  float data[4]{};
  int label = 31;
};

struct OffsetCoordinates {
  int label = 31;
  union {
    float data[4];
    struct { float x, y, z; };
  };
};

template <typename Point>
void checkStorage()
{
  for (const auto size : {15u, 16u, 17u, 33u}) {
    pcl::PointCloud<Point> input(size, 1);
    for (std::size_t i = 0; i < size; ++i) {
      input[i].data[0] = -2;
      input[i].data[1] = 3;
      input[i].data[2] = static_cast<float>(i);
      input[i].data[3] = -4;
      input[i].label = static_cast<int>(i);
    }
    for (bool copy : {false, true}) {
      for (bool alias : {false, true}) {
        auto result = input;
        if (!alias)
          for (auto& point : result) {
            point.label = -1;
            if constexpr (std::is_same_v<Point, SeparateCoordinates>) {
              point.x = 201;
              point.y = 202;
              point.z = 203;
            }
          }
        pcl::transformPointCloud(alias ? result : input, result, transform_test::matrix(), copy);
        ASSERT_EQ(result.size(), size);
        for (std::size_t i = 0; i < size; ++i) {
          SCOPED_TRACE(i);
          ASSERT_EQ(result[i].data[0], 3.25f);
          ASSERT_EQ(result[i].data[1], 0.5f);
          ASSERT_EQ(result[i].data[2], static_cast<float>(i) + 3);
          ASSERT_EQ(result[i].data[3], 1);
          ASSERT_EQ(result[i].label, alias || copy ? static_cast<int>(i) : -1);
          if constexpr (std::is_same_v<Point, SeparateCoordinates>) {
            // 仅写坐标时，独立成员应保留输出云的原值。
            ASSERT_EQ(result[i].x, alias || copy ? 101 : 201);
            ASSERT_EQ(result[i].y, alias || copy ? 102 : 202);
            ASSERT_EQ(result[i].z, alias || copy ? 103 : 203);
          }
        }
      }
    }
  }
}

} // namespace

TEST(TransformPointCloud, CoordinateStorage)
{
  checkStorage<SeparateCoordinates>();
  checkStorage<OffsetCoordinates>();
}

TEST(TransformPointCloud, SeparateCoordinatesNonDense)
{
  // 非稠密入口先检查具名成员，即使 data 中三个坐标都有限。
  pcl::PointCloud<SeparateCoordinates> input(33, 1);
  input.is_dense = false;
  input[16].x = std::numeric_limits<float>::quiet_NaN();
  input[16].data[0] = 8;
  input[16].data[3] = -4;
  for (bool copy : {false, true}) {
    for (bool alias : {false, true}) {
      auto output = input;
      if (!alias) {
        output[16].data[0] = 9;
        output[16].data[3] = -5;
      }
      pcl::transformPointCloud(alias ? output : input, output, transform_test::matrix(), copy);
      ASSERT_EQ(output.size(), input.size());
      EXPECT_FALSE(output.is_dense);
      EXPECT_EQ(output[16].data[0], alias || copy ? 8 : 9);
      EXPECT_EQ(output[16].data[3], alias || copy ? -4 : -5);
      for (const auto i : {15u, 17u, 32u}) {
        EXPECT_EQ(output[i].data[0], 0.25f);
        EXPECT_EQ(output[i].data[1], -1.5f);
        EXPECT_EQ(output[i].data[2], 3);
        EXPECT_EQ(output[i].data[3], 1);
      }
    }
  }
}
