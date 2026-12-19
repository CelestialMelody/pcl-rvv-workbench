// 文件说明：doc/mirror/topic/features/fpfh/test/src/case/test_empty_neighbors.cpp.md
// 用已分配的输出核对空邻域和全零距离的重置。make verify TOPIC=features/fpfh。
#include "estimator.hpp"

#include <gtest/gtest.h>

TEST(FPFHWeighting, ClearsOutputWithoutContributingNeighbors)
{
  const Eigen::MatrixXf histogram = Eigen::MatrixXf::Ones(3, 11);
  fpfh::Estimator estimator;
  Eigen::VectorXf output = Eigen::VectorXf::Constant(2, -7.0f);
  estimator.weightPointSPFHSignature(histogram, histogram, histogram, {}, {}, output);
  ASSERT_EQ(output.size(), 33);
  EXPECT_TRUE(output.isZero(0.0f));

  output.setConstant(-7.0f);
  estimator.weightPointSPFHSignature(
      histogram, histogram, histogram, {2, 0}, {0.0f, -0.0f}, output);
  ASSERT_EQ(output.size(), 33);
  EXPECT_TRUE(output.isZero(0.0f));
}
