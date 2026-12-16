// 从 make verify 复跑整云矩阵的字段复制和组织结构。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/case/test_copy_all_fields.cpp.md。
#include "transform_cloud.hpp"

TEST(TransformPointCloud, OrganizedCopyAllFields)
{
  using namespace transform_test;
  const auto input = make_cloud(7, 5);
  pcl::PointCloud<pcl::PointXYZI> output;
  pcl::transformPointCloud(input, output, matrix(), true);

  expect_metadata(input, output);
  ASSERT_EQ(output.size(), input.size());
  for (std::size_t i = 0; i < input.size(); ++i) {
    SCOPED_TRACE(i);
    expect_xyz(input[i], output[i]);
    EXPECT_EQ(output[i].intensity, input[i].intensity);
  }
}

TEST(TransformPointCloud, NoCopyReusesDestination)
{
  using namespace transform_test;
  const auto input = make_cloud(7, 5);
  for (const auto prefix : {0u, 19u}) {
    auto output = make_cloud(prefix);
    for (auto& point : output)
      point.intensity = -7.0f;
    output.header.frame_id = "destination";
    output.is_dense = false;
    pcl::transformPointCloud(input, output, matrix(), false);

    expect_metadata(input, output);
    ASSERT_EQ(output.size(), input.size());
    for (std::size_t i = 0; i < input.size(); ++i) {
      SCOPED_TRACE(i);
      expect_xyz(input[i], output[i]);
      // resize 保留原有元素。扩容部分由点类型的默认构造初始化。
      EXPECT_EQ(output[i].intensity, i < prefix ? -7.0f : pcl::PointXYZI{}.intensity);
    }
  }
}
