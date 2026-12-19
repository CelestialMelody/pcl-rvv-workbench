// 为四种 xyz 读写测量构造输入、输出、字节偏移和独立的字段校验。
// 加载保护三个输出数组。存储保护目标点数组两端，核对 xyz 与非目标字段。
// 使用：通过 xyz_bench.hpp 为各性能程序提供 LoadData 或 StoreData。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/include/xyz_data.hpp.md
#pragma once

#include <pcl/point_types.h>
#include "xyz_index_input.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <string_view>
#include <type_traits>
#include <vector>

namespace xyz_bench {
using Point = pcl::PointXYZI;

constexpr float guard = std::numeric_limits<float>::infinity();
// 在这个上界内，编号 i 及三个四分之一偏移在 float 中均可精确表示。
constexpr std::size_t max_points = std::size_t{1} << (std::numeric_limits<float>::digits - 2);
#ifndef XYZ_BENCH_NO_POINT_TRAITS
static_assert(pcl::rvv::offsetsFitU32<Point>(max_points));
static_assert(pcl::rvv::XYZMembers<Point>::consecutiveF32);
#else
static_assert(max_points <= std::numeric_limits<std::uint32_t>::max() / sizeof(Point));
static_assert(offsetof(Point, y) == offsetof(Point, x) + sizeof(float));
static_assert(offsetof(Point, z) == offsetof(Point, y) + sizeof(float));
#endif
constexpr auto kX = offsetof(Point, x);
constexpr auto kY = offsetof(Point, y);
constexpr auto kZ = offsetof(Point, z);

inline std::vector<std::uint32_t>
make_offsets(std::size_t count)
{
  std::vector<std::uint32_t> offsets(count);
  if (count <= 1)
    return offsets;
  // 二次幂使用旧测量的奇数步长。任意点数也选取互素步长，使每个目标只出现一次。
  std::size_t step = 48271;
  while (std::gcd(step, count) != 1)
    ++step;
  for (std::size_t i = 0; i < count; ++i)
    offsets[i] = static_cast<std::uint32_t>(((i * step) % count) * sizeof(Point));
  return offsets;
}

template <bool Indexed>
std::size_t
point_index(std::size_t index, const std::vector<std::uint32_t>& offsets)
{
  if constexpr (Indexed)
    return offsets[index] / sizeof(Point);
  return index;
}

// Built-in XYZ layouts share coordinates but carry different non-XYZ fields.
template <class PointT>
PointT
make_xyz_point(std::size_t index)
{
  const float p = static_cast<float>(index);
  PointT point{};
  point.x = p + 0.25f;
  point.y = -(p + 0.5f);
  point.z = p + 0.75f;
  point.data[3] = 1.0f;
  if constexpr (std::is_same_v<PointT, pcl::PointXYZI> ||
                std::is_same_v<PointT, pcl::PointXYZINormal>)
    point.intensity = -(p + 1.0f);
  if constexpr (std::is_same_v<PointT, pcl::PointXYZRGB> ||
                std::is_same_v<PointT, pcl::PointXYZRGBA> ||
                std::is_same_v<PointT, pcl::PointXYZRGBNormal>)
    point.rgba = 0xa5000000u | (static_cast<std::uint32_t>(index) & 0xffffffu);
  if constexpr (std::is_same_v<PointT, pcl::PointNormal> ||
                std::is_same_v<PointT, pcl::PointXYZRGBNormal> ||
                std::is_same_v<PointT, pcl::PointXYZINormal>) {
    point.normal_x = -p - 2.0f;
    point.normal_y = p + 3.0f;
    point.normal_z = -p - 4.0f;
    point.data_n[3] = 5.0f;
    point.curvature = p + 6.0f;
  }
  return point;
}

template <bool Indexed, class PointT = Point, IndexOrder Order = IndexOrder::legacy>
struct LoadData {
  static constexpr bool record_index_context = Indexed && Order != IndexOrder::legacy;
  using Kernel = std::conditional_t<Indexed,
      void (*)(const PointT*, const std::uint32_t*, std::size_t, float*, float*, float*),
      void (*)(const PointT*, std::size_t, float*, float*, float*)>;

  explicit LoadData(std::size_t n)
  : points(n), x(n + 2, guard), y(n + 2, guard), z(n + 2, guard)
  {
    if constexpr (Indexed) {
      if constexpr (record_index_context) {
        indices = make_point_indices(n, Order);
        offsets = make_byte_offsets<PointT>(indices, n);
      }
      else {
        // Keep the original benchmark's stride permutation and allocation path.
        static_assert(std::is_same_v<PointT, Point>);
        offsets = make_offsets(n);
      }
    }
    initialize_points();
  }

  // A subset may have repeated indices and need not be as long as the cloud.
  LoadData(std::size_t n, std::vector<std::uint32_t> ids)
  : points(n), x(ids.size() + 2, guard), y(ids.size() + 2, guard),
    z(ids.size() + 2, guard), indices(std::move(ids))
  {
    static_assert(record_index_context);
    offsets = make_byte_offsets<PointT>(indices, n);
    initialize_points();
  }

