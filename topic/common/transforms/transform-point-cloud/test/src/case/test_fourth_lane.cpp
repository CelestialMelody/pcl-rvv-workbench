// 从 make verify 用 TEST_FILTER=TransformPclCompatibility.ResetsFourthLane 核对当前 PCL 的齐次分量。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/case/test_fourth_lane.cpp.md。
#include "transform_cloud.hpp"

TEST(TransformPclCompatibility, ResetsFourthLane)
{
  using namespace transform_test;
  for (const auto size : {15u, 16u, 17u}) {
    for (const bool copy_all_fields : {false, true}) {
      SCOPED_TRACE(size);
      SCOPED_TRACE(copy_all_fields);
      auto input = make_cloud(size);
      auto output = make_cloud(size);
      for (auto& point : input)
        point.data[3] = -4.0f;
      for (auto& point : output)
        point.data[3] = 7.0f;

      pcl::transformPointCloud(input, output, matrix(), copy_all_fields);
      auto in_place = input;
      pcl::transformPointCloud(in_place, in_place, matrix(), copy_all_fields);
      for (std::size_t i = 0; i < size; ++i) {
        SCOPED_TRACE(i);
        EXPECT_EQ(output[i].data[3], 1.0f);
        EXPECT_EQ(in_place[i].data[3], 1.0f);
      }
    }
  }
}
