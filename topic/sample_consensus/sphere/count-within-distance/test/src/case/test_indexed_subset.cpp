// 从 make verify 运行。检查闭区间、两种索引次序、重复索引和短尾。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/test/src/case/test_indexed_subset.cpp.md。
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

namespace {

template <typename PointT>
void
check_indexed_subset()
{
  constexpr pcl::index_t chosen_points = 33;
  auto cloud = pcl::make_shared<pcl::PointCloud<PointT>>();
  cloud->resize(chosen_points * 2 + 1);
  const Eigen::Vector3f center(1, -2, 0.5f);
  const Eigen::Vector3f offsets[] = {{1.75f, 0, 0}, {0, 2.25f, 0}, {0, 0, 1.5f}, {0, 0, 2.5f}};
  // 未被索引选中的奇数位置全是内点，可识别错误的连续读取。
  for (auto& point : *cloud)
    point.getVector3fMap() = center + Eigen::Vector3f(2, 0, 0);

  pcl::Indices ordered, permuted;
  for (pcl::index_t i = 0; i < chosen_points; ++i) {
    (*cloud)[2 * i].getVector3fMap() = center + offsets[i % 4];
    ordered.push_back(2 * i);
    permuted.push_back(2 * ((5 * i) % chosen_points));
  }

  const Eigen::Vector4f coefficients(1, -2, 0.5f, 2);
  pcl::SampleConsensusModelSphere<PointT> model(cloud, ordered);
  EXPECT_EQ(17u, model.countWithinDistance(coefficients, 0.25));
  // 只有最后一个点在内界上。跨过 m1 和 m2 的批长时，漏读尾项会返回 0。
  for (int n : {7, 8, 9, 15, 16, 17}) {
    pcl::Indices tail(n, 4);
    tail.back() = 0;
    model.setIndices(tail);
    EXPECT_EQ(1u, model.countWithinDistance(coefficients, 0.25)) << n;
  }
  model.setIndices(permuted);
  EXPECT_EQ(17u, model.countWithinDistance(coefficients, 0.25));
  permuted.push_back(0);
  model.setIndices(permuted);
  EXPECT_EQ(18u, model.countWithinDistance(coefficients, 0.25));
}

} // namespace

TEST(SphereCount, IndexedSubsetAndTail)
{
  check_indexed_subset<pcl::PointXYZ>();
  check_indexed_subset<pcl::PointXYZI>();
}
