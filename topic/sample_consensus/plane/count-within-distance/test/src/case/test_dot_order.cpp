// make verify TEST_FILTER=PlaneCount.DotOrder 或 FusedBoundary。
// 用抵消和融合乘加反例检查计数判据。固定阈值不随候选残差变化。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/src/case/test_dot_order.cpp.md。
#include "plane_count_test.hpp"
#include <cmath>
#include <limits>
#include <random>
#include <numeric>
#include <algorithm>
#include <iostream>

using plane_count_test::Model;
using plane_count_test::check_count;

namespace {
// Independent scalar evaluation of the explicitly selected fused XYZ-first dot.
// std::fma specifies one rounding irrespective of the compiler FP-contract flag.
template <typename PointT>
float fused_distance(const Eigen::VectorXf& plane, const PointT& point)
{
  const float by = plane[1] * point.y;
  const float xy = std::fma(plane[0], point.x, by);
  const float xyz = std::fma(plane[2], point.z, xy);
  return std::abs(xyz + plane[3]);
}

template <typename PointT>
std::size_t fused_count(const pcl::PointCloud<PointT>& cloud, const pcl::Indices& indices,
                        const Eigen::VectorXf& plane, double threshold)
{
  return static_cast<std::size_t>(std::count_if(indices.begin(), indices.end(), [&](auto index) {
    return static_cast<double>(fused_distance(plane, cloud[index])) < threshold;
  }));
}

struct PrecisionObservations {
  std::size_t compared = 0, differing = 0;
  long double max_threshold_margin = 0;
  long double max_bound_fraction = 0;
};

// Only the test diagnoses differences. The production loop neither rechecks
// individual residuals nor chooses the ordinary computation by their magnitude.
template <typename PointT>
void check_rounding_difference(const Eigen::VectorXf& plane, const PointT& point,
                               double threshold, std::size_t ordinary,
                               std::size_t candidate, PrecisionObservations& observations)
{
  ++observations.compared;
  if (ordinary == candidate)
    return;
  ++observations.differing;
  const long double ax = static_cast<long double>(plane[0]) * point.x;
  const long double by = static_cast<long double>(plane[1]) * point.y;
  const long double cz = static_cast<long double>(plane[2]) * point.z;
  const long double d = plane[3];
  const long double exact = std::abs(ax + by + cz + d);
  const long double scale = std::abs(ax) + std::abs(by) + std::abs(cz) + std::abs(d);
  // Six single-precision operations at most; this conservative test bound
  // allows ordinary and fused evaluation orders and subnormal rounding.
  const long double tolerance = 8 * std::numeric_limits<float>::epsilon() * scale +
                                std::numeric_limits<float>::min();
  const long double margin = std::abs(exact - threshold);
  ASSERT_TRUE(std::isfinite(exact) && std::isfinite(threshold));
  EXPECT_LE(margin, tolerance) << "classification differs away from rounding boundary";
  observations.max_threshold_margin = std::max(observations.max_threshold_margin, margin);
  observations.max_bound_fraction = std::max(observations.max_bound_fraction, margin / tolerance);
}

template <typename PointT>
std::size_t check_fused_batch(const Model<PointT>& model, const pcl::PointCloud<PointT>& cloud,
                              const Eigen::VectorXf& plane, double threshold)
{
#ifdef __RVV10__
  const auto expected = fused_count(cloud, *model.getIndices(), plane, threshold);
#else
  const auto expected = model.countWithinDistanceStandard(plane, threshold);
#endif
  const auto actual = model.countWithinDistance(plane, threshold);
  EXPECT_EQ(expected, actual);
  return actual;
}
} // namespace

