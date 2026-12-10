// 核对点法线字段有间隔时的逐字段读取，以及 double 曲率的普通回退。
// 运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_fallback_layout.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

struct NormalWithDoubleCurvature {
  PCL_ADD_NORMAL4D;
  double curvature;
};

POINT_CLOUD_REGISTER_POINT_STRUCT(NormalWithDoubleCurvature,
                                  (float, normal_x, normal_x)
                                  (float, normal_y, normal_y)
                                  (float, normal_z, normal_z)
                                  (double, curvature, curvature))

struct NormalWithGap {
  float normal_x, between, normal_y, normal_z, curvature;
};

POINT_CLOUD_REGISTER_POINT_STRUCT(NormalWithGap,
                                  (float, normal_x, normal_x)
                                  (float, normal_y, normal_y)
                                  (float, normal_z, normal_z)
                                  (float, curvature, curvature))

TEST(NormalPlaneSelect, FallbackLayout)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<NormalWithDoubleCurvature>>();
  points->push_back(pcl::PointXYZ(0, 0, 0.125f));
  NormalWithDoubleCurvature normal{};
  normal.normal_z = 1.0f;
  normal.curvature = 0.5 + 0x1p-35;
  normals->push_back(normal);
  normal_plane_select_test::Model<pcl::PointXYZ, NormalWithDoubleCurvature> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);
  pcl::Indices inliers;
  // 此低位在 float 中舍入掉，普通路径仍将它保存在双精度残差中。
  model.selectWithinDistance(Eigen::Vector4f(0, 0, 1, 0), 0.125, inliers);
  EXPECT_EQ((pcl::Indices{0}), inliers);
  EXPECT_EQ((std::vector<double>{0.09375 + 0x1p-39}), model.error_sqr_dists_);
}

TEST(NormalPlaneSelect, IndexedGappedNormals)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<NormalWithGap>>();
  points->push_back(pcl::PointXYZ(0, 0, 0));
  // 按三连续字段读取会把填充值读成 y，得到同为单位长度的另一条方向。
  normals->push_back(NormalWithGap{0.0f, 1.0f, 0.0f, 1.0f, 0.0f});
  normal_plane_select_test::Model<pcl::PointXYZ, NormalWithGap> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);
  pcl::Indices inliers;
  model.selectWithinDistance(Eigen::Vector4f(0, 0, 1, 0), 0.125, inliers);
  EXPECT_EQ(pcl::Indices{0}, inliers);
  EXPECT_EQ(std::vector<double>{0.0}, model.error_sqr_dists_);
}
