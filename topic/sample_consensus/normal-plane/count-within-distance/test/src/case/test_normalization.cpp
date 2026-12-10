// 核对已经单位化的点和平面方向，记录非单位点法线的路径差异。
// 从主题 Make 入口筛选 NormalPlaneCount.UsesUnitDirections 或 NonUnitNormalDifference。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_normalization.cpp.md。
#include "normal_plane_model.hpp"

#include <gtest/gtest.h>

TEST(NormalPlaneCount, UsesUnitDirections)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->resize(2, pcl::PointXYZ(0.0f, 0.0f, 0.1875f));
  normals->push_back(pcl::Normal(0.6f, 0.0f, 0.8f, 0.0f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, -1.0f, 0.0f));
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, -0.125f);
  normal_plane_test::NormalPlaneModel<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);

  // 两点几何距离均为 0.0625，加权后倾斜方向约 0.353，反平行方向为 0.03125。
  const std::size_t expected[] = {0, 1};
  for (const pcl::index_t index : {0, 1}) {
    SCOPED_TRACE(index);
    model.setIndices(pcl::Indices{index});
    EXPECT_EQ(expected[index], model.countWithinDistanceStandard(plane, 0.1));
    EXPECT_EQ(expected[index], model.countWithinDistance(plane, 0.1));
  }
}

TEST(NormalPlaneCount, NonUnitNormalDifference)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0.0f, 0.0f, 0.0f));
  normals->push_back(pcl::Normal(3.0f, 0.0f, 4.0f, 0.0f));
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  normal_plane_test::NormalPlaneModel<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);

  // 非单位输入只用来区分两条路径。普通点积为 0.8，原分量点积为 4。
  EXPECT_EQ(0u, model.countWithinDistanceStandard(plane, 0.1));
  EXPECT_EQ(normal_plane_test::explicit_rvv ? 1u : 0u,
            model.countWithinDistance(plane, 0.1));
}
