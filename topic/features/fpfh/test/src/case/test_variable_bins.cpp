// 文件说明：doc/mirror/topic/features/fpfh/test/src/case/test_variable_bins.cpp.md
// 检查普通加权可处理但 RVV 助手拒绝的合法矩阵形状。
// 运行：make verify TOPIC=features/fpfh。
#include "weighting_reference.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <iomanip>
#include <iostream>

namespace {
fpfh::Histograms
make_histograms(fpfh::BinCounts bins, int rows)
{
  fpfh::Histograms histograms;
  for (std::size_t segment = 0; segment < histograms.size(); ++segment) {
    auto& histogram = histograms[segment];
    histogram.resize(rows, bins[segment]);
    for (Eigen::Index bin = 0; bin < histogram.cols(); ++bin)
      for (Eigen::Index row = 0; row < histogram.rows(); ++row)
        histogram(row, bin) = 0.125f * static_cast<float>(
            1 + ((row + 2 + segment) * (bin + 3 + segment)) % 31);
  }
  return histograms;
}

void
expect_weighting(const fpfh::Histograms& histograms,
                 const pcl::Indices& rows,
                 const std::vector<float>& distances)
{
  const auto expected = fpfh::standard_reference(histograms, rows, distances);
  fpfh::Estimator estimator;
  // 错误长度及非零旧值都应被覆盖。
  Eigen::VectorXf actual = Eigen::VectorXf::Constant(2, -7.0f);
  estimator.weightPointSPFHSignature(histograms[0], histograms[1], histograms[2],
                                     rows, distances, actual);
  ASSERT_EQ(actual.size(), expected.size());

  double maximum = 0.0;
  Eigen::Index worst_bin = 0;
  Eigen::Index offset = 0;
  for (std::size_t segment = 0; segment < histograms.size(); ++segment) {
    const Eigen::Index bins = histograms[segment].cols();
    for (Eigen::Index bin = 0; bin < bins; ++bin) {
      const auto pos = offset + bin;
      EXPECT_NEAR(actual[pos], expected[pos], fpfh::variable_bin_tolerance)
          << "segment=" << segment << " bin=" << bin;
      const double error = std::abs(static_cast<double>(actual[pos]) - expected[pos]);
      if (error > maximum) {
        maximum = error;
        worst_bin = pos;
      }
    }
    if (expected.segment(offset, bins).isZero(0.0f))
      EXPECT_TRUE(actual.segment(offset, bins).isZero(0.0f));
    offset += bins;
  }
  EXPECT_EQ(offset, actual.size());
  std::cout << std::setprecision(9) << "bins=" << histograms[0].cols() << '/'
            << histograms[1].cols() << '/' << histograms[2].cols()
            << " neighbors=" << rows.size() << " max_abs_standard_error=" << maximum
            << " bin=" << worst_bin << '\n';

  // 已有正确长度的非零向量也必须清零后重算。
  actual.setConstant(-7.0f);
  estimator.weightPointSPFHSignature(histograms[0], histograms[1], histograms[2],
                                     rows, distances, actual);
  ASSERT_EQ(actual.size(), expected.size());
  for (Eigen::Index bin = 0; bin < actual.size(); ++bin)
    EXPECT_NEAR(actual[bin], expected[bin], fpfh::variable_bin_tolerance) << bin;
}
} // namespace

TEST(FPFHWeighting, VariableBinsPreserveOrdinaryFallback)
{
  // 不同矩阵行数、零列对直接加权的普通循环可用。使用公共有效行避免非法下标。
  auto histograms = make_histograms({7, 5, 9}, 8);
  histograms[1].conservativeResize(5, 5);
  expect_weighting(histograms, {4, 0, 3, 4}, {1.0f, 0.0f, 0.7f, 0.3f});
  histograms[1].resize(8, 0);
  expect_weighting(histograms, {4, 0, 3, 4}, {1.0f, 0.0f, 0.7f, 0.3f});
}
