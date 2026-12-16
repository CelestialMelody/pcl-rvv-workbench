// 用双精度行向量独立核对整云向量路径累加的 21 + 6 项。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_normal_equation.cpp.md。
#include "lls_fixture.hpp"

#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/test/gtest.h>

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

#if defined(__RVV10__)
TEST(PointToPlaneLLSRVV, AccumulatesNormalEquation)
{
  using Equation = pcl::registration::detail::PointToPlaneLLSNormalEquation;
  using Row = Eigen::Matrix<double, 6, 1>;
  // 用绝对贡献总和归一化误差，并给单精度构造行系数留出舍入余量。
  constexpr double normalized_tolerance = 80 * std::numeric_limits<float>::epsilon();
  for (std::size_t count : {64u, 65u, 131u, 8195u}) {
    SCOPED_TRACE(count);
    auto [source, target] = lls_test::make_pairs<pcl::PointXYZ, pcl::PointXYZINormal>(count);
    source[7].y = std::numeric_limits<float>::quiet_NaN();
    target.back().normal_z = -std::numeric_limits<float>::infinity();

    Equation reference, magnitude;
    for (std::size_t i = 0; i < count; ++i) {
      // 令乘积有舍入误差，覆盖符号抵消与跨块归约。
      source[i].z *= 1.013f;
      target[i].x *= 0.997f;
      target[i].normal_y *= 0.877f;
      const Eigen::Vector3d p = source[i].getVector3fMap().cast<double>();
      const Eigen::Vector3d q = target[i].getVector3fMap().cast<double>();
      const Eigen::Vector3d n = target[i].getNormalVector3fMap().cast<double>();
      if (!(p.allFinite() && q.allFinite() && n.allFinite()))
        continue;
      Row row;
      row << p.cross(n), n;
      const auto rhs = n.dot(q - p);
      reference.ata += row * row.transpose();
      reference.atb += row * rhs;
      magnitude.ata += row.cwiseAbs() * row.cwiseAbs().transpose();
      magnitude.atb += row.cwiseAbs() * std::abs(rhs);
    }

    Equation actual;
    ASSERT_TRUE(pcl::registration::detail::buildPointToPlaneLLSFullCloudBlockRVVFusedFormula(
        source, target, actual));
    EXPECT_EQ(actual.accepted_points, count - 2);
    double max_ata = 0;
    double max_atb = 0;
    for (int row = 0; row < 6; ++row) {
      for (int col = 0; col <= row; ++col) {
        const double error = std::abs(actual.ata(row, col) - reference.ata(row, col)) /
                             std::max(1.0, magnitude.ata(row, col));
        EXPECT_LE(error, normalized_tolerance) << "AtA(" << row << ',' << col << ')';
        max_ata = std::max(max_ata, error);
      }
      const double error = std::abs(actual.atb(row) - reference.atb(row)) /
                           std::max(1.0, magnitude.atb(row));
      EXPECT_LE(error, normalized_tolerance) << "Atb(" << row << ')';
      max_atb = std::max(max_atb, error);
    }
    std::cout << std::setprecision(8) << "points=" << count
              << " accepted=" << actual.accepted_points << " AtA_error=" << max_ata
              << " Atb_error=" << max_atb << '\n';
  }
}
#endif
