// make verify TEST_FILTER=PlaneCount.OffsetLimitFallback。
// 用稀疏初始化的宽记录触发真实 32 位字节偏移上界，无需写入 4 GiB 内存。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/src/case/test_offset_limit.cpp.md。
#include "plane_count_test.hpp"
#include "plane_count_points.hpp"
#include <limits>

TEST(PlaneCount, OffsetLimitFallback)
{
  using Point = PlaneWidePoint;
  constexpr auto limit = std::numeric_limits<std::uint32_t>::max() / sizeof(Point);
  static_assert(limit == 4095);
  static_assert(pcl::rvv::offsetsFitU32<Point>(limit));
  static_assert(!pcl::rvv::offsetsFitU32<Point>(limit + 1));
  static_assert(limit * sizeof(Point) <= std::numeric_limits<std::uint32_t>::max());
  static_assert((limit + 1) * sizeof(Point) > std::numeric_limits<std::uint32_t>::max());
  const Eigen::Vector4f plane(0, 0, 1, 0);
  for (std::size_t size : {limit, limit + 1, limit + 2}) {
    SCOPED_TRACE(size);
    auto cloud = pcl::make_shared<pcl::PointCloud<Point>>();
    cloud->resize(size);
    cloud->front().z = 0.5f;
    cloud->back().z = 0.125f;
    // size == limit+2 时最后一个点的索引为 4096，byte offset 为 2^32。
    // 若溢出而读取第 0 项，三个重复内点都会丢失。
    const auto last = static_cast<pcl::index_t>(size - 1);
    const plane_count_test::Model<Point> model(cloud, pcl::Indices{last, 0, last, last});
    plane_count_test::check_count(model, plane, 0.25, 3);
  }
}
