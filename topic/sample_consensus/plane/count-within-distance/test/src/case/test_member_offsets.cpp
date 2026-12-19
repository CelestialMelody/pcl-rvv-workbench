// make verify TEST_FILTER=PlaneCount.RegisteredAliasFallback。
// 当注册的 x 字段位置与普通计数使用的 x 成员不同，必须保留普通读取方式。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/src/case/test_member_offsets.cpp.md。
#include "plane_count_test.hpp"
#include <pcl/rvv_point_traits.h>

struct PlanePointWithAlias {
  PCL_ADD_POINT4D;
  float registered_x = 100;
};
POINT_CLOUD_REGISTER_POINT_STRUCT(PlanePointWithAlias,
    (float, registered_x, x)(float, y, y)(float, z, z))

static_assert(pcl::rvv::RVVXYZFloatFields<PlanePointWithAlias>::kX != offsetof(PlanePointWithAlias, x));

TEST(PlaneCount, RegisteredAliasFallback)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<PlanePointWithAlias>>();
  cloud->resize(97);
  for (std::size_t i = 0; i < cloud->size(); ++i) {
    auto& p = (*cloud)[i];
    p.getVector4fMap() << (i % 3 == 0 ? 0.125f : 0.5f), 0, 0, 1;
  }
  plane_count_test::Model<PlanePointWithAlias> model(cloud);
  plane_count_test::check_count(model, Eigen::Vector4f(1, 0, 0, 0), 0.25, 33);
  model.setIndices(pcl::Indices{0, 1, 3, 3});
  plane_count_test::check_count(model, Eigen::Vector4f(1, 0, 0, 0), 0.25, 3);
}