  void run(Kernel extract)
  {
    if constexpr (Indexed)
      extract(points.data(), offsets.data(), offsets.size(), x.data() + 1, y.data() + 1, z.data() + 1);
    else
      extract(points.data(), points.size(), x.data() + 1, y.data() + 1, z.data() + 1);
  }

  void reset_output()
  {
    for (auto* output : {&x, &y, &z})
      std::fill(output->begin(), output->end(), guard);
  }

  bool correct(std::string_view method) const
  {
    if constexpr (record_index_context) {
      for (std::size_t i = 0; i < indices.size(); ++i) {
        if (indices[i] >= points.size() || offsets[i] != indices[i] * sizeof(PointT)) {
          std::cerr << "index/byte offset mismatch at " << i << '\n';
          return false;
        }
      }
    }
    return check_field(method, x, &PointT::x, 'x') && check_field(method, y, &PointT::y, 'y') &&
           check_field(method, z, &PointT::z, 'z');
  }

  void write_sample_context(std::ostream& stream, std::string_view point_type) const
  {
    static_assert(record_index_context);
    stream << ",\"point_type\":\"" << point_type << "\",\"point_bytes\":" << sizeof(PointT)
           << ",\"point_alignment\":" << alignof(PointT)
           << ",\"xyz_offsets\":[" << offsetof(PointT, x) << ',' << offsetof(PointT, y)
           << ',' << offsetof(PointT, z) << ']'
           << ",\"index_order\":\"" << order_name(Order) << "\",\"seed\":" << shuffle_seed
           << ",\"index_digest\":" << index_digest(indices);
  }

private:
  void initialize_points()
  {
    for (std::size_t i = 0; i < points.size(); ++i)
      points[i] = make_xyz_point<PointT>(i);
  }

  bool check_field(std::string_view method, const std::vector<float>& output,
                   float PointT::*member, char field) const
  {
    if (output.front() != guard || output.back() != guard) {
      std::cerr << "output boundary changed: method=" << method << " field=" << field << '\n';
      return false;
    }
    for (std::size_t i = 0; i < output.size() - 2; ++i) {
      // The study references the original point IDs, independently of byte offsets.
      const auto index = record_index_context ? indices[i] : point_index<Indexed>(i, offsets);
      const float expected = points[index].*member;
      if (output[i + 1] != expected) {
        std::cerr << "field mismatch: method=" << method << " point=" << i << " field=" << field
                  << " expected=" << expected << " actual=" << output[i + 1] << '\n';
        return false;
      }
    }
    return true;
  }

  std::vector<std::uint32_t> offsets;
  std::vector<PointT> points;
  std::vector<float> x, y, z;
  std::vector<std::uint32_t> indices;
};

template <bool Indexed>
struct StoreData {
  static constexpr bool record_index_context = false;
  using Kernel = std::conditional_t<Indexed,
      void (*)(Point*, const std::uint32_t*, std::size_t, const float*, const float*, const float*),
      void (*)(Point*, std::size_t, const float*, const float*, const float*)>;

  explicit StoreData(std::size_t n) : points(n + 2), x(n), y(n), z(n)
  {
    if constexpr (Indexed)
      offsets = make_offsets(n);
    for (std::size_t i = 0; i < n; ++i) {
      const float p = static_cast<float>(i);
      x[i] = p + 0.25f;
      y[i] = -(p + 0.5f);
      z[i] = p + 0.75f;
    }
    for (std::size_t i = 0; i < points.size(); ++i) {
      points[i] = Point(guard, guard, guard, -static_cast<float>(i + 1));
      points[i].data[3] = static_cast<float>(i + 2);
    }
  }

  void run(Kernel store)
  {
    if constexpr (Indexed)
      store(points.data() + 1, offsets.data(), x.size(), x.data(), y.data(), z.data());
    else
      store(points.data() + 1, x.size(), x.data(), y.data(), z.data());
  }

  void reset_output()
  {
    for (auto& point : points)
      point.x = point.y = point.z = guard;
  }

  bool correct(std::string_view method) const
  {
    for (const auto* point : {&points.front(), &points.back()}) {
      if (point->x != guard || point->y != guard || point->z != guard) {
        std::cerr << "output boundary changed: method=" << method << '\n';
        return false;
      }
    }
    // 坐标写回必须保留强度和齐次坐标，使用随目标位置变化的哨兵检查。
    for (std::size_t i = 0; i < points.size(); ++i) {
      if (points[i].intensity != -static_cast<float>(i + 1) ||
          points[i].data[3] != static_cast<float>(i + 2)) {
        std::cerr << "non-xyz field changed: method=" << method << " output slot=" << i << '\n';
        return false;
      }
    }
    for (std::size_t i = 0; i < x.size(); ++i) {
      const auto index = point_index<Indexed>(i, offsets);
      const auto& point = points[index + 1];
      if (point.x != x[i] || point.y != y[i] || point.z != z[i]) {
        std::cerr << "xyz store mismatch: method=" << method << " input=" << i
                  << " destination=" << index << '\n';
        return false;
      }
    }
    return true;
  }

private:
  std::vector<std::uint32_t> offsets;
  std::vector<Point> points;
  std::vector<float> x, y, z;
};
} // namespace xyz_bench
