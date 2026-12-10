// 核对非有限法线、坐标、曲率和模型参数在各自路径中的判定。
// 从主题 Make 入口筛选 NormalPlaneCount 下的对应单项。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_nonfinite.cpp.md。
#include "normal_plane_model.hpp"

#include <pcl/common/common.h>
#if defined(__RVV10__)
#include <pcl/common/impl/rvv_math.hpp>
#endif
#if defined(__riscv_vector)
#include <riscv_vector.h>
#endif

#include <gtest/gtest.h>

#include <cmath>
#include <limits>

TEST(NormalPlaneCount, AcuteAngleRejectsNonFiniteDot)
{
  constexpr float nan = std::numeric_limits<float>::quiet_NaN();
  constexpr float inf = std::numeric_limits<float>::infinity();
#if defined(__RVV10__)
  // 非有限点积产生 NaN。有限点积略超出 1 时仍截为零角度。
  const auto vl = __riscv_vsetvl_e32m2(5);
  const float z[] = {nan, inf, -inf, 1.0f, std::nextafter(1.0f, inf)};
  const auto zero = __riscv_vfmv_v_f_f32m2(0.0f, vl);
  const auto one = __riscv_vfmv_v_f_f32m2(1.0f, vl);
  const auto angle = pcl::getAcuteAngle3DRVV_f32m2(
      zero, zero, __riscv_vle32_v_f32m2(z, vl), zero, zero, one, vl);
  float lanes[5]{};
  __riscv_vse32_v_f32m2(lanes, angle, vl);
  EXPECT_TRUE(std::isnan(lanes[0]));
  EXPECT_TRUE(std::isnan(lanes[1]));
  EXPECT_TRUE(std::isnan(lanes[2]));
  EXPECT_EQ(0.0f, lanes[3]);
  EXPECT_EQ(0.0f, lanes[4]);
#else
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  EXPECT_TRUE(std::isnan(pcl::getAngle3D(Eigen::Vector4f(nan, 0.0f, 1.0f, 0.0f), plane)));
  EXPECT_TRUE(std::isnan(pcl::getAngle3D(Eigen::Vector4f(0.0f, 0.0f, inf, 0.0f), plane)));
  EXPECT_TRUE(std::isnan(pcl::getAngle3D(Eigen::Vector4f(0.0f, 0.0f, -inf, 0.0f), plane)));
  EXPECT_EQ(0.0, pcl::getAngle3D(plane, plane));
#endif
}

TEST(NormalPlaneCount, NonFiniteNormals)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  constexpr float nan = std::numeric_limits<float>::quiet_NaN();
  constexpr float inf = std::numeric_limits<float>::infinity();
  normals->push_back(pcl::Normal(nan, 0.0f, 1.0f, 0.0f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, inf, 0.0f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, -inf, 0.0f));
  normals->push_back(pcl::Normal(-inf, 0.0f, 1.0f, 0.0f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, 1.0f, 0.0f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, -1.0f, 0.0f));
  normals->is_dense = false;
  points->resize(normals->size(), pcl::PointXYZ(0.0f, 0.0f, 0.0f));
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  normal_plane_test::NormalPlaneModel<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);

  // 正负无穷与平面平行时，原分量的点积为无穷。无效项应排除。
  const std::size_t expected[] = {0, 0, 0, 0, 1, 1};
  for (std::size_t i = 0; i < normals->size(); ++i) {
    SCOPED_TRACE(i);
    model.setIndices(pcl::Indices{static_cast<pcl::index_t>(i)});
    EXPECT_EQ(expected[i], model.countWithinDistanceStandard(plane, 0.1));
    EXPECT_EQ(expected[i], model.countWithinDistance(plane, 0.1));
  }
  model.setIndices(pcl::Indices{4, 2, 0, 3, 5, 1});
  EXPECT_EQ(2u, model.countWithinDistanceStandard(plane, 0.1));
  EXPECT_EQ(2u, model.countWithinDistance(plane, 0.1));
}

