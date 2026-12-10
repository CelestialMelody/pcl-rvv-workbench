// 核对普通求角和直接 RVV 求角对非单位点法线的判定差异。
// 从主题 Make 入口筛选 NormalPlaneSelect.NonUnitNormalDifference。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_non_unit_normal.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

TEST(NormalPlaneSelect, NonUnitNormalDifference)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0, 0, 0));
  normals->push_back(pcl::Normal(3, 0, 4, 0));
  normal_plane_select_test::Model<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);
  pcl::Indices inliers;
  model.selectWithinDistance(Eigen::Vector4f(0, 0, 1, 0), 0.1, inliers);

  // 普通公式把法线变为 (0.6,0,0.8)，残差约 0.322。
  // 直接 RVV 用原分量，截断点积 4 得到零夹角和零残差。
  const auto expected = normal_plane_select_test::direct_input_formula ? pcl::Indices{0} : pcl::Indices{};
  EXPECT_EQ(expected, inliers);
  ASSERT_EQ(expected.size(), model.error_sqr_dists_.size());
  if constexpr (normal_plane_select_test::direct_input_formula)
    EXPECT_EQ(0.0, model.error_sqr_dists_[0]);
}
