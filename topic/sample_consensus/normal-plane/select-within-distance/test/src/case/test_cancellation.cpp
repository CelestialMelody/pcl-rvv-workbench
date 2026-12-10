// 隔离点距融合乘加保留的差值。运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_cancellation.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

TEST(NormalPlaneSelect, PointDistanceRounding)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0x1.000002p0f, 0, 0));
  points->push_back(pcl::PointXYZ(0x1p20f, -0x1.8p19f, 0));
  points->push_back(pcl::PointXYZ(2, 0, 0));
  normals->resize(points->size(), pcl::Normal(0, 0, 1, 0));
  normal_plane_select_test::Model<> model(points, pcl::Indices{2, 0, 1});
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.0);
  pcl::Indices inliers;

  // 普通乘法先舍入再与 d 相消。融合乘加保留约 1.19e-8 的差值。
  model.selectWithinDistance(Eigen::Vector4f(0.6f, 0, 0.8f, -0x1.333336p-1f),
                             0x1p-27, inliers);
  constexpr bool direct = normal_plane_select_test::direct_threshold;
  const auto expected_residuals = direct ? std::vector<double>{} : std::vector<double>{0.0};
  EXPECT_EQ(direct ? pcl::Indices{} : pcl::Indices{0}, inliers);
  EXPECT_EQ(expected_residuals, model.error_sqr_dists_);

  // 放大坐标时，融合乘加在两个大乘积相消后保留 0.015625。
  model.selectWithinDistance(Eigen::Vector4f(0.6f, 0.8f, 0, 0), 0.001, inliers);
  EXPECT_EQ(direct ? pcl::Indices{} : pcl::Indices{1}, inliers);
  EXPECT_EQ(expected_residuals, model.error_sqr_dists_);
}
