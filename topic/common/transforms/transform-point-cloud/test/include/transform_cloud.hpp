// 为整云变换用例提供精确可验算的组织点云、矩阵和输出检查。
// 从主题 Makefile 的测试驱动引用。说明见 doc/mirror/topic/common/transforms/transform-point-cloud/test/include/transform_cloud.hpp.md。
#pragma once

#include <pcl/test/gtest.h>
#include <pcl/point_types.h>
#include <pcl/common/transforms.h>

namespace transform_test {

inline pcl::PointCloud<pcl::PointXYZI>
make_cloud(pcl::uindex_t width, pcl::uindex_t height = 1)
{
  pcl::PointCloud<pcl::PointXYZI> cloud(width, height);
  for (std::size_t i = 0; i < cloud.size(); ++i) {
    const auto index = static_cast<float>(i);
    cloud[i] = pcl::PointXYZI(-2.0f + index / 8, 3.0f - index / 4,
                            0.5f + index / 2, 100.0f + index);
  }
  cloud.header.seq = 29;
  cloud.header.stamp = 129;
  cloud.header.frame_id = "camera";
  cloud.sensor_origin_ = Eigen::Vector4f(2.0f, -1.0f, 4.0f, 0.0f);
  cloud.sensor_orientation_ = Eigen::Quaternionf(0.0f, 0.0f, 0.0f, 1.0f);
  return cloud;
}

inline Eigen::Matrix4f
matrix()
{
  Eigen::Matrix4f transform;
  transform <<  0, 1, 0,  0.25f,
               -1, 0, 0, -1.5f,
                0, 0, 1,  3.0f,
                0, 0, 0,  1.0f;
  return transform;
}

template <typename PointT>
void
expect_xyz(const PointT& input, const PointT& output)
{
  // 绕 z 轴旋转负 90° 后平移。本组输入和输出可由二进制浮点精确表示。
  EXPECT_EQ(output.x, input.y + 0.25f);
  EXPECT_EQ(output.y, -input.x - 1.5f);
  EXPECT_EQ(output.z, input.z + 3.0f);
}

template <typename PointT>
void
expect_metadata(const pcl::PointCloud<PointT>& input, const pcl::PointCloud<PointT>& output)
{
  EXPECT_EQ(output.width, input.width);
  EXPECT_EQ(output.height, input.height);
  EXPECT_EQ(output.is_dense, input.is_dense);
  EXPECT_EQ(output.header.seq, input.header.seq);
  EXPECT_EQ(output.header.stamp, input.header.stamp);
  EXPECT_EQ(output.header.frame_id, input.header.frame_id);
  EXPECT_TRUE(output.sensor_origin_ == input.sensor_origin_);
  EXPECT_TRUE(output.sensor_orientation_.coeffs() == input.sensor_orientation_.coeffs());
}

} // namespace transform_test