TEST(NormalPlaneCount, MixedNaNKeepsValidCounts)
{
  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
#if defined(__riscv_vector)
  const std::size_t lanes = __riscv_vsetvlmax_e32m2();
#else
  const std::size_t lanes = 16;
#endif
  for (const std::size_t size : {std::size_t{5}, 2 * lanes + 1, 8 * lanes + 1}) {
    SCOPED_TRACE(size);
    auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
    auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
    points->resize(size, pcl::PointXYZ(0.0f, 0.0f, 0.125f));
    normals->resize(size, pcl::Normal(1.0f, 0.0f, 0.0f, 0.0f));
    normals->back().normal_x = std::numeric_limits<float>::quiet_NaN();
    normals->is_dense = false;
    normal_plane_test::NormalPlaneModel<> model(points);
    model.setInputNormals(normals);
    model.setNormalDistanceWeight(0.5);

    // 正交点的普通距离约为 0.847898163，RVV 约为 0.847897828。
    // 最后一项由 NaN 排除。其余项在同段或前段均保留各模式的判定。
    EXPECT_EQ(0u, model.countWithinDistanceStandard(plane, 0.847898));
    EXPECT_EQ(normal_plane_test::explicit_rvv ? size - 1 : 0u,
              model.countWithinDistance(plane, 0.847898));
  }
}

TEST(NormalPlaneCount, NonFiniteCoordinatesAndCurvature)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  constexpr float nan = std::numeric_limits<float>::quiet_NaN();
  constexpr float inf = std::numeric_limits<float>::infinity();
  points->resize(7, pcl::PointXYZ(0.0f, 0.0f, 0.0f));
  (*points)[1].x = nan;
  (*points)[2].y = inf;
  (*points)[3].z = -inf;
  normals->resize(points->size(), pcl::Normal(0.0f, 0.0f, 1.0f, 0.0f));
  (*normals)[4].curvature = nan;
  (*normals)[5].curvature = inf;
  (*normals)[6].curvature = -inf;
  points->is_dense = normals->is_dense = false;

  const Eigen::Vector4f plane(0.0f, 0.0f, 1.0f, 0.0f);
  normal_plane_test::NormalPlaneModel<> model(points);
  model.setInputNormals(normals);
  model.setNormalDistanceWeight(0.5);
  for (std::size_t i = 0; i < points->size(); ++i) {
    SCOPED_TRACE(i);
    model.setIndices(pcl::Indices{static_cast<pcl::index_t>(i)});
    const auto expected = i == 0 ? 1u : 0u;
    EXPECT_EQ(expected, model.countWithinDistanceStandard(plane, 0.25));
    EXPECT_EQ(expected, model.countWithinDistance(plane, 0.25));
  }
  model.setIndices(pcl::Indices{4, 3, 0, 6, 2, 5, 1});
  EXPECT_EQ(1u, model.countWithinDistanceStandard(plane, 0.25));
  EXPECT_EQ(1u, model.countWithinDistance(plane, 0.25));
}

TEST(NormalPlaneCount, ExceptionalModelAndParameters)
{
  auto points = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  auto normals = pcl::make_shared<pcl::PointCloud<pcl::Normal>>();
  points->push_back(pcl::PointXYZ(0.0f, 0.0f, 0.125f));
  normals->push_back(pcl::Normal(0.0f, 0.0f, 1.0f, 0.0f));
  normal_plane_test::NormalPlaneModel<> model(points);
  model.setInputNormals(normals);

  const auto check = [&](const Eigen::Vector4f& plane, double threshold, double weight,
                         std::size_t expected) {
    SCOPED_TRACE(testing::Message() << "plane=" << plane.transpose() << " threshold=" << threshold
                                    << " weight=" << weight);
    model.setNormalDistanceWeight(weight);
    EXPECT_EQ(expected, model.countWithinDistanceStandard(plane, threshold));
    EXPECT_EQ(expected, model.countWithinDistance(plane, threshold));
  };
  constexpr float nan = std::numeric_limits<float>::quiet_NaN();
  constexpr float inf = std::numeric_limits<float>::infinity();
  const Eigen::Vector4f z_plane(0.0f, 0.0f, 1.0f, 0.0f);
  check(z_plane, inf, 0.5, 1);
  check(z_plane, -inf, 0.5, 0);
  check(z_plane, nan, 0.5, 0);
  check(z_plane, 0.9, nan, 0);
  check(Eigen::Vector4f(0.0f, 0.0f, 0.0f, 0.0f), 0.9, 0.5, 1);
  check(Eigen::Vector4f(0.0f, 0.0f, inf, 0.0f), 0.9, 0.5, 0);
  check(Eigen::Vector4f(0.0f, nan, 1.0f, 0.0f), 0.9, 0.5, 0);
  check(Eigen::Vector4f(0.0f, 0.0f, 1.0f, inf), 0.9, 0.5, 0);
}
