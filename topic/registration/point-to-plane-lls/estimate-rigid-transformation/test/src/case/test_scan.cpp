// 从 PCL 原生扫描文件估计目标法线，再用同下标点对恢复已知平移。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_scan.cpp.md。
#include <pcl/features/normal_3d.h>
#include <pcl/io/pcd_io.h>
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

#include <cstdlib>
#include <iostream>

TEST(PointToPlaneLLS, EstimatesTranslationOnPclScan)
{
  const char* scan = std::getenv("PCL_LLS_SCAN");
  ASSERT_NE(scan, nullptr);
  auto source = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  ASSERT_EQ(pcl::io::loadPCDFile(scan, *source), 0);
  ASSERT_EQ(source->size(), 397u);

  pcl::PointCloud<pcl::PointNormal> target;
  pcl::NormalEstimation<pcl::PointXYZ, pcl::PointNormal> normals;
  normals.setInputCloud(source);
  normals.setKSearch(12);
  normals.compute(target);
  ASSERT_EQ(target.size(), source->size());
  const Eigen::Vector3f shift(1.0f / 256, -1.0f / 128, 1.0f / 64);
  for (std::size_t i = 0; i < target.size(); ++i) {
    ASSERT_TRUE(target[i].getNormalVector3fMap().allFinite()) << i;
    target[i].getVector3fMap() = (*source)[i].getVector3fMap() + shift;
  }

  pcl::registration::TransformationEstimationPointToPlaneLLS<pcl::PointXYZ, pcl::PointNormal>
      estimate;
  Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
  expected.topRightCorner<3, 1>() = shift;
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
  estimate.estimateRigidTransformation(*source, target, matrix);
  ASSERT_TRUE(matrix.allFinite());
  const float error = (matrix - expected).cwiseAbs().maxCoeff();
  EXPECT_LE(error, 1.0e-5f);
  std::cout << "scan_points=" << source->size() << " matrix_max_abs_error=" << error << '\n';
}
