// 生成计数性能输入，并为各计时入口提供参照检查、计时和样本输出。
// 由 perf-check 和 board-benchmark 构建的两种性能驱动使用。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/include/bench_normal_plane.hpp.md。
#pragma once

#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_normal_plane.h>

#include <perf/timer.hpp>

#include <algorithm>
#include <charconv>
#include <cmath>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string_view>

namespace normal_plane_bench {
using PclModel = pcl::SampleConsensusModelNormalPlane<pcl::PointXYZ, pcl::Normal>;

constexpr bool nan_tail = NORMAL_PLANE_BENCH_NAN_TAIL;
#if defined(NORMAL_PLANE_BENCH_CONTIGUOUS)
constexpr bool contiguous = true;
#else
constexpr bool contiguous = false;
#endif
#if defined(NORMAL_PLANE_BENCH_ORDERED) || defined(NORMAL_PLANE_BENCH_CONTIGUOUS)
constexpr bool ordered = true;
#else
constexpr bool ordered = false;
#endif
#if defined(__RVV10__)
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif

constexpr double threshold = 0.03;
constexpr double normal_weight = 0.01;
constexpr std::size_t max_indices = 1 << 20;

struct Model : PclModel {
  using PclModel::PclModel;
  using PclModel::countWithinDistanceStandard;
#if defined(__RVV10__)
  using PclModel::distRVV_f32m2;
#endif
};

struct CountInput {
  explicit CountInput(std::size_t size)
      : points(pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>(contiguous ? size : 2 * size, 1)),
        normals(pcl::make_shared<pcl::PointCloud<pcl::Normal>>(contiguous ? size : 2 * size, 1)),
        model(points), expected(nan_tail ? size / 2 : (size + 1) / 2)
  {
    pcl::Indices indices;
    indices.reserve(size);
    for (std::size_t i = 0; i < size; ++i) {
      const auto index = static_cast<pcl::index_t>(contiguous ? i : 2 * i + 1);
      indices.push_back(index);
      // 偶数 i 的点距不超过 1/128。即使角度为 pi/2，也能在阈值 0.03 内。
      // 奇数 i 的点距至少 1/8，曲率权重 [0.005, 0.01] 下仍是外点。
      const float height = i % 2 == 0 ? 0.25f + static_cast<float>(i % 5) / 512 : 0.375f;
      (*points)[index] = pcl::PointXYZ(static_cast<float>(i % 101) / 32,
                                     -static_cast<float>(i % 47) / 16, height);
      const Eigen::Vector3f direction(static_cast<float>(static_cast<int>(i % 7) - 3),
                                      static_cast<float>(static_cast<int>(i % 5) - 2),
                                      static_cast<float>(1 + i % 11));
      const Eigen::Vector3f unit = direction.normalized();
      (*normals)[index] = pcl::Normal(unit.x(), unit.y(), unit.z(),
                                    static_cast<float>(i % 5) / 8);
    }
    if (!ordered) {
      std::mt19937 generator(261126);
      std::shuffle(indices.begin(), indices.end() - 1, generator);
    }
    if (nan_tail) {
      (*normals)[indices.back()].normal_x = std::numeric_limits<float>::quiet_NaN();
      normals->is_dense = false;
    }
    model.setIndices(indices);
    model.setInputNormals(normals);
    model.setNormalDistanceWeight(normal_weight);
  }

