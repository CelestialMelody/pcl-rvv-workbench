// 从 make verify 运行 TransformPointCloud.PackedPoint，检查紧凑点型的模板实例化。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/layout/test_packed_point.cpp.md。
#include "transform_cloud.hpp"

#include <cstddef>

namespace {

#pragma pack(push, 1)
template <std::size_t Alignment>
struct alignas(Alignment) PackedPoint {
  char tag;
  union {
    float data[4];
    struct { float x, y, z; };
  };
};
#pragma pack(pop)

static_assert(sizeof(PackedPoint<1>) == 17);
static_assert(sizeof(PackedPoint<4>) == 20);
static_assert(offsetof(PackedPoint<4>, data) == 1);

template <typename Point>
void checkPackedPoint()
{
  // 实例化完整入口即可触发不合规的 RVV 静态断言。空云避免普通 se3 解引用未对齐指针。
  const pcl::PointCloud<Point> input;
  pcl::PointCloud<Point> output;
  pcl::transformPointCloud(input, output, transform_test::matrix());
  EXPECT_TRUE(output.empty());
}
} // namespace

TEST(TransformPointCloud, PackedPoint)
{
  checkPackedPoint<PackedPoint<1>>();
  checkPackedPoint<PackedPoint<4>>();
}
