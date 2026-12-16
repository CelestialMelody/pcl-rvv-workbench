// 从 make perf-check 或 make board-benchmark 运行。生成已配对的点云，
// 核对已知平移，再对整云公开接口计时。
// 文件说明见 doc/mirror/topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/src/bench_lls.cpp.md。
#include <pcl/point_types.h>
#include <pcl/registration/transformation_estimation_point_to_plane_lls.h>

#include <perf/timer.hpp>

#include <algorithm>
#include <charconv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string_view>
#include <type_traits>

namespace {

constexpr std::string_view benchmark = LLS_BENCHMARK;
#if defined(__RVV10__)
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif
constexpr std::size_t min_points = 32;
constexpr std::size_t max_points = 1u << 20;
constexpr double matrix_tolerance = 1.0e-5;

using Source = std::conditional_t<benchmark == "point-normal", pcl::PointNormal, pcl::PointXYZ>;
using Target = std::conditional_t<benchmark == "pointxyz-to-pointxyzinormal",
                                  pcl::PointXYZINormal, pcl::PointNormal>;
using SourceCloud = pcl::PointCloud<Source>;
using TargetCloud = pcl::PointCloud<Target>;
using Estimator = pcl::registration::TransformationEstimationPointToPlaneLLS<Source, Target>;

} // namespace

extern "C" __attribute__((noipa)) void
estimate_whole_cloud(const SourceCloud& source, const TargetCloud& target, Eigen::Matrix4f& matrix)
{
  const Estimator estimator;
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

struct Input {
  explicit Input(pcl::uindex_t size) : source(size, 1), target(size, 1)
  {
    std::mt19937 random(52);
    auto fraction = [&] { return static_cast<float>(random() >> 8) * 0x1p-24f; };
    constexpr float full_turn = 6.283185307179586f;
    for (std::size_t i = 0; i < size; ++i) {
      const float z = 2.0f * fraction() - 1.0f;
      const float angle = full_turn * fraction();
      const float radius = std::sqrt(1.0f - z * z);
      const float x = radius * std::cos(angle);
      const float y = radius * std::sin(angle);
      // 椭球三轴长度不同，目标法线约束平移和三个转轴。
      const Eigen::Vector3f position(2.0f * x, 1.5f * y, z);
      const Eigen::Vector3f normal = Eigen::Vector3f(x * 0.5f, y / 1.5f, z).normalized();
      set_point(source[i], position, normal);
      set_point(target[i], position + shift, normal);
    }
  }

  void invoke()
  {
    estimate_whole_cloud(source, target, matrix);
  }

  double check_result() const
  {
    Eigen::Matrix4f expected = Eigen::Matrix4f::Identity();
    expected.topRightCorner<3, 1>() = shift;
    if (!matrix.allFinite() || matrix.row(3) != expected.row(3))
      throw std::runtime_error("expected a finite rigid transformation matrix");
    const double error = (matrix - expected).cwiseAbs().maxCoeff();
    if (error > matrix_tolerance)
      throw std::runtime_error("matrix error exceeds the translation fixture's tolerance");
    return error;
  }

  SourceCloud source;
  TargetCloud target;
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
measure(std::size_t points, std::size_t iterations, std::size_t round, std::size_t warmup)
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
            << ",\"total_ns\":" << elapsed
            << ",\"max_abs_matrix_error\":" << std::setprecision(
                std::numeric_limits<double>::max_digits10) << error << "}\n";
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
      std::cout << "benchmark=" << benchmark << " method=" << method << " points=" << points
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
      throw std::invalid_argument("expected 32..1048576 pairs and positive iterations and round");
    measure(points, iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  std::cerr << "usage: bench_" << benchmark
            << " --check | --vlen | --measure " << method << " points iterations round warmup\n";
  return 2;
}
catch (const std::invalid_argument& error) {
  std::cerr << error.what() << '\n';
  return 2;
}
catch (const std::exception& error) {
  std::cerr << error.what() << '\n';
  return 1;
}
