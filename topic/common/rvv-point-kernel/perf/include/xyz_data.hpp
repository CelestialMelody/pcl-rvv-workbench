// 为四种 xyz 读写测量构造输入、输出、字节偏移和独立的字段校验。
// 加载保护三个输出数组。存储保护目标点数组两端，核对 xyz 与非目标字段。
// 使用：通过 xyz_bench.hpp 为各性能程序提供 LoadData 或 StoreData。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/include/xyz_data.hpp.md
#pragma once

#include <pcl/point_types.h>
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
static_assert(max_points <= std::numeric_limits<std::uint32_t>::max() / sizeof(Point));
constexpr auto kX = offsetof(Point, x);
constexpr auto kY = offsetof(Point, y);
constexpr auto kZ = offsetof(Point, z);
static_assert(kY == kX + sizeof(float) && kZ == kY + sizeof(float));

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

template <bool Indexed>
struct LoadData {
  using Kernel = std::conditional_t<Indexed,
      void (*)(const Point*, const std::uint32_t*, std::size_t, float*, float*, float*),
      void (*)(const Point*, std::size_t, float*, float*, float*)>;

  explicit LoadData(std::size_t n)
  : points(n), x(n + 2, guard), y(n + 2, guard), z(n + 2, guard)
  {
    if constexpr (Indexed)
      offsets = make_offsets(n);
    for (std::size_t i = 0; i < n; ++i) {
      const float p = static_cast<float>(i);
      points[i] = Point(p + 0.25f, -(p + 0.5f), p + 0.75f, -(p + 1.0f));
    }
  }

  void run(Kernel extract)
  {
    if constexpr (Indexed)
      extract(points.data(), offsets.data(), points.size(), x.data() + 1, y.data() + 1, z.data() + 1);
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
    return check_field(method, x, &Point::x, 'x') && check_field(method, y, &Point::y, 'y') &&
           check_field(method, z, &Point::z, 'z');
  }

private:
  bool check_field(std::string_view method, const std::vector<float>& output,
                   float Point::*member, char field) const
  {
    if (output.front() != guard || output.back() != guard) {
      std::cerr << "output boundary changed: method=" << method << " field=" << field << '\n';
      return false;
    }
    for (std::size_t i = 0; i < points.size(); ++i) {
      const float expected = points[point_index<Indexed>(i, offsets)].*member;
      if (output[i + 1] != expected) {
        std::cerr << "field mismatch: method=" << method << " point=" << i << " field=" << field
                  << " expected=" << expected << " actual=" << output[i + 1] << '\n';
        return false;
      }
    }
    return true;
  }

  std::vector<std::uint32_t> offsets;
  std::vector<Point> points;
  std::vector<float> x, y, z;
};

template <bool Indexed>
struct StoreData {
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
