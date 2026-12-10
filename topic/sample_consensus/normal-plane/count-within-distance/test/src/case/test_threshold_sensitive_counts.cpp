// 用两组阈值核对逐点判定及有重复索引时的总计数。
// 从主题 Make 入口筛选 NormalPlaneCount.ThresholdSensitiveCounts。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_threshold_sensitive_counts.cpp.md。
#include "normal_plane_model.hpp"

#include <gtest/gtest.h>

#include <array>
#include <iomanip>
#include <iostream>
#include <sstream>

TEST(NormalPlaneCount, ThresholdSensitiveCounts)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->resize(7, pcl::PointXYZ(0.0f, 0.0f, 0.125f));
  normals->resize(7, pcl::Normal(0.0f, 0.0f, 1.0f, 0.0f));
  (*normals)[1] = pcl::Normal(0.6f, 0.0f, 0.8f, 0.0f);
  (*normals)[4] = pcl::Normal(1.0f, 0.0f, 0.0f, 0.0f);
  (*points)[6].z = 3.0f;

  const pcl::Indices indices{6, 1, 4, 2, 4};
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  normal_plane_test::NormalPlaneModel<> model(points, indices);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);

  // z=0.125 时，距离是 0.0625 加一半锐角。两个阈值分别落在
  // acos(0) 和 acos(0.8f) 的普通结果与 RVV 近似结果之间。
  struct ThresholdCase {
    double threshold;
    std::array<std::size_t, 5> standard;
    std::array<std::size_t, 5> rvv;
    std::size_t standard_total;
    std::size_t rvv_total;
  };
  const ThresholdCase cases[] = {
      {0.847898, {0, 1, 0, 1, 0}, {0, 1, 1, 1, 1}, 2, 4},
      {0.3842506, {0, 1, 0, 1, 0}, {0, 0, 0, 1, 0}, 2, 1},
  };
  for (const auto& entry : cases) {
    SCOPED_TRACE(entry.threshold);
    std::ostringstream evidence;
    evidence << std::setprecision(17) << "threshold=" << entry.threshold;
    for (std::size_t lane = 0; lane < indices.size(); ++lane) {
      SCOPED_TRACE(indices[lane]);
      model.setIndices(pcl::Indices{indices[lane]});
      const auto standard = model.countWithinDistanceStandard(plane, entry.threshold);
      const auto dispatched = model.countWithinDistance(plane, entry.threshold);
      EXPECT_EQ(entry.standard[lane], standard);
      EXPECT_EQ(normal_plane_test::explicit_rvv ? entry.rvv[lane] : entry.standard[lane], dispatched);
      evidence << " index=" << indices[lane] << ':' << standard << '/' << dispatched;
    }
    model.setIndices(indices);
    const auto standard = model.countWithinDistanceStandard(plane, entry.threshold);
    const auto dispatched = model.countWithinDistance(plane, entry.threshold);
    EXPECT_EQ(entry.standard_total, standard);
    EXPECT_EQ(normal_plane_test::explicit_rvv ? entry.rvv_total : entry.standard_total, dispatched);
    std::cout << evidence.str() << " totals=" << standard << '/' << dispatched << '\n';
  }
}
