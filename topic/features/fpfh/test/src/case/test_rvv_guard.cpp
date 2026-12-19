// 文件说明：doc/mirror/topic/features/fpfh/test/src/case/test_rvv_guard.cpp.md
// 直接检查 RVV helper 拒绝不合格输入时保留输出。make verify TOPIC=features/fpfh。
#include <pcl/features/impl/fpfh.hpp>

#include <gtest/gtest.h>
#include <type_traits>

TEST(FPFHWeightingRVV, RejectsIneligibleInputBeforeWriting)
{
  const Eigen::MatrixXf valid = Eigen::MatrixXf::Ones(3, 11);
  const Eigen::MatrixXf wrong_bins = Eigen::MatrixXf::Ones(3, 10);
  const Eigen::MatrixXf wrong_rows = Eigen::MatrixXf::Ones(2, 11);
  const Eigen::VectorXf sentinel = Eigen::VectorXf::Constant(2, -7.0f);
  Eigen::VectorXf output = sentinel;
  const auto expect_decline = [&](const Eigen::MatrixXf& first,
                                  const pcl::Indices& rows,
                                  const std::vector<float>& distances) {
    EXPECT_FALSE(pcl::detail::weightFPFHSignature33RVV(
        first, valid, valid, rows, distances, output));
    ASSERT_EQ(output.size(), sentinel.size());
    EXPECT_TRUE(output == sentinel);
  };

  expect_decline(valid, {0, 2}, {1.0f});
  expect_decline(wrong_bins, {0}, {1.0f});
  const Eigen::MatrixXf twelve_bins = Eigen::MatrixXf::Ones(3, 12);
  EXPECT_FALSE(pcl::detail::weightFPFHSignature33RVV(
      wrong_bins, valid, twelve_bins, {0}, {1.0f}, output));
  ASSERT_EQ(output.size(), sentinel.size());
  EXPECT_TRUE(output == sentinel);
  expect_decline(wrong_rows, {0}, {1.0f});
  // 后一个邻居越界时，前一个有效邻居也不能改写输出。
  expect_decline(valid, {0, 3}, {1.0f, 1.0f});
  if constexpr (std::is_signed_v<pcl::index_t>)
    expect_decline(valid, {static_cast<pcl::index_t>(-1)}, {1.0f});
}
