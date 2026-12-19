// make verify TEST_FILTER=PlaneCount.RegisteredOffsets 或 LayoutFallback。
// 依据独立手算计数验证有前缀、间隔及无法按注册字段读取的点型。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/src/case/test_point_layout.cpp.md。
#include "plane_count_test.hpp"
#include "plane_count_points.hpp"
#include <numeric>

namespace {
template <typename PointT>
void check_layout()
{
  auto cloud = pcl::make_shared<pcl::PointCloud<PointT>>();
  cloud->resize(97);
  // 坐标沿 z 取 0、1、-1，前缀和间隔字段保留 100。
  for (std::size_t i = 0; i < cloud->size(); ++i) {
    const float z = i % 5 == 0 ? 0.0f : (i % 5 == 1 ? 1.0f : -1.0f);
    plane_count_test::set_point((*cloud)[i], 1.0f, -2.0f, z);
  }
  const Eigen::Vector4f plane(0.5f, 0.25f, 0.8291562f, 0.0f);
  // x 与 y 项精确抵消；z 为 0 的点是内点。
  plane_count_test::Model<PointT> model(cloud);
  for (std::size_t n : {17, 33, 65, 97}) {
    pcl::Indices indices(n);
    std::iota(indices.begin(), indices.end(), 0);
    plane_count_test::check_count(model, plane, 0.125, 20);
    for (int pattern = 0; pattern < 2; ++pattern) {
      if (pattern == 1)
        for (std::size_t i = 0; i < n; ++i)
          indices[i] = static_cast<pcl::index_t>((i * 13 + 10) % cloud->size());
      std::size_t expected = 0;
      for (auto index : indices)
        expected += index % 5 == 0;
      model.setIndices(indices);
      plane_count_test::check_count(model, plane, 0.125, expected);
      model.setIndices(pcl::Indices{0, 5, 5, 1, 3});
      plane_count_test::check_count(model, plane, 0.125, 3);
    }
    pcl::Indices stepped;
    for (pcl::index_t index=1; index<static_cast<pcl::index_t>(cloud->size()); index+=2)
      stepped.push_back(index);
    std::size_t stepped_count=0;
    for (auto index : stepped) stepped_count += index % 5 == 0;
    model.setIndices(stepped);
    plane_count_test::check_count(model,plane,0.125,stepped_count);
    pcl::Indices all(cloud->size());
    std::iota(all.begin(), all.end(), 0);
    model.setIndices(all);
  }
}
} // namespace

TEST(PlaneCount, RegisteredOffsets)
{
  check_layout<PlanePointWithPrefix>();
  check_layout<PlanePointWithGaps>();
}

TEST(PlaneCount, LayoutFallback)
{
  check_layout<PlanePointWithUnregisteredXYZ>();
  check_layout<PlanePointWithUnalignedXYZ>();
}

TEST(PlaneCount, BuiltInPointTypes)
{
  check_layout<pcl::PointXYZ>();
  check_layout<pcl::PointXYZI>();
  check_layout<pcl::PointXYZRGBA>();
  check_layout<pcl::PointNormal>();
  check_layout<pcl::PointXYZRGBNormal>();
}
