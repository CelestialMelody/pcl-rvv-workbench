// 从 make verify 读取 PCL 的 bun0.pcd 并验证整云旋转与平移。
// 说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/src/case/test_scan.cpp.md。
#include "transform_cloud.hpp"

#include <pcl/io/pcd_io.h>

#include <cstdlib>
#include <limits>

TEST(TransformPointCloud, BunnyScan)
{
  const char* path = std::getenv("PCL_TRANSFORM_SCAN");
  ASSERT_NE(path, nullptr);
  const Eigen::Affine3f transform = pcl::getTransformation(0.25f, -1.5f, 3.0f, 0.31f, -0.17f, 0.09f);
  const Eigen::Matrix4d reference = transform.matrix().cast<double>();
  pcl::PointCloud<pcl::PointXYZ> input, output;
  ASSERT_EQ(pcl::io::loadPCDFile(path, input), 0);
  ASSERT_TRUE(input.is_dense);
  ASSERT_EQ(input.size(), 397u);
  pcl::transformPointCloud(input, output, transform.matrix());

  transform_test::expect_metadata(input, output);
  ASSERT_EQ(output.size(), input.size());
  for (std::size_t i = 0; i < input.size(); ++i) {
    SCOPED_TRACE(i);
    const Eigen::Vector4d point(input[i].x, input[i].y, input[i].z, 1.0);
    // 双精度计算参照值。每个容差随这一行乘积与平移的绝对值之和缩放。
    for (Eigen::Index axis = 0; axis < 3; ++axis) {
      const auto terms = reference.row(axis).transpose().cwiseProduct(point);
      const double tolerance = 4 * std::numeric_limits<float>::epsilon() * terms.cwiseAbs().sum();
      EXPECT_NEAR(output[i].data[axis], terms.sum(), tolerance);
    }
  }
}
