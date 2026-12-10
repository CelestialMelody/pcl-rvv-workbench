// 隔离 double 阈值窄化导致的选点差异。运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_double_threshold.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

TEST(NormalPlaneSelect, StrictThresholdRounding)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0, 0, 0.125f));
  normals->push_back(pcl::Normal(0, 0, 1, 0));
  normal_plane_select_test::Model<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.0);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  constexpr double distance = 0.125;
  const double thresholds[] = {std::nextafter(distance, 0.0), distance,
      std::nextafter(distance, std::numeric_limits<double>::infinity()),
      std::nextafter(0.125f, std::numeric_limits<float>::infinity())};
  const bool ordinary[] = {false, false, true, true};
  const bool rvv[] = {false, false, false, true};
  const auto& expected = normal_plane_select_test::direct_threshold ? rvv : ordinary;
  pcl::Indices inliers;
  for (std::size_t i = 0; i < 4; ++i) {
    SCOPED_TRACE(i);
    SCOPED_TRACE(thresholds[i]);
    model.selectWithinDistance(plane, thresholds[i], inliers);
    EXPECT_EQ(expected[i] ? pcl::Indices{0} : pcl::Indices{}, inliers);
    EXPECT_EQ(expected[i] ? std::vector<double>{distance} : std::vector<double>{},
              model.error_sqr_dists_);
  }
}
