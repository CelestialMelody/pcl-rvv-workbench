// make verify TEST_FILTER=PlaneCount.DoubleThreshold 或 SpecialThresholds。
// 用确切残差验证严格小于 double 门限，包含相邻 double 和 float 界。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/src/case/test_threshold.cpp.md。
#include "plane_count_test.hpp"
#include <cmath>
#include <limits>

using plane_count_test::Model;
using plane_count_test::check_count;

TEST(PlaneCount, DoubleThreshold)
{
  const Eigen::Vector4f plane(0, 0, 1, 0);
  const double edge = 0.125;
  const double below = std::nextafter(edge, 0.0);
  const double above = std::nextafter(edge, 1.0);
  for (const std::size_t n : {1, 15, 16, 17, 33, 65, 97}) {
    SCOPED_TRACE(n);
    auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZI>>();
    cloud->resize(n);
    for (auto& point : *cloud)
      point = pcl::PointXYZI(0, 0, 0.5f, 99);
    cloud->back().z = 0.125f;
    const Model<pcl::PointXYZI> model(cloud);
    check_count(model, plane, below, 0);
    check_count(model, plane, edge, 0);
    check_count(model, plane, above, 1);
    check_count(model, plane, 0.1875, 1);
  }
}

TEST(PlaneCount, SpecialThresholds)
{
  using Limits = std::numeric_limits<float>;
  const double inf = std::numeric_limits<double>::infinity();
  const double nan = std::numeric_limits<double>::quiet_NaN();
  auto cloud = pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  for (const float z : {0.0f, -0.0f, Limits::denorm_min(), -Limits::denorm_min(),
                        0.125f, -0.125f, Limits::max(), Limits::infinity(),
                        Limits::quiet_NaN()})
    cloud->emplace_back(0, 0, z);
  const auto pattern_size = cloud->size();
  // Repeat values in distinct records so the public identity path also exercises
  // special thresholds on more than four vector batches.
  for (int repeat = 1; repeat < 8; ++repeat)
    for (std::size_t j = 0; j < pattern_size; ++j) {
      const pcl::PointXYZ point = (*cloud)[j];
      cloud->push_back(point);
    }
  cloud->is_dense = false;
  const Model<pcl::PointXYZ> model(cloud);
  const Eigen::Vector4f plane(0, 0, 1, 0);
  for (const double threshold : {-inf, -1.0, -0.0, 0.0, nan})
    check_count(model, plane, threshold, 0);
  check_count(model, plane, std::numeric_limits<double>::denorm_min(), 2 * 8);
  check_count(model, plane, static_cast<double>(Limits::denorm_min()), 2 * 8);
  check_count(model, plane, std::nextafter(static_cast<double>(Limits::denorm_min()), inf), 4 * 8);
  check_count(model, plane, std::nextafter(0.125, inf), 6 * 8);
  check_count(model, plane, Limits::max(), 6 * 8);
  check_count(model, plane, std::nextafter(static_cast<double>(Limits::max()), inf), 7 * 8);
  check_count(model, plane, inf, 7 * 8);
}
