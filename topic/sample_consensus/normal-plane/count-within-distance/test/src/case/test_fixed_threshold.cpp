// 从 PCL 原生测试驱动读取点和法线，检查固定阈值下的公开计数。
// 运行方式见 doc/test-command.md 的 NormalPlaneCount.FixedThreshold。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_fixed_threshold.cpp.md。
#include "normal_plane_model.hpp"

#include <gtest/gtest.h>

extern pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_;
extern pcl::PointCloud<pcl::Normal>::Ptr normals_;

TEST(NormalPlaneCount, FixedThreshold)
{
  ASSERT_EQ(3283u, cloud_->size());
  ASSERT_EQ(cloud_->size(), normals_->size());
  normal_plane_test::NormalPlaneModel<> model(cloud_);
  model.setInputNormals(normals_);
  model.setNormalDistanceWeight(0.1);
  const Eigen::Vector4f raw(-0.8964f, -0.5868f, -1.208f, 1.0f);
  const Eigen::Vector4f unit = raw / raw.head<3>().norm();

  // 固定目标 Release 中点 106 的残差。随当前构建重算阈值会掩盖舍入变化。
  constexpr double threshold = 0.06682077746737787;
  EXPECT_EQ(2267u, model.countWithinDistance(unit, threshold));
  model.setIndices(pcl::Indices{106});
  EXPECT_EQ(0u, model.countWithinDistance(unit, threshold));
}