TEST(PlaneCount, DotOrder)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
  const Eigen::Vector4f plane(0.5f, 0.5f, std::sqrt(0.5f), 1);
  // 先加 d 再加 2^24 会丢失 d，XYZ 抵消后加 d 则得到 1。
  cloud->emplace_back(0x1p25f, -0x1p25f, 0, 99);
  Model<pcl::PointXYZI> model(cloud);
  check_count(model, plane, 0.5, 0);
  check_count(model, plane, 1.0, 0);
  check_count(model, plane, std::nextafter(1.0, 2.0), 1);
  // 相反的舍入方向：普通点积最后消去 2^24，旧路径先消去后得到 1。
  cloud->front().y = 2;
  const Eigen::Vector4f shifted(0.5f, 0.5f, std::sqrt(0.5f), -0x1p24f);
  check_count(model, shifted, 0.5, 1);
  model.setIndices(pcl::Indices(33, 0));
  check_count(model, shifted, 0.5, 33);
  // The same cancellation is also present in every lane of a long identity list.
  const auto point = cloud->front();
  cloud->resize(65, point);
  model.setIndices(pcl::Indices{});
  model.setInputCloud(cloud);
  check_count(model, shifted, 0.5, 65);
}

TEST(PlaneCount, FusedBoundary)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->emplace_back(0x1.000002p0f, -0x1.000004p0f, 0);
  const Eigen::Vector4f plane(0x1.000002p-1f, 0.5f, std::sqrt(0.5f), 0);
  Model<pcl::PointXYZ> model(cloud);
  PrecisionObservations observations;
  for (const double threshold : {0x1p-48, 0x1p-47, std::nextafter(0x1p-47, 1.0)}) {
    SCOPED_TRACE(threshold);
    const auto ordinary = model.countWithinDistanceStandard(plane, threshold);
    const auto actual = check_fused_batch(model, *cloud, plane, threshold);
    check_rounding_difference(plane, cloud->front(), threshold, ordinary, actual, observations);
    model.setIndices(pcl::Indices(17, 0));
    EXPECT_EQ(actual * 17, check_fused_batch(model, *cloud, plane, threshold));
    model.setIndices(pcl::Indices{0});
  }
  const auto point = cloud->front();
  cloud->resize(65, point);
  model.setIndices(pcl::Indices{});
  model.setInputCloud(cloud);
  for (const double threshold : {0x1p-48, 0x1p-47, std::nextafter(0x1p-47, 1.0)})
    check_fused_batch(model, *cloud, plane, threshold);
  std::cout << "Fused boundary: differing=" << observations.differing
            << "/" << observations.compared << " max_margin="
            << static_cast<double>(observations.max_threshold_margin) << '\n';
}

TEST(PlaneCount, PerPointAndBatchBoundaries)
{
  // 固定种子；从每个普通残差构造两侧阈值。既逐点检查，也检查有重复的整批。
  std::mt19937 rng(261218);
  PrecisionObservations observations;
  auto scalar = [&] { return static_cast<float>(static_cast<int>(rng() % 2001) - 1000) / 32.0f; };
  for (int trial = 0; trial < 12; ++trial) {
    auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
    Eigen::Vector3f normal(1 + std::abs(scalar()), scalar(), 1 + std::abs(scalar()));
    normal.normalize();
    Eigen::VectorXf plane(4);
    plane << normal, scalar();
    for (std::size_t i = 0; i < 67; ++i) {
      const float x = scalar(), y = scalar();
      const float z = (i % 3 == 0) ? -(plane[0]*x + plane[1]*y + plane[3])/plane[2] : scalar();
      cloud->emplace_back(x, y, z, 97);
    }
    // 每个索引出现一次或两次，顺序不等于云顺序。
    pcl::Indices indices;
    for (pcl::index_t i = 0; i < 67; ++i)
      indices.push_back((i * 11 + 5) % 67);
    indices.insert(indices.begin() + 16, indices[20]);
    pcl::Indices identity(cloud->size());
    std::iota(identity.begin(), identity.end(), 0);
    Model<pcl::PointXYZI> model(cloud);
    for (pcl::index_t i = 0; i < 67; ++i) {
      SCOPED_TRACE(::testing::Message() << "trial=" << trial << " point=" << i);
      const auto& p = (*cloud)[i];
      const double edge = std::abs(plane.dot(Eigen::Vector4f(p.x, p.y, p.z, 1)));
      for (const double threshold : {std::nextafter(edge, -std::numeric_limits<double>::infinity()),
                                     edge, std::nextafter(edge, std::numeric_limits<double>::infinity())}) {
        model.setIndices(pcl::Indices{i});
        const auto ordinary = model.countWithinDistanceStandard(plane, threshold);
        const auto actual = check_fused_batch(model, *cloud, plane, threshold);
        check_rounding_difference(plane, p, threshold, ordinary, actual, observations);
        model.setIndices(indices);
        check_fused_batch(model, *cloud, plane, threshold);
        model.setIndices(identity);
        check_fused_batch(model, *cloud, plane, threshold);
      }
    }
  }
  std::cout << "Boundary comparisons: differing=" << observations.differing
            << "/" << observations.compared
            << " max_margin=" << static_cast<double>(observations.max_threshold_margin)
            << " max_fraction_of_rounding_bound=" << static_cast<double>(observations.max_bound_fraction) << '\n';
}

