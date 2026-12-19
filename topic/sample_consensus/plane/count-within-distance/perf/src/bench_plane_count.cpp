// 测量 PointXYZ 和 PointXYZI 的公开虚函数 countWithinDistance，包括模型检查和索引取点。
// make perf-check 核对结果，make board-benchmark 采集 JSON 样本。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/perf/src/bench_plane_count.cpp.md。
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_plane.h>
#include <perf/timer.hpp>
#include <riscv_vector.h>

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cmath>
#include <type_traits>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string_view>

#ifndef PLANE_BENCH
#error PLANE_BENCH must be selected by the topic Makefile
#endif
constexpr std::string_view benchmark = PLANE_BENCH;
constexpr bool axial = benchmark == "axis-identity" || benchmark == "axis-adjacent-swap";
using Point = std::conditional_t<axial, pcl::PointXYZ, pcl::PointXYZI>;
using Cloud = pcl::PointCloud<Point>;
using Model = pcl::SampleConsensusModelPlane<Point>;

// Through the base interface, as in the count for each RANSAC hypothesis.
extern "C" __attribute__((noipa)) std::size_t
plane_count_call(const pcl::SampleConsensusModel<Point>& model,
                 const Eigen::VectorXf& plane, double threshold)
{
  return model.countWithinDistance(plane, threshold);
}

namespace {
#ifdef __RVV10__
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif
static_assert(benchmark == "identity" || benchmark == "ordered-subset" ||
              benchmark == "shuffled-subset" || benchmark == "boundary-mixed" || axial);
constexpr bool boundary = benchmark == "boundary-mixed";
constexpr bool full_cloud = benchmark == "identity" || boundary || axial;
constexpr bool shuffled = benchmark == "shuffled-subset";
constexpr bool adjacent_swap = benchmark == "axis-adjacent-swap";
constexpr bool axis_plane = boundary || axial;
constexpr float a = axis_plane ? 0.0f : 0.6f;
constexpr float b = axis_plane ? 0.0f : 0.64f;
constexpr float c = axis_plane ? 1.0f : 0.48f;
constexpr float d = axis_plane ? 0.0f : -0.125f;
constexpr double threshold = boundary ? 0x1.0000000000001p-3 : (axial ? 0.05 : 0.03);
constexpr std::size_t max_indices = 1u << 20;

bool
inside(std::size_t index)
{
  return (boundary && index % 16 == 0) || index % 5 < 3;
}

template <typename PointT>
typename pcl::PointCloud<PointT>::Ptr
make_cloud(std::size_t count)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<PointT>>();
  cloud->resize(count);
  for (std::size_t i = 0; i < count; ++i) {
    auto& p = (*cloud)[i];
    if constexpr (axial) {
      // Axis plane and adjacent-swap workload with PointXYZ.
      const float t = static_cast<float>(i % 4096) / 4096.0f;
      p.x = std::sin(t * 17.0f);
      p.y = std::cos(t * 11.0f);
      p.z = 0.12f * std::sin(t * 31.0f);
    } else {
      p.x = static_cast<float>(static_cast<int>((i * 97 + 11) % 1021) - 510) / 64.0f;
      p.y = static_cast<float>(static_cast<int>((i * 57 + 29) % 1019) - 509) / 64.0f;
      if constexpr (boundary) {
        // Every sixteenth record is exactly at the single-precision boundary;
        // the double threshold is a representable step above it.
        p.z = i % 16 == 0 ? 0.125f : (inside(i) ? 0.0625f : 0.5f);
      } else {
        const float z_on_plane = -(a * p.x + b * p.y + d) / c;
        const float jitter = (inside(i) ? 0.015625f : 0.25f) * (i % 2 ? -1 : 1);
        p.z = z_on_plane + jitter;
      }
      if constexpr (std::is_same_v<PointT, pcl::PointXYZI>)
        p.intensity = static_cast<float>(i % 127);
    }
  }
  return cloud;
}

