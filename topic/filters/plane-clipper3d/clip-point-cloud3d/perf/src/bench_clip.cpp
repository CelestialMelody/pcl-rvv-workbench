// 测量预分配输出的整云平面裁剪。输入为按规模和保留率构造的 PointXYZ 点云。
// make perf-check 核对完整下标序列，实板 --measure 写出一条 JSON 样本。
// 说明：doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/perf/src/bench_clip.cpp.md
#include <pcl/filters/plane_clipper3D.h>
#include <pcl/point_types.h>

#include "perf/timer.hpp"

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string_view>

using Cloud = pcl::PointCloud<pcl::PointXYZ>;
using Clipper = pcl::PlaneClipper3D<pcl::PointXYZ>;

extern "C" __attribute__((noipa)) void
clip_point_cloud_call(const Clipper& clipper, const Cloud& cloud, pcl::Indices& clipped)
{
  clipper.Clipper::clipPointCloud3D(cloud, clipped);
}

namespace {
#ifdef __RVV10__
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif

#if PLANE_CLIP_HIGH_RETENTION
constexpr char benchmark[] = "high-retention";
constexpr unsigned min_level = 1;
#else
constexpr char benchmark[] = "balanced";
constexpr unsigned min_level = 4;
#endif
constexpr std::size_t max_points = 1u << 20;

unsigned level_at(std::size_t index)
{
  // 每八点恰好遍历八个高度。轮换块内顺序，使连续相同点不是测量前提。
  const auto block = static_cast<std::uint32_t>(index / 8);
  const std::uint32_t rotation = (block * std::uint32_t{2654435761}) >> 29;
  return (5 * static_cast<unsigned>(index % 8) + rotation) % 8;
}

struct Input {
  explicit Input(std::size_t points)
  {
    cloud.resize(points);
    expected.reserve(points);
    clipped.reserve(points);
    for (std::size_t index = 0; index < points; ++index) {
      const unsigned level = level_at(index);
      const float y = static_cast<float>(static_cast<int>(index % 47) - 23) / 16;
      const float z = static_cast<float>(static_cast<int>(index % 61) - 30) / 16;
      // 这些二进制分数能精确表示，x+y/2-z/4 等于 level/8。
      cloud[index] = pcl::PointXYZ(static_cast<float>(level) / 8 - y / 2 + z / 4, y, z);
      if (level >= min_level)
        expected.push_back(static_cast<pcl::index_t>(index));
    }
  }

  void invoke()
  {
    clipped.clear();
    clip_point_cloud_call(clipper, cloud, clipped);
  }

  void check_result() const
  {
    if (clipped != expected)
      throw std::runtime_error("clipped indices differ from the ordered expected indices");
  }

  Cloud cloud;
  Clipper clipper{Eigen::Vector4f(1.0f, 0.5f, -0.25f, -static_cast<float>(min_level) / 8)};
  pcl::Indices expected, clipped;
};

std::size_t parse_count(std::string_view text)
{
  std::size_t count = 0;
  const char* end = text.data() + text.size();
  const auto result = std::from_chars(text.data(), end, count);
  if (result.ec != std::errc{} || result.ptr != end)
    throw std::invalid_argument("expected an unsigned integer");
  return count;
}

#if defined(__riscv_vector)
std::size_t checked_vlen()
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

void measure(std::size_t points, std::size_t iterations, std::size_t round, std::size_t warmup)
{
  const workbench::perf::HardwareTimer timer;
#if defined(__riscv_vector)
  checked_vlen();
#endif
  Input input(points);
  input.invoke();
  input.check_result();
  for (std::size_t i = 0; i < warmup; ++i)
    input.invoke();

  // 区间包含清空逻辑长度、公开裁剪、输出写入和长度累加。
  std::size_t count_sum = 0;
  const auto elapsed = timer.elapsed_ns(iterations, [&] {
    input.invoke();
    count_sum += input.clipped.size();
  });
  input.check_result();
  if (elapsed <= 0 || count_sum != input.expected.size() * iterations)
    throw std::runtime_error("invalid elapsed time or total retained count");

  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << points << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"retained\":" << input.clipped.size()
            << ",\"count_sum\":" << count_sum << "}\n";
}
} // namespace

int main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    for (const auto points : {1, 63, 64, 65, 513, 65536, 1048576}) {
      Input input(points);
      input.invoke();
      input.check_result();
      std::cout << "benchmark=" << benchmark << " method=" << method << " points=" << points
                << " retained=" << input.clipped.size() << '\n';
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
    const auto points = parse_count(argv[3]);
    const auto iterations = parse_count(argv[4]);
    const auto round = parse_count(argv[5]);
    const auto warmup = parse_count(argv[6]);
    if (points == 0 || points > max_points || iterations == 0 || round == 0 ||
        iterations > std::numeric_limits<std::size_t>::max() / points)
      throw std::invalid_argument("expected 1..1048576 points and positive iterations and round");
    measure(points, iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  throw std::invalid_argument("expected --check, --vlen or --measure METHOD N ITERATIONS ROUND WARMUP");
}
catch (const std::exception& error) {
  std::cerr << "plane clipping benchmark: " << error.what() << '\n';
  return 1;
}
