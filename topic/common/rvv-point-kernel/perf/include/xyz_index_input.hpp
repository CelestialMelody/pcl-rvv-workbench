// 点号生成与字节偏移换算。供索引加载、球模型复验和后续 LMUL 实验共用。
// 输入为点数、顺序与实际点记录大小；生成 uint32_t 点号和记录起点偏移。
#pragma once

#ifndef XYZ_BENCH_NO_POINT_TRAITS
#include <pcl/rvv_point_traits.h>
#endif

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace xyz_bench {
enum class IndexOrder { legacy, ascending, shuffled, local_swap };
constexpr std::uint32_t shuffle_seed = 12345;

inline std::string_view
order_name(IndexOrder order)
{
  switch (order) {
    case IndexOrder::legacy: return "legacy";
    case IndexOrder::ascending: return "ascending";
    case IndexOrder::shuffled: return "shuffled";
    case IndexOrder::local_swap: return "local_swap";
  }
  throw std::invalid_argument("unknown index order");
}

inline std::vector<std::uint32_t>
make_point_indices(std::size_t count, IndexOrder order)
{
  if (count > std::numeric_limits<std::uint32_t>::max())
    throw std::invalid_argument("point count exceeds uint32_t range");
  std::vector<std::uint32_t> indices(count);
  std::iota(indices.begin(), indices.end(), std::uint32_t{0});
  if (order == IndexOrder::shuffled) {
    std::mt19937 generator(shuffle_seed);
    std::shuffle(indices.begin(), indices.end(), generator);
  }
  else if (order == IndexOrder::local_swap) {
    for (std::size_t i = 1; i < count; i += 4)
      std::swap(indices[i - 1], indices[i]);
  }
  else if (order == IndexOrder::legacy && count > 1) {
    std::size_t step = 48271;
    while (std::gcd(step, count) != 1)
      ++step;
    for (std::size_t i = 0; i < count; ++i)
      indices[i] = static_cast<std::uint32_t>((i * step) % count);
  }
  return indices;
}

template <class PointT>
std::vector<std::uint32_t>
make_byte_offsets(const std::vector<std::uint32_t>& indices, std::size_t cloud_size)
{
#ifndef XYZ_BENCH_NO_POINT_TRAITS
  const bool fits = pcl::rvv::offsetsFitU32<PointT>(cloud_size);
#else
  // V0 also runs against a source tree predating the public point helpers.
  const bool fits = cloud_size <= std::numeric_limits<std::uint32_t>::max() / sizeof(PointT);
#endif
  if (!fits)
    throw std::invalid_argument("cloud exceeds uint32_t byte range");
  std::vector<std::uint32_t> offsets;
  offsets.reserve(indices.size());
  for (const auto index : indices) {
    if (index >= cloud_size)
      throw std::invalid_argument("point index outside cloud");
    offsets.push_back(static_cast<std::uint32_t>(index * sizeof(PointT)));
  }
  return offsets;
}

// FNV-1a over the little-endian uint32 point sequence. Kept outside the timed interval.
inline std::uint64_t
index_digest(const std::vector<std::uint32_t>& indices)
{
  std::uint64_t hash = 14695981039346656037ull;
  for (const auto index : indices)
    for (unsigned shift = 0; shift < 32; shift += 8) {
      hash ^= (index >> shift) & 0xff;
      hash *= 1099511628211ull;
    }
  return hash;
}
} // namespace xyz_bench
