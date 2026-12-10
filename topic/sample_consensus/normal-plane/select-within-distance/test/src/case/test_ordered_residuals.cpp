// 核对乱序输入和重复索引跨批次写出的内点与残差。运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_ordered_residuals.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <cmath>

TEST(NormalPlaneSelect, OrderedResidualsAcrossChunks)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>(64, 1);
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::PointNormal>>(64, 1);
  for (const auto index : {2, 17, 33, 48}) {
    auto& point = (*points)[index];
    point.x = 1.0f;
    point.y = -2.0f;
    point.z = 0.75f;
    (*normals)[index].normal_z = 1.0f;
  }
  // 平面 z=0.25。反向法线的锐角为零，正交法线的权重为 1/16。
  (*points)[17].z = 0.375f;
  (*normals)[17].normal_z = -1.0f;
  (*points)[33].z = 0.25f;
  (*normals)[33].normal_x = 1.0f;
  (*normals)[33].normal_z = 0.0f;
  (*normals)[33].curvature = 0.75f;

  pcl::Indices indices, expected;
  std::vector<double> residuals;
  const double angular_residual = std::acos(0.0) / 16.0;
  // 起始 16 项全部排除，后面的批次继续压缩，尾段仍有内点。
  for (int repeat = 0; repeat < 8; ++repeat)
    indices.insert(indices.end(), {2, 48});
  for (int repeat = 0; repeat < 9; ++repeat) {
    indices.insert(indices.end(), {48, 17, 2, 33});
    expected.insert(expected.end(), {17, 33});
    residuals.insert(residuals.end(), {0.09375, angular_residual});
  }
  indices.push_back(17);
  expected.push_back(17);
  residuals.push_back(0.09375);

  normal_plane_select_test::Model<pcl::PointXYZI, pcl::PointNormal> model(points, indices);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.25);
  pcl::Indices inliers{1};
  model.selectWithinDistance(Eigen::Vector4f(0, 0, 1, -0.25f), 0.2, inliers);
  EXPECT_EQ(expected, inliers);
  ASSERT_EQ(residuals.size(), model.error_sqr_dists_.size());
  for (std::size_t i = 0; i < residuals.size(); ++i)
    EXPECT_NEAR(residuals[i], model.error_sqr_dists_[i], normal_plane_select_test::residual_tolerance);
}
