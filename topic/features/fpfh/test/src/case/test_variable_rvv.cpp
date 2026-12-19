// 文件说明：doc/mirror/topic/features/fpfh/test/src/case/test_variable_rvv.cpp.md
// 直接核对变长 RVV 助手的接受与拒绝契约。
// 运行：make verify TOPIC=features/fpfh TOPIC_VERSION=v3 TEST_FILTER='FPFHWeightingRVV.*'。
#include "weighting_reference.hpp"

#include <pcl/features/impl/fpfh.hpp>

#include <gtest/gtest.h>
#include <limits>
#include <type_traits>

TEST(FPFHWeightingRVV, AcceptsVariableBins)
{
  const pcl::Indices rows = {6, 1, 2, 6};
  const std::vector<float> distances = {0.7f, 0.0f, 0.6f, 0.5f};
  const std::array<fpfh::BinCounts, 6> configurations = {
      fpfh::BinCounts{7, 5, 9}, {10, 11, 12}, {17, 33, 19}, {1, 1, 1}, {1, 1, 2}, {11, 11, 11}};
  for (const auto& bins : configurations) {
    fpfh::Histograms histograms;
    // 每段最后一箱突出，便于检出错误的 11/11/11 偏移。
    for (std::size_t segment = 0; segment < histograms.size(); ++segment) {
      auto& histogram = histograms[segment];
      histogram.setOnes(7, bins[segment]);
      histogram.col(histogram.cols() - 1).setConstant(4.0f);
    }
    const auto expected = fpfh::standard_reference(histograms, rows, distances);
    Eigen::VectorXf result = Eigen::VectorXf::Constant(2, -7.0f);
    ASSERT_TRUE(pcl::detail::weightFPFHSignatureVariableRVV(
        histograms[0], histograms[1], histograms[2], rows, distances, result));
    ASSERT_EQ(result.size(), bins[0] + bins[1] + bins[2]);
    for (Eigen::Index bin = 0; bin < result.size(); ++bin)
      EXPECT_NEAR(result[bin], expected[bin], fpfh::variable_bin_tolerance) << bin;
  }
}

TEST(FPFHWeightingRVV, VariableRejectsBeforeWriting)
{
  const Eigen::MatrixXf first = Eigen::MatrixXf::Ones(3, 7);
  const Eigen::MatrixXf second = Eigen::MatrixXf::Ones(3, 5);
  const Eigen::MatrixXf third = Eigen::MatrixXf::Ones(3, 9);
  const Eigen::VectorXf sentinel = Eigen::VectorXf::Constant(2, -7.0f);
  Eigen::VectorXf result = sentinel;
  const auto expect_decline = [&](const Eigen::MatrixXf& one,
                                  const pcl::Indices& rows,
                                  const std::vector<float>& distances) {
    EXPECT_FALSE(pcl::detail::weightFPFHSignatureVariableRVV(
        one, second, third, rows, distances, result));
    ASSERT_EQ(result.size(), sentinel.size());
    EXPECT_TRUE(result == sentinel);
  };
  expect_decline(first, {0, 2}, {1.0f});
  expect_decline(Eigen::MatrixXf::Ones(2, 7), {0}, {1.0f});
  expect_decline(Eigen::MatrixXf(3, 0), {0}, {1.0f});
  expect_decline(first, {0, 3}, {1.0f, 0.0f});
  expect_decline(first, {0, std::numeric_limits<pcl::index_t>::max()}, {1.0f, 1.0f});
  if constexpr (std::is_signed_v<pcl::index_t>)
    expect_decline(first, {0, static_cast<pcl::index_t>(-1)}, {1.0f, 1.0f});
}
