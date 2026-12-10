// 对当前 PCL 的加权入口做正确性检查或实板测量。输出为检查信息或一行 JSON 样本。
// 从工作台根使用 make perf-check 或 make board-benchmark TOPIC=features/fpfh。
#include "weighting_data.hpp"

#include <perf/timer.hpp>

#include <charconv>
#include <iomanip>
#include <iostream>
#include <string_view>

namespace {
constexpr std::string_view benchmark = "weighted_spfh";
#if defined(__RVV10__)
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif

std::size_t
count(std::string_view text)
{
  std::size_t value = 0;
  const auto end = text.data() + text.size();
  const auto parsed = std::from_chars(text.data(), end, value);
  if (parsed.ec != std::errc{} || parsed.ptr != end)
    throw std::invalid_argument("expected an unsigned integer");
  return value;
}

#if defined(__riscv_vector)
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
#endif

double
check(int neighbors)
{
  const fpfh::WeightingData input(neighbors);
  fpfh::Estimator estimator;
  Eigen::VectorXf output;
  estimator.weightPointSPFHSignature(input.histograms[0], input.histograms[1], input.histograms[2],
                                     input.rows, input.distances, output);
  return fpfh::checked_error(output, input.reference());
}

void
measure(int neighbors, std::size_t iterations, std::size_t round, std::size_t warmup)
{
  const workbench::perf::HardwareTimer timer;
#if defined(__riscv_vector)
  checked_vlen();
#endif
  const fpfh::WeightingData input(neighbors);
  const auto expected = input.reference();
  fpfh::Estimator estimator;
  Eigen::VectorXf output(3 * fpfh::bins);
  const auto invoke = [&] {
    estimator.weightPointSPFHSignature(input.histograms[0], input.histograms[1], input.histograms[2],
                                       input.rows, input.distances, output);
  };

  invoke();
  const double before = fpfh::checked_error(output, expected);
  for (std::size_t i = 0; i < warmup; ++i)
    invoke();
  // 包括生产入口内的校验、清零、加权和归一化。数据生成和检查在区间外。
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
  const double after = fpfh::checked_error(output, expected);
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");

  // 共用样本格式的 points 字段在本主题中表示邻居条目数，含零距离项。
  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << neighbors << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"max_abs_error\":" << std::setprecision(9)
            << std::max(before, after) << "}\n";
}
} // namespace

int
main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    for (const int neighbors : {1, 8, 16, 32, 64}) {
      const double error = check(neighbors);
      std::cout << "method=" << method << " neighbors=" << neighbors
                << " max_abs_error=" << error << '\n';
    }
    return std::cout.good() ? 0 : 1;
  }
#if defined(__RVV10__)
  if (argc == 2 && option == "--vlen") {
    std::cout << checked_vlen() << '\n';
    return std::cout.good() ? 0 : 1;
  }
#endif
  if (argc == 7 && option == "--measure" && method == argv[2]) {
    const auto neighbors = count(argv[3]);
    const auto iterations = count(argv[4]);
    const auto round = count(argv[5]);
    const auto warmup = count(argv[6]);
    if (neighbors == 0 || neighbors > fpfh::max_neighbors || iterations == 0 || round == 0)
      throw std::invalid_argument("expected 1..4096 neighbors and positive iterations and round");
    measure(static_cast<int>(neighbors), iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  const bool help = argc == 2 && option == "--help";
  auto& stream = help ? std::cout : std::cerr;
  stream << "Usage: bench_weighted_spfh --check | --measure " << method
         << " NEIGHBORS ITERATIONS ROUND WARMUP\n";
  return help ? 0 : 2;
}
catch (const std::exception& error) {
  std::cerr << "bench_weighted_spfh: " << error.what() << '\n';
  return 1;
}
