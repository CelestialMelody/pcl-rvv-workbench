// 文件说明：doc/mirror/topic/features/fpfh/test/include/weighting.hpp.md
// 独立计算普通加权的浮点结果，供测试与性能输出核对。
// 从根目录 make verify 或 make perf-check TOPIC=features/fpfh 使用。
#pragma once

#include <pcl/features/fpfh.h>
#include <pcl/point_types.h>

#include <array>

namespace fpfh {
using Estimator =
    pcl::FPFHEstimation<pcl::PointNormal, pcl::PointNormal, pcl::FPFHSignature33>;
using Histograms = std::array<Eigen::MatrixXf, 3>;
using BinCounts = std::array<int, 3>;

inline constexpr double variable_bin_tolerance = 1e-5;

inline Eigen::VectorXf
standard_reference(const Histograms& histograms,
                   const pcl::Indices& rows,
                   const std::vector<float>& distances)
{
  Eigen::VectorXf result(histograms[0].cols() + histograms[1].cols() + histograms[2].cols());
  Eigen::Index offset = 0;
  for (const auto& histogram : histograms) {
    // 先物化每个 float 乘积，避免乘积与箱累加在参考计算中融合。
    Eigen::MatrixXf contributions = Eigen::MatrixXf::Zero(rows.size(), histogram.cols());
    for (std::size_t i = 0; i < rows.size(); ++i) {
      if (distances[i] != 0.0f) {
        const float weight = 1.0f / distances[i];
        for (Eigen::Index bin = 0; bin < histogram.cols(); ++bin)
          contributions(i, bin) = histogram(rows[i], bin) * weight;
      }
    }

    double sum = 0.0;
    for (std::size_t i = 0; i < rows.size(); ++i)
      for (Eigen::Index bin = 0; bin < histogram.cols(); ++bin)
        sum += contributions(i, bin);

    const double scale = sum == 0.0 ? sum : 100.0 / sum;
    // 箱累加与段和分别计算，保持各自的舍入顺序。
    for (Eigen::Index bin = 0; bin < histogram.cols(); ++bin) {
      float value = 0.0f;
      for (std::size_t i = 0; i < rows.size(); ++i)
        value += contributions(i, bin);
      result[offset + bin] = static_cast<float>(value * scale);
    }
    offset += histogram.cols();
  }
  return result;
}
} // namespace fpfh
