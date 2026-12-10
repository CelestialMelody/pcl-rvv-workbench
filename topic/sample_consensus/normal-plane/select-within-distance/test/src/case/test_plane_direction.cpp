// 使用浮点表示的单位方向验证 RVV 直接沿用调用方提供的平面系数。
// 运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_plane_direction.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <cmath>

TEST(NormalPlaneSelect, UsesSuppliedPlaneDirection)
{
  // (1,1,1) / sqrt(3) 的三个分量分别舍入成 float 后，长度平方略小于 1。
  constexpr float component = 0x1.279a74p-1f;
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0, 0, 0));
  normals->push_back(pcl::Normal(component, component, component, 0));
  normal_plane_select_test::Model<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.1);
  pcl::Indices inliers;
  model.selectWithinDistance(Eigen::Vector4f(component, component, component, 0), 0.001, inliers);
  ASSERT_EQ(pcl::Indices{0}, inliers);
  ASSERT_EQ(1u, model.error_sqr_dists_.size());
#if defined(__RVV10__)
  // 原分量的融合点积是 1 的前一个 float，对该点积取 acos 得到参考角。
  const double expected = 0.1 * std::acos(static_cast<double>(std::nextafter(1.0f, 0.0f)));
  EXPECT_NEAR(expected, model.error_sqr_dists_.front(), 1e-8);
#else
  EXPECT_DOUBLE_EQ(0.0, model.error_sqr_dists_.front());
#endif
}
