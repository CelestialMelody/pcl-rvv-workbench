// 构造成对点云和已知的小转角解，供整云最小二乘用例使用。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/include/lls_fixture.hpp.md。
#pragma once

#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

#include <Eigen/Geometry>

#include <cstddef>
#include <random>

namespace lls_test {

inline const Eigen::Vector3f rotation(1.0f / 64, -1.0f / 32, 1.0f / 128);
inline const Eigen::Vector3f translation(1.0f / 16, -1.0f / 8, 1.0f / 4);
inline constexpr float matrix_tolerance = 5.0e-5f;

template <typename Source = pcl::PointXYZ, typename Target = pcl::PointNormal>
struct Pairs {
  pcl::PointCloud<Source> source;
  pcl::PointCloud<Target> target;
};

// 用二进制可精确表示的输入构造 q = p + ω × p + t。
// 对于任意法线，这些点对使线性方程的真解恰为 (ω, t)。
template <typename Source = pcl::PointXYZ, typename Target = pcl::PointNormal>
Pairs<Source, Target>
make_pairs(std::size_t count)
{
  Pairs<Source, Target> pairs;
  pairs.source.resize(count);
  pairs.target.resize(count);
  std::mt19937 random(47);
  auto component = [&] { return (static_cast<int>(random() % 65) - 32) * 0.25f; };
  for (std::size_t i = 0; i < count; ++i) {
    const float x = component();
    const float y = component();
    const float z = component();
    const Eigen::Vector3f p(x, y, z);
    const Eigen::Vector3f q = p + rotation.cross(p) + translation;
    auto& src = pairs.source[i];
    src.x = p.x();
    src.y = p.y();
    src.z = p.z();
    auto& tgt = pairs.target[i];
    tgt.x = q.x();
    tgt.y = q.y();
    tgt.z = q.z();
    tgt.normal_x = component() * 0.125f;
    tgt.normal_y = component() * 0.125f;
    tgt.normal_z = component() * 0.125f;
  }
  return pairs;
}

inline Eigen::Matrix4f
expected_matrix()
{
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Identity();
  matrix.topLeftCorner<3, 3>() =
      (Eigen::AngleAxisd(rotation.z(), Eigen::Vector3d::UnitZ()) *
       Eigen::AngleAxisd(rotation.y(), Eigen::Vector3d::UnitY()) *
       Eigen::AngleAxisd(rotation.x(), Eigen::Vector3d::UnitX()))
          .toRotationMatrix()
          .cast<float>();
  matrix.topRightCorner<3, 1>() = translation;
  return matrix;
}

} // namespace lls_test