pcl::Indices
make_indices(std::size_t count)
{
  pcl::Indices indices(count);
  for (std::size_t i = 0; i < count; ++i)
    indices[i] = static_cast<pcl::index_t>(full_cloud ? i : 2 * i + 1);
  if (adjacent_swap) {
    for (std::size_t i = 1; i < indices.size(); i += 4)
      std::swap(indices[i - 1], indices[i]);
  } else if (shuffled) {
    std::mt19937 rng(261218);
    std::shuffle(indices.begin(), indices.end(), rng);
    // Retain duplicate occurrences, including across vector-batch boundaries.
    for (std::size_t i = 16; i < count; i += 17)
      indices[i] = indices[i - 1];
  }
  return indices;
}

std::size_t
checked_size(std::size_t count)
{
  if (count == 0 || count > max_indices ||
      (full_cloud ? count : 2 * count) - 1 > std::numeric_limits<pcl::index_t>::max())
    throw std::invalid_argument("indices must fit 1..1048576 and the configured point index type");
  return full_cloud ? count : 2 * count;
}

struct Input {
  const Cloud::Ptr cloud;
  const pcl::Indices indices;
  const Eigen::VectorXf plane;
  const Model model;
  const std::size_t expected;

  explicit Input(std::size_t count)
    : cloud(make_cloud<Point>(checked_size(count))), indices(make_indices(count)),
      plane(Eigen::Vector4f(a, b, c, d)), model(cloud, indices),
      expected(static_cast<std::size_t>(std::count_if(indices.begin(), indices.end(), [&](auto index) {
        if constexpr (axial)
          return std::abs(static_cast<double>((*cloud)[index].z)) < threshold;
        return inside(index);
      }))) {}

  std::size_t call() const { return plane_count_call(model, plane, threshold); }
  void require_count(std::size_t actual) const
  {
    if (actual != expected)
      throw std::runtime_error("public plane count mismatch: expected " + std::to_string(expected) +
                               ", got " + std::to_string(actual));
  }
};

std::size_t
parse_count(std::string_view value)
{
  std::size_t number = 0;
  const auto result = std::from_chars(value.data(), value.data() + value.size(), number);
  if (result.ec != std::errc{} || result.ptr != value.data() + value.size())
    throw std::invalid_argument("invalid integer argument");
  return number;
}

std::size_t
checked_vlen()
{
  const std::size_t bits = __riscv_vlenb() * 8;
  if (bits < __riscv_v_min_vlen)
    throw std::runtime_error("hardware VLEN is below the compiled minimum");
#if defined(__riscv_v_fixed_vlen)
  if (bits != __riscv_v_fixed_vlen)
    throw std::runtime_error("hardware VLEN differs from the compiled fixed VLEN");
#endif
  return bits;
}

void
measure(std::size_t points, std::size_t iterations, std::size_t round, std::size_t warmup)
{
  const workbench::perf::HardwareTimer timer;
  checked_vlen();
  const Input input(points);
  input.require_count(input.call());
  for (std::size_t i = 0; i < warmup; ++i)
    input.call();
  std::size_t count = 0;
  const auto elapsed = timer.elapsed_ns(iterations, [&] { count = input.call(); });
  input.require_count(count);
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");
  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << points << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"inliers\":" << count
            << ",\"expected_inliers\":" << input.expected
            << ",\"cloud_points\":" << input.cloud->size() << "}\n";
}
} // namespace

int main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    checked_vlen();
    for (const auto count : {1u, 15u, 16u, 17u, 65u, 8192u}) {
      const Input input(count);
      const auto result = input.call();
      input.require_count(result);
      std::cout << "benchmark=" << benchmark << " method=" << method << " indices=" << count
                << " cloud_points=" << input.cloud->size() << " inliers=" << result << '\n';
    }
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 2 && option == "--vlen") {
    std::cout << checked_vlen() << '\n';
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 7 && option == "--measure" && method == argv[2]) {
    const auto points = parse_count(argv[3]);
    const auto iterations = parse_count(argv[4]);
    const auto round = parse_count(argv[5]);
    const auto warmup = parse_count(argv[6]);
    if (iterations == 0 || round == 0)
      throw std::invalid_argument("iterations and round must be positive");
    measure(points, iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  throw std::invalid_argument("expected --check, --vlen or --measure METHOD POINTS ITERATIONS ROUND WARMUP");
}
catch (const std::exception& error) {
  std::cerr << "plane count benchmark: " << error.what() << '\n';
  return 1;
}
