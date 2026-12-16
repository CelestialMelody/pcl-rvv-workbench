// 生成稠密 PointXYZ 并调用整云矩阵接口。--check 核对输出，--measure 在目标板计时。
// 从 make perf-check 或 make board-benchmark 运行。
// 文件说明见 doc/mirror/topic/common/transforms/transform-point-cloud/perf/src/bench_transform.cpp.md。
#include <pcl/point_types.h>
#include <pcl/common/transforms.h>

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

using Cloud = pcl::PointCloud<pcl::PointXYZ>;

extern "C" __attribute__((noipa)) void
transform_cloud_call(const Cloud& source, Cloud& destination, const Eigen::Matrix4f& transform,
                     bool copy_all_fields)
{
  pcl::transformPointCloud(source, destination, transform, copy_all_fields);
}

namespace {

constexpr std::string_view benchmark = TRANSFORM_BENCHMARK;
constexpr bool in_place = benchmark == "in-place";
constexpr bool copy_all_fields = benchmark != "coordinates-only";
#if defined(__RVV10__)
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif
constexpr std::size_t max_points = 1u << 22;
// 每行四项的绝对值之和不超过 20*sqrt(3)+3。该界限覆盖 7 次 float 舍入。
constexpr double coordinate_tolerance = 2.0e-5;

Eigen::Matrix4f
make_transform()
{
  Eigen::Affine3f rigid = Eigen::Affine3f::Identity();
  rigid.translation() = Eigen::Vector3f(0.25f, -1.5f, 3.0f);
  rigid.linear() = (Eigen::AngleAxisf(0.31f, Eigen::Vector3f::UnitX()) *
                    Eigen::AngleAxisf(-0.17f, Eigen::Vector3f::UnitY()) *
                    Eigen::AngleAxisf(0.09f, Eigen::Vector3f::UnitZ())).toRotationMatrix();
  return rigid.matrix();
}

struct Input {
  explicit Input(pcl::uindex_t points) : source(points, 1), destination(points, 1)
  {
    std::mt19937 random(42);
    std::uniform_real_distribution<float> coordinate(-20.0f, 20.0f);
    for (auto& point : source) {
      point.x = coordinate(random);
      point.y = coordinate(random);
      point.z = coordinate(random);
    }
  }

  void invoke()
  {
    if constexpr (in_place) {
      // 每次从同一输入出发。恢复输入的赋值也计时。
      destination = source;
      transform_cloud_call(destination, destination, transform, copy_all_fields);
    }
    else {
      transform_cloud_call(source, destination, transform, copy_all_fields);
    }
  }

  double check_result() const
  {
    if (destination.size() != source.size() || destination.width != source.width ||
        destination.height != source.height || destination.is_dense != source.is_dense)
      throw std::runtime_error("output cloud shape or density differs from the input");

    double max_error = 0;
    for (std::size_t i = 0; i < source.size(); ++i) {
      const auto& point = source[i];
      for (Eigen::Index axis = 0; axis < 3; ++axis) {
        const double expected = static_cast<double>(transform(axis, 0)) * point.x +
                                static_cast<double>(transform(axis, 1)) * point.y +
                                static_cast<double>(transform(axis, 2)) * point.z +
                                static_cast<double>(transform(axis, 3));
        const double error = std::abs(destination[i].data[axis] - expected);
        if (!(error <= coordinate_tolerance))
          throw std::runtime_error("coordinate error exceeds the bound at point " + std::to_string(i));
        max_error = std::max(max_error, error);
      }
      if (destination[i].data[3] != 1.0f)
        throw std::runtime_error("unexpected fourth component at point " + std::to_string(i));
    }
    return max_error;
  }

  Cloud source, destination;
  const Eigen::Matrix4f transform = make_transform();
};

std::size_t
parse_count(std::string_view text)
{
  std::size_t value = 0;
  const char* end = text.data() + text.size();
  const auto result = std::from_chars(text.data(), end, value);
  if (result.ec != std::errc{} || result.ptr != end)
    throw std::invalid_argument("expected an unsigned integer");
  return value;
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
  const auto error_before = input.check_result();
  for (std::size_t i = 0; i < warmup; ++i)
    input.invoke();
  const auto elapsed = timer.elapsed_ns(iterations, [&] { input.invoke(); });
  const auto max_error = std::max(error_before, input.check_result());
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");

  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << points << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"checked_points\":" << input.destination.size()
            << std::setprecision(std::numeric_limits<double>::max_digits10)
            << ",\"max_abs_coordinate_error\":" << max_error << "}\n";
}

} // namespace

int
main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    for (const auto points : {1u, 15u, 16u, 17u, 33u, 128u, 1024u, 8192u}) {
      Input input(points);
      input.invoke();
      std::cout << "benchmark=" << benchmark << " method=" << method << " points=" << points
                << " max_abs_coordinate_error=" << input.check_result() << '\n';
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
    if (points == 0 || points > max_points || iterations == 0 || round == 0)
      throw std::invalid_argument("expected 1..4194304 points and positive iterations and round");
    measure(points, iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  throw std::invalid_argument("expected --check, --vlen or --measure METHOD POINTS ITERATIONS ROUND WARMUP");
}
catch (const std::exception& error) {
  std::cerr << "transform benchmark: " << error.what() << '\n';
  return 1;
}
