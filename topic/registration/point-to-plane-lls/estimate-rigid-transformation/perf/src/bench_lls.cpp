// 从 make perf-check 或 make board-benchmark 运行。生成已配对的点云，
// 核对已知平移，再对整云或索引配对的完整公开接口计时。
// 文件说明见
// doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/src/bench_lls.cpp.md。
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>
#include <pcl/point_types.h>

#include <perf/timer.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string_view>
#include <type_traits>

namespace {

constexpr std::string_view benchmark = LLS_BENCHMARK;
#if defined(__RVV10__)
#if defined(LLS_RVV_METHOD)
constexpr std::string_view method = LLS_RVV_METHOD;
#else
constexpr std::string_view method = "rvv";
#endif
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif
constexpr std::size_t min_points = 32;
constexpr std::size_t max_points = 1u << 20;
constexpr double matrix_tolerance = 1.0e-5;

constexpr bool correspondence_pairs = benchmark.find("corrs-") == 0;
constexpr bool source_index_pairs = benchmark.find("source-indices-") == 0;
constexpr bool both_index_pairs = benchmark.find("both-indices-") == 0;
constexpr bool indexed_pairs =
    correspondence_pairs || source_index_pairs || both_index_pairs;
constexpr bool conditioning_fallback =
    benchmark.find("-near-degenerate") != std::string_view::npos;
constexpr std::string_view geometry =
    conditioning_fallback ? "near-degenerate" : "ellipsoid";
constexpr bool target_indexed = correspondence_pairs || both_index_pairs;
constexpr std::string_view pairing = correspondence_pairs ? "corrs"
                                     : source_index_pairs ? "source-indices"
                                     : both_index_pairs   ? "both-indices"
                                                          : "whole";
constexpr std::string_view access_order =
    benchmark.find("-random") != std::string_view::npos  ? "random"
    : benchmark.find("-local") != std::string_view::npos ? "local"
                                                         : "contiguous";
constexpr bool source_has_normals = benchmark == "point-normal" || indexed_pairs;
constexpr std::string_view source_type =
    source_has_normals ? "PointNormal" : "PointXYZ";
constexpr std::string_view target_type =
    benchmark == "pointxyz-to-pointxyzinormal" ? "PointXYZINormal" : "PointNormal";

using Source = std::conditional_t<source_has_normals, pcl::PointNormal, pcl::PointXYZ>;
using Target = std::conditional_t<benchmark == "pointxyz-to-pointxyzinormal",
                                  pcl::PointXYZINormal,
                                  pcl::PointNormal>;
using SourceCloud = pcl::PointCloud<Source>;
using TargetCloud = pcl::PointCloud<Target>;
using Estimator =
    pcl::registration::TransformationEstimationPointToPlaneLLS<Source, Target>;

} // namespace

extern "C" __attribute__((noipa)) void
estimate_whole_cloud(const SourceCloud& source,
                     const TargetCloud& target,
                     Eigen::Matrix4f& matrix)
{
  const Estimator estimator;
  estimator.estimateRigidTransformation(source, target, matrix);
}

extern "C" __attribute__((noipa)) void
estimate_indexed_pairs(const SourceCloud& source,
                       const TargetCloud& target,
                       const pcl::Indices& source_indices,
                       const pcl::Indices& target_indices,
                       const pcl::Correspondences& correspondences,
                       Eigen::Matrix4f& matrix)
{
  const Estimator estimator;
  if constexpr (correspondence_pairs)
    estimator.estimateRigidTransformation(source, target, correspondences, matrix);
  else if constexpr (source_index_pairs)
    estimator.estimateRigidTransformation(source, source_indices, target, matrix);
  else if constexpr (both_index_pairs)
    estimator.estimateRigidTransformation(
        source, source_indices, target, target_indices, matrix);
  else
    estimator.estimateRigidTransformation(source, target, matrix);
}

