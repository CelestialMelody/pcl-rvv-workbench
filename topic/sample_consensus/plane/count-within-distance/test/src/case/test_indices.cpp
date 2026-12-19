// make verify TEST_FILTER=PlaneCount.IndicesAndTail 或 EmptyAndInvalidModel。
// 核对恒等批、端点相同的混合批、乱序重复、末批和非零起点。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/src/case/test_indices.cpp.md。
#include "plane_count_test.hpp"
#include <pcl/rvv_point_traits.h>
#include <numeric>
#include <cmath>

using plane_count_test::Model;
using plane_count_test::check_count;

TEST(PlaneCount, IndicesAndTail)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
  cloud->resize(97);
  for (std::size_t i = 0; i < cloud->size(); ++i) {
    auto& p = (*cloud)[i];
    p = pcl::PointXYZI(0, 0, i % 4 == 0 ? 0.125f : 0.5f, 37);
    p.data[3] = 17; // 齐次第四分量须固定为 1，不读取 data[3]。
  }
  const Eigen::Vector4f plane(0, 0, 1, -0.125f);
  Model<pcl::PointXYZI> model(cloud);
  for (const std::size_t n : {1, 7, 8, 15, 16, 17, 31, 32, 33, 65, 97}) {
    SCOPED_TRACE(n);
    pcl::Indices indices(n);
    std::iota(indices.begin(), indices.end(), 0);
    for (int pattern = 0; pattern < 3; ++pattern) {
      if (pattern == 1 && n > 3)
        indices[1] = indices[2] = 0; // 首尾仍为恒等，中间替换成重复内点。
      if (pattern == 2)
        for (std::size_t j = 0; j < n; ++j)
          indices[j] = static_cast<pcl::index_t>((j * 17 + 4) % cloud->size());
      std::size_t expected = 0;
      for (const auto index : indices)
        expected += (index % 4 == 0);
      model.setIndices(indices);
      check_count(model, plane, 0.25, expected);
#ifdef __RVV10__
      if constexpr (sizeof(pcl::index_t) == sizeof(std::uint32_t)) {
        for (const std::size_t start : {std::size_t{0}, n / 2, n, n + 1}) {
          using Layout = pcl::rvv::RVVXYZFloatFields<pcl::PointXYZI>;
          EXPECT_EQ(model.countWithinDistanceStandard(plane, 0.25, start),
                    model.template countWithinDistanceRVV<Layout>(plane, 0.25, start));
        }
      }
#endif
    }
  }
}

TEST(PlaneCount, EmptyAndInvalidModel)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->emplace_back(0, 0, 0);
  Model<pcl::PointXYZ> model(cloud);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  EXPECT_EQ(1u, model.countWithinDistance(plane, 0.25));
  model.setIndices(pcl::Indices{}); // 构造函数传空列表会生成整云索引，显式 setIndices 才为空。
  check_count(model, plane, 0.25, 0);
  model.setIndices(pcl::Indices{0});
  EXPECT_EQ(0u, model.countWithinDistance(Eigen::VectorXf::Zero(3), 0.25));
  model.setModelConstraints([](const Eigen::VectorXf&) { return false; });
  EXPECT_EQ(0u, model.countWithinDistance(plane, 0.25));
}

TEST(PlaneCount, MixedIdentityChunks)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
  cloud->resize(97);
  for (std::size_t i = 0; i < cloud->size(); ++i)
    (*cloud)[i] = pcl::PointXYZI(0, 0, i % 4 == 0 ? 0.125f : 0.5f, 77);
  pcl::Indices indices(cloud->size());
  std::iota(indices.begin(), indices.end(), 0);
  // 首尾仍相等，前两批有 8 个内点。位置 35 改成内点，36 改为外点，37 重复内点。
  indices[35] = indices[37] = 0;
  indices[36] = 3;
  const Model<pcl::PointXYZI> model(cloud, indices);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  check_count(model, plane, 0.25, 26);
#ifdef __RVV10__
  if constexpr (sizeof(pcl::index_t) == sizeof(std::uint32_t)) {
    using Layout = pcl::rvv::RVVXYZFloatFields<pcl::PointXYZI>;
    EXPECT_EQ(model.countWithinDistanceStandard(plane, 0.25, 8),
              model.template countWithinDistanceRVV<Layout>(plane, 0.25, 8));
  }
#endif
}

TEST(PlaneCount, BoundaryMixedAcrossBatches)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
  cloud->resize(97);
  for (std::size_t i = 0; i < cloud->size(); ++i)
    (*cloud)[i] = pcl::PointXYZI(0, 0, i % 4 == 0 ? 0.0625f : 0.5f, 77);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  const Model<pcl::PointXYZI> model(cloud);
  const double threshold = std::nextafter(0.125, 1.0);
  // Place exactly representable threshold cases in different vector batches.
  check_count(model, plane, threshold, 25);
  (*cloud)[35].z = 0.125f;
  check_count(model, plane, threshold, 26);
  (*cloud)[63].z = 0.125f;
  check_count(model, plane, threshold, 27);
}

TEST(PlaneCount, RegularIndexStrides)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
  cloud->resize(257);
  for (std::size_t i = 0; i < cloud->size(); ++i)
    (*cloud)[i] = pcl::PointXYZI(0, 0, i % 5 < 2 ? 0.125f : 0.5f, 99);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  Model<pcl::PointXYZI> model(cloud);
  const std::pair<int,int> sequences[] = {{3,1},{1,2},{2,3},{200,-2},{80,-1},{0,0},{3,0}};
  for (const auto& [first,step] : sequences) {
    SCOPED_TRACE(::testing::Message() << "first=" << first << " step=" << step);
    for (const int n : {1,17,65}) {
      pcl::Indices indices(n);
      for (int j=0;j<n;++j)
        indices[j] = static_cast<pcl::index_t>(first+j*step);
      for (const bool mixed : {false,true}) {
        if (mixed && n>3) indices[2] = 0;
        std::size_t expected = 0;
        for (auto index : indices) expected += index % 5 < 2;
        model.setIndices(indices);
        check_count(model,plane,.25,expected);
#ifdef __RVV10__
        if constexpr (sizeof(pcl::index_t) == sizeof(std::uint32_t)) {
          using Layout = pcl::rvv::RVVXYZFloatFields<pcl::PointXYZI>;
          const std::size_t start = n / 2;
          EXPECT_EQ(model.countWithinDistanceStandard(plane,.25,start),
                    model.template countWithinDistanceRVV<Layout>(plane,.25,start));
        }
#endif
      }
    }
  }
}
