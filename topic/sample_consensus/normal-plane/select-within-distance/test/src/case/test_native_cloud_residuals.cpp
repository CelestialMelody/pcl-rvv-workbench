// 用原生 PCD 核对公开选点序列、阈值紧邻项与保留残差。运行方式见本主题 doc/test-command.md。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_native_cloud_residuals.cpp.md。
#include "select_model.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>

// 由 PCL test_sample_consensus_plane_models.cpp 的 main 从同一 PCD 装入两份点云。
extern pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_;
extern pcl::PointCloud<pcl::Normal>::Ptr normals_;

TEST(NormalPlaneSelect, NativeCloudResiduals)
{
  ASSERT_EQ(3283u, cloud_->size());
  ASSERT_EQ(cloud_->size(), normals_->size());
  normal_plane_select_test::Model<> model(cloud_);
  model.setInputNormals(normals_);
  const Eigen::Vector4f raw(-0.8964f, -0.5868f, -1.208f, 1.0f);
  const Eigen::Vector4f unit = raw / raw.head<3>().norm();
  constexpr double nominal_threshold = 0.03;
  for (const double weight : {0.01, 0.1}) {
    SCOPED_TRACE(weight);
    model.setNormalDistanceWeight(weight);
    std::vector<double> reference;
    model.getDistancesToModel(unit, reference);
    ASSERT_EQ(cloud_->size(), reference.size());
    // 固定目标 Release 中点 106 的残差，避免阈值和本次计算结果一起移动。
    if (weight == 0.1) {
      constexpr double threshold = 0.06682077746737787;
      pcl::Indices expected, actual;
      for (std::size_t i = 0; i < reference.size(); ++i)
        if (reference[i] < threshold)
          expected.push_back(static_cast<pcl::index_t>(i));
      model.selectWithinDistance(unit, threshold, actual);
      EXPECT_EQ(2267u, actual.size());
      EXPECT_FALSE(std::binary_search(actual.begin(), actual.end(), 106));
      EXPECT_EQ(expected, actual);
    }

    // 再围绕当前残差构造相邻的两个 double，检查严格小于的边界。
    const double thresholds[] = {nominal_threshold, reference[106],
        std::nextafter(reference[106], std::numeric_limits<double>::infinity())};
    for (const double threshold : thresholds) {
      SCOPED_TRACE(threshold);
      pcl::Indices expected, actual;
      for (std::size_t i = 0; i < reference.size(); ++i)
        if (reference[i] < threshold)
          expected.push_back(static_cast<pcl::index_t>(i));

      model.selectWithinDistance(unit, threshold, actual);
      ASSERT_TRUE(std::is_sorted(actual.begin(), actual.end()));
      ASSERT_EQ(actual.end(), std::adjacent_find(actual.begin(), actual.end()));
      ASSERT_EQ(actual.size(), model.error_sqr_dists_.size());

      pcl::Indices extra, missing;
      std::set_difference(actual.begin(), actual.end(), expected.begin(), expected.end(),
                          std::back_inserter(extra));
      std::set_difference(expected.begin(), expected.end(), actual.begin(), actual.end(),
                          std::back_inserter(missing));
      const auto allowed = normal_plane_select_test::direct_threshold && threshold != nominal_threshold
          ? 1u : 0u;
      EXPECT_LE(extra.size() + missing.size(), allowed);
      double max_ref_gap = 0.0;
      for (const auto* changed : {&extra, &missing}) {
        for (const auto index : *changed) {
          ASSERT_EQ(index, 106);
          const double gap = std::abs(reference[index] - threshold);
          ASSERT_LE(gap, normal_plane_select_test::residual_tolerance) << "index " << index;
          max_ref_gap = (std::max)(max_ref_gap, gap);
        }
      }

      double max_error = 0.0;
      for (std::size_t j = 0; j < actual.size(); ++j) {
        ASSERT_GE(actual[j], 0);
        ASSERT_LT(static_cast<std::size_t>(actual[j]), reference.size());
        const double error = std::abs(reference[actual[j]] - model.error_sqr_dists_[j]);
        ASSERT_LE(error, normal_plane_select_test::residual_tolerance) << "index " << actual[j];
        max_error = (std::max)(max_error, error);
      }
      std::cout << std::setprecision(17) << "weight=" << weight << " threshold=" << threshold
                << " ordinary=" << expected.size() << " selected=" << actual.size()
                << " extra=" << extra.size() << " missing=" << missing.size()
                << " max_ref_gap=" << max_ref_gap << " max_abs_residual_error=" << max_error << '\n';
    }
  }
}