namespace {

template <typename Point>
void
set_point(Point& point, const Eigen::Vector3f& position, const Eigen::Vector3f& normal)
{
  point.getVector3fMap() = position;
  if constexpr (pcl::traits::has_normal<Point>::value)
    point.getNormalVector3fMap() = normal;
}

// 保持点对几何相同，通过独立的原云存储位置改变两侧访问顺序。
void
set_indices(pcl::Indices& indices, std::size_t count, pcl::index_t start, unsigned seed)
{
  indices.resize(count);
  std::iota(indices.begin(), indices.end(), start);
  std::mt19937 random(seed);
  if constexpr (access_order == "random")
    std::shuffle(indices.begin(), indices.end(), random);
  else if constexpr (access_order == "local") {
    for (std::size_t i = 0; i < count; i += 32)
      std::shuffle(
          indices.begin() + i, indices.begin() + std::min(count, i + 32), random);
  }
}

struct Input {
  explicit Input(pcl::uindex_t size)
  : source(indexed_pairs ? size + size / 4 + 23 : size, 1)
  , target(target_indexed ? size + size / 2 + 41 : size, 1)
  {
    if constexpr (indexed_pairs)
      set_indices(source_indices, size, 11, 139);
    if constexpr (target_indexed)
      set_indices(target_indices, size, 17, 793);
    if constexpr (correspondence_pairs)
      correspondences.reserve(size);

    std::mt19937 random(52);
    auto fraction = [&] { return static_cast<float>(random() >> 8) * 0x1p-24f; };
    constexpr float full_turn = 6.283185307179586f;
    Eigen::Vector3f previous_position, previous_normal;
    for (std::size_t i = 0; i < size; ++i) {
      const float z = 2.0f * fraction() - 1.0f;
      const float angle = full_turn * fraction();
      const float radius = std::sqrt(1.0f - z * z);
      const float x = radius * std::cos(angle);
      const float y = radius * std::sin(angle);
      // 椭球三轴长度不同，目标法线约束平移和三个转轴。
      Eigen::Vector3f position(2.0f * x, 1.5f * y, z);
      Eigen::Vector3f normal = Eigen::Vector3f(x * 0.5f, y / 1.5f, z).normalized();
      if constexpr (conditioning_fallback) {
        // 有限但几乎相关的两列需要走完整普通回退，真实平移仍为 shift。
        const float sign = i % 2 == 0 ? 1.f : -1.f;
        const auto group = (i % 6) / 2;
        const std::array<Eigen::Vector3f, 3> positions{
            Eigen::Vector3f(0, 2048.f + sign, 0),
            sign * Eigen::Vector3f::UnitZ(),
            sign * Eigen::Vector3f::UnitX()};
        const std::array<Eigen::Vector3f, 3> normals{Eigen::Vector3f::UnitZ(),
                                                     Eigen::Vector3f::UnitX(),
                                                     Eigen::Vector3f::UnitY()};
        position = positions[group];
        normal = normals[group];
      }
      if constexpr (indexed_pairs) {
        // 每16对有一对复用上一对的几何。每32对复用源点号；
        // 对应表和双侧索引每16对复用目标点号，含多对一匹配。
        if (i % 16 == 15) {
          position = previous_position;
          normal = previous_normal;
          if (i % 32 == 31)
            source_indices[i] = source_indices[i - 1];
          if constexpr (target_indexed)
            target_indices[i] = target_indices[i - 1];
        }
        previous_position = position;
        previous_normal = normal;
        set_point(source[source_indices[i]], position, normal);
        if constexpr (target_indexed) {
          set_point(target[target_indices[i]], position + shift, normal);
          if constexpr (correspondence_pairs)
            correspondences.emplace_back(
                source_indices[i], target_indices[i], shift.squaredNorm());
        }
        else
          set_point(target[i], position + shift, normal);
      }
      else {
        set_point(source[i], position, normal);
        set_point(target[i], position + shift, normal);
      }
    }
  }

