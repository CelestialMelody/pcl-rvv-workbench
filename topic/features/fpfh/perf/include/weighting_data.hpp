// 文件说明：doc/mirror/topic/features/fpfh/perf/include/weighting_data.hpp.md
// 为给定邻居数生成列主序 SPFH 矩阵和独立参考结果，由 bench_weighted_spfh 使用。
// 输入为 1..4096 个邻居及三段箱数，输出为参考值与待核对的生产输入。
#pragma once

#include "weighting_reference.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>

namespace fpfh {
inline constexpr BinCounts default_bins = {11, 11, 11};
inline constexpr int max_neighbors = 4096;
inline constexpr double bin_tolerance = 2e-4;

enum class RowOrder { reverse_odd, sequential, scattered };

struct WeightingData {
  Histograms histograms;
  pcl::Indices rows;
  std::vector<float> distances;

  explicit WeightingData(int neighbors,
                         BinCounts bins = default_bins,
                         RowOrder order = RowOrder::reverse_odd)
  : rows(neighbors), distances(neighbors)
  {
    const int row_count = 2 * neighbors;
    pcl::Indices physical_rows(row_count);
    std::iota(physical_rows.begin(), physical_rows.end(), 0);
    if (order == RowOrder::scattered) {
      std::mt19937 random(42);
      std::shuffle(physical_rows.begin(), physical_rows.end(), random);
    }
    for (std::size_t segment = 0; segment < histograms.size(); ++segment) {
      const int seed = 2 * static_cast<int>(segment) + 1;
      auto& histogram = histograms[segment];
      histogram.resize(row_count, bins[segment]);
      for (int bin = 0; bin < bins[segment]; ++bin)
        for (int row = 0; row < row_count; ++row)
          histogram(physical_rows[row], bin) =
              0.125f * static_cast<float>(1 + (row + seed) * (bin + seed + 1) % 31);
    }
    // 顺序与分散读取使用同样的逻辑箱值及距离序列，只置换物理行。
    // reverse_odd 保留此前默认基准的倒序奇数行。
    for (int i = 0; i < neighbors; ++i) {
      rows[i] = order == RowOrder::reverse_odd ? row_count - 1 - 2 * i : physical_rows[i];
      distances[i] = i == 0 ? 0.0f : 0.25f + 0.03125f * static_cast<float>(i);
    }
  }

  Eigen::VectorXd reference() const
  {
    Eigen::VectorXd expected = Eigen::VectorXd::Zero(
        histograms[0].cols() + histograms[1].cols() + histograms[2].cols());
    Eigen::Index offset = 0;
    for (const auto& histogram : histograms) {
      auto values = expected.segment(offset, histogram.cols());
      // 以箱为外层，直接做 double 除法，再从完整的参考箱值算段和。
      for (Eigen::Index bin = 0; bin < histogram.cols(); ++bin)
        for (std::size_t i = 0; i < rows.size(); ++i)
          if (distances[i] != 0.0f)
            values[bin] += static_cast<double>(histogram(rows[i], bin)) / distances[i];
      const double sum = values.sum();
      if (sum != 0.0)
        values *= 100.0 / sum;
      offset += histogram.cols();
    }
    return expected;
  }
};

struct BinError {
  double maximum = 0.0;
  Eigen::Index bin = 0;
};

template <typename Reference>
BinError
checked_error(const Eigen::VectorXf& actual, const Reference& expected, double tolerance)
{
  if (actual.size() != expected.size())
    throw std::runtime_error("unexpected FPFH output length");
  BinError maximum;
  for (Eigen::Index bin = 0; bin < actual.size(); ++bin) {
    const double error = std::abs(static_cast<double>(actual[bin]) - expected[bin]);
    if (!std::isfinite(error) || error > tolerance)
      throw std::runtime_error("FPFH output differs at bin " + std::to_string(bin) +
                               " (error=" + std::to_string(error) + ")");
    if (error > maximum.maximum)
      maximum = {error, bin};
  }
  return maximum;
}
} // namespace fpfh
