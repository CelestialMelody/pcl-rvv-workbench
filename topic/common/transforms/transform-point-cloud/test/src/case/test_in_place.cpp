// 从 make verify 复跑同一朵点云作输入和输出的公开调用。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/case/test_in_place.cpp.md。
#include "transform_cloud.hpp"

TEST(TransformPointCloud, InPlace)
{
  using namespace transform_test;
  const auto original = make_cloud(7, 5);
  for (const bool copy_all_fields : {false, true}) {
    SCOPED_TRACE(copy_all_fields);
    auto cloud = original;
    const auto* storage = cloud.data();
    pcl::transformPointCloud(cloud, cloud, matrix(), copy_all_fields);

    expect_metadata(original, cloud);
    ASSERT_EQ(cloud.size(), original.size());
    EXPECT_EQ(cloud.data(), storage);
    for (std::size_t i = 0; i < cloud.size(); ++i) {
      SCOPED_TRACE(i);
      // 输出 y 依赖于写回前的 x，坐标互换会揭示先写后读的问题。
      expect_xyz(original[i], cloud[i]);
      EXPECT_EQ(cloud[i].intensity, original[i].intensity);
    }
  }
}