  void
  invoke()
  {
    if constexpr (indexed_pairs)
      estimate_indexed_pairs(
          source, target, source_indices, target_indices, correspondences, matrix);
    else
      estimate_whole_cloud(source, target, matrix);
  }

  double
  check_result() const
  {
    Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
    expected.topRightCorner<3, 1>() = shift;
    if (!matrix.allFinite() || matrix.row(3) != expected.row(3))
      throw std::runtime_error("expected a finite rigid transformation matrix");
    const double error = (matrix - expected).cwiseAbs().maxCoeff();
    if (error > matrix_tolerance)
      throw std::runtime_error(
          "matrix error exceeds the translation fixture's tolerance");
    return error;
  }

  SourceCloud source;
  TargetCloud target;
  pcl::Indices source_indices, target_indices;
  pcl::Correspondences correspondences;
  const Eigen::Vector3f shift{1.0f / 64, -1.0f / 32, 1.0f / 16};
  Eigen::Matrix4f matrix = Eigen::Matrix4f::Constant(-7);
};

std::size_t
parse_count(std::string_view text)
{
  std::size_t count{};
  const auto result = std::from_chars(text.data(), text.data() + text.size(), count);
  if (result.ec != std::errc{} || result.ptr != text.data() + text.size())
    throw std::invalid_argument("expected an unsigned integer");
  return count;
}

std::size_t
checked_vlen()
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

void
measure(std::size_t points,
        std::size_t iterations,
        std::size_t round,
        std::size_t warmup)
{
  const workbench::perf::HardwareTimer timer;
  checked_vlen();
  Input input(static_cast<pcl::uindex_t>(points));
  input.invoke();
  const double first_error = input.check_result();
  for (std::size_t i = 0; i < warmup; ++i)
    input.invoke();
  const auto elapsed = timer.elapsed_ns(iterations, [&] { input.invoke(); });
  const double error = std::max(first_error, input.check_result());
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");

  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << points << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"pairing\":\"" << pairing
            << "\",\"order\":\"" << access_order << '"' << ",\"geometry\":\""
            << geometry << '"' << ",\"source_points\":" << input.source.size()
            << ",\"target_points\":" << input.target.size() << ",\"source_type\":\""
            << source_type << "\",\"target_type\":\"" << target_type << '"'
            << ",\"source_record_bytes\":" << sizeof(Source)
            << ",\"target_record_bytes\":" << sizeof(Target)
            << ",\"valid_pairs\":" << points
            << ",\"source_repeats\":" << (indexed_pairs ? points / 32 : 0)
            << ",\"target_repeats\":" << (target_indexed ? points / 16 : 0)
            << ",\"max_abs_matrix_error\":"
            << std::setprecision(std::numeric_limits<double>::max_digits10) << error
            << "}\n";
}

} // namespace

int
main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    checked_vlen();
    for (const auto points : {63u, 64u, 65u, 257u, 8195u, 65536u, 262144u}) {
      Input input(points);
      input.invoke();
      std::cout << "benchmark=" << benchmark << " method=" << method
                << " points=" << points << " source_points=" << input.source.size()
                << " target_points=" << input.target.size() << " pairing=" << pairing
                << " order=" << access_order << " geometry=" << geometry
                << " matrix_max_abs_error=" << input.check_result() << '\n';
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
    if (points < min_points || points > max_points || iterations == 0 || round == 0)
      throw std::invalid_argument(
          "expected 32..1048576 pairs and positive iterations and round");
    measure(points, iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  std::cerr << "usage: bench_" << benchmark << " --check | --vlen | --measure "
            << method << " points iterations round warmup\n";
  return 2;
} catch (const std::invalid_argument& error) {
  std::cerr << error.what() << '\n';
  return 2;
} catch (const std::exception& error) {
  std::cerr << error.what() << '\n';
  return 1;
}
