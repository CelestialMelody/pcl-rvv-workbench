// 为给定邻居数生成列主序 SPFH 矩阵和独立参考结果，由 bench_weighted_spfh 使用。
// 输入为 1..4096 个邻居，输出为三段 11 箱的参考值与待核对的生产输入。
#pragma once

#include "estimator.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <string>

namespace fpfh {
inline constexpr int bins = 11;
inline constexpr int max_neighbors = 4096;
inline constexpr double bin_tolerance = 2e-4;

struct WeightingData {
  std::array<Eigen::MatrixXf, 3> histograms;
  pcl::Indices rows;
  std::vector<float> distances;

  explicit WeightingData(int neighbors) : rows(neighbors), distances(neighbors)
  {
    const int row_count = 2 * neighbors;
    for (std::size_t segment = 0; segment < histograms.size(); ++segment) {
      const int seed = 2 * static_cast<int>(segment) + 1;
      auto& histogram = histograms[segment];
      histogram.resize(row_count, bins);
      for (int bin = 0; bin < bins; ++bin)
        for (int row = 0; row < row_count; ++row)
          histogram(row, bin) =
              0.125f * static_cast<float>(1 + (row + seed) * (bin + seed + 1) % 31);
    }
    // 倒序读取奇数行，中间隔着未使用的行。首邻居为零距离。
    for (int i = 0; i < neighbors; ++i) {
      rows[i] = row_count - 1 - 2 * i;
      distances[i] = i == 0 ? 0.0f : 0.25f + 0.03125f * static_cast<float>(i);
    }
  }

  Eigen::VectorXd reference() const
  {
    Eigen::VectorXd expected = Eigen::VectorXd::Zero(3 * bins);
    for (std::size_t segment = 0; segment < histograms.size(); ++segment) {
      auto values = expected.segment(segment * bins, bins);
      // 以箱为外层，直接做 double 除法，再从完整的参考箱值算段和。
      for (int bin = 0; bin < bins; ++bin)
        for (std::size_t i = 0; i < rows.size(); ++i)
          if (distances[i] != 0.0f)
            values[bin] += static_cast<double>(histograms[segment](rows[i], bin)) / distances[i];
      const double sum = values.sum();
      if (sum != 0.0)
        values *= 100.0 / sum;
    }
    return expected;
  }
};

inline double
checked_error(const Eigen::VectorXf& actual, const Eigen::VectorXd& expected)
{
  if (actual.size() != expected.size())
    throw std::runtime_error("unexpected FPFH output length");
  double maximum = 0.0;
  for (Eigen::Index bin = 0; bin < actual.size(); ++bin) {
    const double error = std::abs(actual[bin] - expected[bin]);
    if (!std::isfinite(error) || error > bin_tolerance)
      throw std::runtime_error("FPFH output differs at bin " + std::to_string(bin));
    maximum = std::max(maximum, error);
  }
  return maximum;
}
} // namespace fpfh