  pcl::PointCloud<pcl::PointXYZ>::Ptr points;
  pcl::PointCloud<pcl::Normal>::Ptr normals;
  Model model;
  const std::size_t expected;
  const Eigen::VectorXf plane = Eigen::Vector4f(0.0f, 0.0f, 1.0f, -0.25f);
};

inline std::size_t parse_count(std::string_view text)
{
  std::size_t value = 0;
  const auto end = text.data() + text.size();
  const auto parsed = std::from_chars(text.data(), end, value);
  if (parsed.ec != std::errc{} || parsed.ptr != end)
    throw std::invalid_argument("expected an unsigned integer");
  return value;
}

#if defined(__riscv_vector)
inline std::size_t checked_vlen()
{
  std::size_t bytes;
  asm volatile("csrr %0, vlenb" : "=r"(bytes));
  const auto bits = bytes * 8;
  if (bits < __riscv_v_min_vlen)
    throw std::runtime_error("hardware VLEN is below the compiled minimum");
#if defined(__riscv_v_fixed_vlen)
  if (bits != __riscv_v_fixed_vlen)
    throw std::runtime_error("hardware VLEN differs from the compiled fixed VLEN");
#endif
  return bits;
}
#endif

template <typename Input>
void check_count(const Input& input)
{
  if (input.model.countWithinDistanceStandard(input.plane, threshold) != input.expected ||
      input.invoke() != input.expected)
    throw std::runtime_error("count differs from the fixture's expected inlier count");
}

template <typename Input>
void measure(std::string_view benchmark, std::size_t size, std::size_t iterations,
             std::size_t round, std::size_t warmup)
{
  const workbench::perf::HardwareTimer timer;
#if defined(__riscv_vector)
  checked_vlen();
#endif
  const Input input(size);
  check_count(input);
  for (std::size_t i = 0; i < warmup; ++i)
    input.invoke();
  // 输入和参照检查都在区间外。每轮计入一次被测调用及返回计数累加。
  std::size_t counted = 0;
  const auto elapsed = timer.elapsed_ns(iterations, [&] { counted += input.invoke(); });
  if (elapsed <= 0 || counted != input.expected * iterations || input.invoke() != input.expected)
    throw std::runtime_error("invalid elapsed time or timed inlier count");

  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << size << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"inliers\":" << input.expected
            << ",\"count_sum\":" << counted << "}\n";
}

template <typename Input>
int run(int argc, char** argv, std::string_view benchmark, void (*check_inputs)() = nullptr)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    if (check_inputs)
      check_inputs();
    for (const auto size : {1, 15, 16, 17, 33, 128, 1024}) {
      const Input input(size);
      check_count(input);
      const auto& indices = *input.model.getIndices();
      if (ordered && !std::is_sorted(indices.begin(), indices.end()))
        throw std::runtime_error("ordered benchmark requires increasing indices");
      constexpr float length_tolerance = 4 * std::numeric_limits<float>::epsilon();
      for (std::size_t i = 0; i < indices.size() - nan_tail; ++i) {
        const auto& normal = (*input.normals)[indices[i]];
        if (!(std::abs(normal.getNormalVector3fMap().squaredNorm() - 1.0f) <= length_tolerance))
          throw std::runtime_error("benchmark requires unit point normals");
      }
      std::cout << "benchmark=" << benchmark << " method=" << method << " indices=" << size
                << " inliers=" << input.expected << '\n';
    }
    return std::cout.good() ? 0 : 1;
  }
#if defined(__RVV10__) && defined(__riscv_vector)
  if (argc == 2 && option == "--vlen") {
    std::cout << checked_vlen() << '\n';
    return std::cout.good() ? 0 : 1;
  }
#endif
  if (argc == 7 && option == "--measure" && method == argv[2]) {
    const auto size = parse_count(argv[3]);
    const auto iterations = parse_count(argv[4]);
    const auto round = parse_count(argv[5]);
    const auto warmup = parse_count(argv[6]);
    if (size == 0 || size > max_indices || iterations == 0 || round == 0 ||
        iterations > std::numeric_limits<std::size_t>::max() / size)
      throw std::invalid_argument("expected 1..1048576 indices and positive iterations and round");
    measure<Input>(benchmark, size, iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  throw std::invalid_argument("expected --check, --vlen or --measure METHOD N ITERATIONS ROUND WARMUP");
}
catch (const std::exception& error) {
  std::cerr << "normal plane benchmark: " << error.what() << '\n';
  return 1;
}
} // namespace normal_plane_bench