TEST(PlaneCount, MixedMagnitudeAndNonfinite)
{
  using Limits = std::numeric_limits<float>;
  const double inf = std::numeric_limits<double>::infinity();
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
  // Include cancellation across the normal and subnormal ranges, plus inputs
  // whose intermediate sum may overflow. Each index is tested individually first.
  for (const int exponent : {-149, -126, -100, -24, 0, 24, 100, 125, 127}) {
    const float value = std::ldexp(1.0f, exponent);
    cloud->emplace_back(value, -value, Limits::denorm_min(), 5);
    cloud->emplace_back(value, value, -value, 6);
  }
  cloud->emplace_back(Limits::max(), Limits::max(), Limits::max(), 7);
  cloud->emplace_back(-Limits::max(), -Limits::max(), -Limits::max(), 8);
  cloud->emplace_back(Limits::infinity(), 0, 0, 9);
  cloud->emplace_back(0, Limits::quiet_NaN(), 0, 10);
  cloud->emplace_back(0, 0, -Limits::infinity(), 11);
  const auto pattern_size = cloud->size();
  for (int repeat = 1; repeat < 3; ++repeat)
    for (std::size_t j = 0; j < pattern_size; ++j) {
      const auto point = (*cloud)[j];
      cloud->push_back(point);
    }
  cloud->is_dense = false;
  pcl::Indices identity(cloud->size());
  std::iota(identity.begin(), identity.end(), 0);
  Model<pcl::PointXYZI> model(cloud);
  pcl::Indices mixed;
  for (pcl::index_t i = 0; i < static_cast<pcl::index_t>(cloud->size()); ++i)
    mixed.push_back((i * 7 + 3) % cloud->size());
  mixed.insert(mixed.end(), {18, 0, 18, 20, 21});
  for (const float d : {0.0f, -1.0f, -Limits::max(), Limits::quiet_NaN(), Limits::infinity()}) {
    const Eigen::Vector4f plane(0.5f, 0.5f, std::sqrt(0.5f), d);
    for (const double threshold : {std::numeric_limits<double>::denorm_min(), 0.125, 1.0,
                                   static_cast<double>(Limits::max()), inf}) {
      SCOPED_TRACE(::testing::Message() << "d=" << d << " threshold=" << threshold);
      std::size_t expected = 0;
      for (const auto index : mixed) {
        model.setIndices(pcl::Indices{index});
        expected += check_fused_batch(model, *cloud, plane, threshold);
      }
      model.setIndices(mixed);
      EXPECT_EQ(expected, check_fused_batch(model, *cloud, plane, threshold));
      model.setIndices(identity);
      check_fused_batch(model, *cloud, plane, threshold);
    }
  }
}
