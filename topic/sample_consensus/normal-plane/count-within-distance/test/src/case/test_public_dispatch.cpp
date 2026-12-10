// 核对公开入口的守卫、布局回退和阈值舍入。
// 从主题 Make 入口筛选 NormalPlaneCount 下的对应单项。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_public_dispatch.cpp.md。
#include "normal_plane_model.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

struct NormalWithDoubleCurvature {
  PCL_ADD_NORMAL4D;
  double curvature;
};

POINT_CLOUD_REGISTER_POINT_STRUCT(NormalWithDoubleCurvature,
                                  (float, normal_x, normal_x)
                                  (float, normal_y, normal_y)
                                  (float, normal_z, normal_z)
                                  (double, curvature, curvature))

TEST(NormalPlaneCount, IncompatibleNormalLayout)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<NormalWithDoubleCurvature>>();
  points->push_back(pcl::PointXYZ(0.0f, 0.0f, 0.125f));
  NormalWithDoubleCurvature normal{};
  normal.normal_x = 1.0f;
  normals->push_back(normal);
  normal_plane_test::NormalPlaneModel<pcl::PointXYZ, NormalWithDoubleCurvature> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);

  // 与临界点用例中的点 4 相同。double 曲率使公开入口走普通计数，得到 0。
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  EXPECT_EQ(0u, model.countWithinDistanceStandard(plane, 0.847898));
  EXPECT_EQ(0u, model.countWithinDistance(plane, 0.847898));
  EXPECT_EQ(1u, model.countWithinDistance(plane, 0.9));
}

TEST(NormalPlaneCount, PublicGuards)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0.0f, 0.0f, 0.0f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, 1.0f, 0.0f));
  normal_plane_test::NormalPlaneModel<> model(points);
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  EXPECT_EQ(0u, model.countWithinDistance(plane, 0.5));
  model.setInputNormals(normals);
  EXPECT_EQ(0u, model.countWithinDistance(Eigen::Vector3f(0.0f, 0.0f, 1.0f), 0.5));
  EXPECT_EQ(1u, model.countWithinDistance(plane, 0.5));
  model.setModelConstraints([](const Eigen::VectorXf&) { return false; });
  EXPECT_EQ(0u, model.countWithinDistance(plane, 0.5));
}

TEST(NormalPlaneCount, StrictThresholdRounding)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0.0f, 0.0f, 0.125f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, 1.0f, 0.0f));
  normal_plane_test::NormalPlaneModel<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.0);
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  constexpr double distance = 0.125;
  const double thresholds[] = {
      std::nextafter(distance, 0.0),
      distance,
      std::nextafter(distance, std::numeric_limits<double>::infinity()),
      std::nextafter(0.125f, std::numeric_limits<float>::infinity()),
  };
  const std::size_t ordinary[] = {0, 0, 1, 1};
  const std::size_t rvv[] = {0, 0, 0, 1};
  for (std::size_t i = 0; i < 4; ++i) {
    SCOPED_TRACE(i);
    EXPECT_EQ(ordinary[i], model.countWithinDistanceStandard(plane, thresholds[i]));
    EXPECT_EQ(normal_plane_test::explicit_rvv ? rvv[i] : ordinary[i],
              model.countWithinDistance(plane, thresholds[i]));
  }

  // 平面方向为 (0.6, 0, 0.8)。d 抵消舍入后的乘积，融合乘加保留约 1.19e-8。
  (*points)[0] = pcl::PointXYZ(0x1.000002p0f, 0.0f, 0.0f);
  const Eigen::Vector4f nearly_cancelled(0.6f, 0.0f, 0.8f, -0x1.333336p-1f);
  EXPECT_EQ(1u, model.countWithinDistanceStandard(nearly_cancelled, 0x1p-27));
  EXPECT_EQ(normal_plane_test::explicit_rvv ? 0u : 1u,
            model.countWithinDistance(nearly_cancelled, 0x1p-27));
}
