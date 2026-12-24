// 文件说明：doc/mirror/topic/features/fpfh/test/src/case/test_weighted_bins.cpp.md
// 用可手算的错序行和零距离邻居核对 33 个输出箱。make verify TOPIC=features/fpfh。
#include "weighting.hpp"

#include <gtest/gtest.h>

TEST(FPFHWeighting, MapsWeightedRowsIntoThreeSegments)
{
  Eigen::MatrixXf first = Eigen::MatrixXf::Zero(12, 11);
  Eigen::MatrixXf second = first;
  Eigen::MatrixXf third = first;
  first(4, 0) = 10;
  first(4, 5) = 20;
  first(4, 10) = 30;
  first(9, 0) = 8;
  first(9, 5) = 12;
  first(9, 10) = 20;
  second(4, 1) = 12;
  second(9, 9) = 8;
  // 零距离行在三段都留有诱饵，误用该行会改变箱值及第三段的和。
  first.row(1).setConstant(5);
  second.row(1).setConstant(7);
  third.row(1).setConstant(9);

  const pcl::Indices rows = {9, 1, 4};
  const std::vector<float> distances = {4.0f, 0.0f, 2.0f};
  Eigen::VectorXf expected = Eigen::VectorXf::Zero(33);
  expected[0] = 17.5f;
  expected[5] = 32.5f;
  expected[10] = 50.0f;
  expected[12] = 75.0f;
  expected[20] = 25.0f;

  fpfh::Estimator estimator;
  Eigen::VectorXf output = Eigen::VectorXf::Constant(1, -7.0f);
  estimator.weightPointSPFHSignature(first, second, third, rows, distances, output);
  ASSERT_EQ(output.size(), expected.size());
  for (Eigen::Index bin = 0; bin < expected.size(); ++bin)
    EXPECT_NEAR(output[bin], expected[bin], 2e-4f) << "bin=" << bin;
}
