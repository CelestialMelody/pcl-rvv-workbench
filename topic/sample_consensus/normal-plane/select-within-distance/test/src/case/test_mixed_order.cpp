// 混合缩放法线、NaN 和临界点，核对稳定写回及两种阈值口径。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_mixed_order.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

TEST(NormalPlaneSelect, KeepsOrderWithMixedInputs)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>(20, 1);
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>(20, 1);
  for (std::size_t i = 0; i < points->size(); ++i) {
    (*points)[i] = pcl::PointXYZ(0, 0, 1);
    (*normals)[i] = pcl::Normal(1, 0, 0, 0.5f);
  }
  (*points)[0].z = 0.125f;
  (*points)[1].z = 0.5f;
  (*normals)[1].curvature = 1.0f;
  (*points)[2].z = 0.45f;
  (*normals)[2] = pcl::Normal(1, 0, 1, 0);
  (*points)[3].z = 0.0f;
  (*normals)[3].normal_x = std::numeric_limits<float>::quiet_NaN();
  (*points)[17].z = 0.25f;

  const auto threshold = std::nextafter(0.5, std::numeric_limits<double>::infinity());
  const Eigen::Vector4f plane(0, 0, 1, 0);
  normal_plane_select_test::Model<> model(points, pcl::Indices{0});
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.25);
  pcl::Indices inliers;
  model.selectWithinDistance(plane, threshold, inliers);
  ASSERT_EQ((pcl::Indices{0}), inliers);
  ASSERT_EQ(1u, model.error_sqr_dists_.size());
  const double regular_residual = model.error_sqr_dists_.front();

  // 点 1 在 RVV 阈值窄化后落选。点 2 的普通锐角为 π/4，直接使用原法线时为零。
  // 点 3 的法线无效。常规内点 0 重复出现在这些项前后，应保留原顺序及残差。
  model.setIndices(pcl::Indices{4, 0, 1, 0, 2, 3, 0, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17});
  model.selectWithinDistance(plane, threshold, inliers);
  constexpr bool direct = normal_plane_select_test::direct_threshold;
  pcl::Indices expected;
  if constexpr (normal_plane_select_test::direct_input_formula)
    expected = {0, 0, 2, 0, 17};
  else if constexpr (direct)
    expected = {0, 0, 0, 17};
  else
    expected = {0, 1, 0, 0, 17};
  ASSERT_EQ(expected, inliers);
  ASSERT_EQ(inliers.size(), model.error_sqr_dists_.size());
  for (std::size_t position = 0; position < inliers.size() - 1; ++position) {
    const auto index = inliers[position];
    if (index == 2)
      EXPECT_NEAR(0.3375, model.error_sqr_dists_[position], normal_plane_select_test::residual_tolerance);
    else
      EXPECT_EQ(index == 0 ? regular_residual : 0.5, model.error_sqr_dists_[position]);
  }
  EXPECT_NEAR(std::acos(0.0) * 0.125 + 0.25 * 0.875, model.error_sqr_dists_.back(),
              normal_plane_select_test::residual_tolerance);
}
