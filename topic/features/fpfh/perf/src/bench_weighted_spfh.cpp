// 文件说明：doc/mirror/topic/features/fpfh/perf/src/bench_weighted_spfh.cpp.md
// 对当前 PCL 的加权入口做正确性检查或实板测量。输出为检查信息或一行 JSON 样本。
// 从工作台根使用 make perf-check 或 make board-benchmark TOPIC=features/fpfh。
#include "weighting_data.hpp"

#include <pcl/features/impl/fpfh.hpp>
#include <perf/timer.hpp>

#include <charconv>
#include <iomanip>
#include <iostream>
#include <string_view>

// 与历史测量保持相同的公开调用边界。普通侧若内联，会直接调用普通成员。
template __attribute__((visibility("hidden"), noipa)) void
fpfh::Estimator::weightPointSPFHSignature(
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const pcl::Indices&,
    const std::vector<float>&,
    Eigen::VectorXf&);

#if defined(__RVV10__)
// 单独保留回退成员，供反汇编检查。
template __attribute__((visibility("hidden"))) void
fpfh::Estimator::weightPointSPFHSignatureStandard(
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const Eigen::MatrixXf&,
    const pcl::Indices&,
    const std::vector<float>&,
    Eigen::VectorXf&);
#endif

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

struct Profile {
  fpfh::BinCounts bins = fpfh::default_bins;
  fpfh::RowOrder order = fpfh::RowOrder::reverse_odd;
  std::string_view name = "reverse-odd";
};

Profile
parse_profile(char** args)
{
  Profile profile;
  for (std::size_t i = 0; i < profile.bins.size(); ++i) {
    const auto bins = count(args[i]);
    if (bins == 0 || bins > 256)
      throw std::invalid_argument("expected 1..256 bins in each segment");
    profile.bins[i] = static_cast<int>(bins);
  }
  profile.name = args[3];
  if (profile.name == "sequential")
    profile.order = fpfh::RowOrder::sequential;
  else if (profile.name == "scattered")
    profile.order = fpfh::RowOrder::scattered;
  else if (profile.name != "reverse-odd")
    throw std::invalid_argument("expected sequential, scattered or reverse-odd row order");
  return profile;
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

struct Errors {
  fpfh::BinError ideal;
  fpfh::BinError standard;
};

Errors
check(int neighbors, const Profile& profile)
{
  const fpfh::WeightingData input(neighbors, profile.bins, profile.order);
  fpfh::Estimator estimator;
  Eigen::VectorXf output;
  estimator.weightPointSPFHSignature(input.histograms[0], input.histograms[1], input.histograms[2],
                                     input.rows, input.distances, output);
  const double standard_tolerance = profile.bins == fpfh::default_bins ?
      fpfh::bin_tolerance : fpfh::variable_bin_tolerance;
  return {fpfh::checked_error(output, input.reference(), fpfh::bin_tolerance),
          fpfh::checked_error(output,
              fpfh::standard_reference(input.histograms, input.rows, input.distances),
              standard_tolerance)};
}

void
measure(int neighbors, std::size_t iterations, std::size_t round, std::size_t warmup,
        const Profile& profile)
{
  const workbench::perf::HardwareTimer timer;
#if defined(__riscv_vector)
  checked_vlen();
#endif
  const fpfh::WeightingData input(neighbors, profile.bins, profile.order);
  const auto expected = input.reference();
  const auto expected_standard = fpfh::standard_reference(input.histograms, input.rows, input.distances);
  const double standard_tolerance = profile.bins == fpfh::default_bins ?
      fpfh::bin_tolerance : fpfh::variable_bin_tolerance;
  fpfh::Estimator estimator;
  Eigen::VectorXf output(expected.size());
  const auto invoke = [&] {
    estimator.weightPointSPFHSignature(input.histograms[0], input.histograms[1], input.histograms[2],
                                       input.rows, input.distances, output);
  };

  invoke();
  const auto before = fpfh::checked_error(output, expected, fpfh::bin_tolerance);
  const auto before_standard = fpfh::checked_error(output, expected_standard, standard_tolerance);
  for (std::size_t i = 0; i < warmup; ++i)
    invoke();
  // 包括生产入口内的校验、清零、加权和归一化。数据生成和检查在区间外。
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
  const auto after = fpfh::checked_error(output, expected, fpfh::bin_tolerance);
  const auto after_standard = fpfh::checked_error(output, expected_standard, standard_tolerance);
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");

  const auto& ideal = before.maximum >= after.maximum ? before : after;
  const auto& standard = before_standard.maximum >= after_standard.maximum ? before_standard : after_standard;
  // 共用样本格式的 points 字段在本主题中表示邻居条目数，含零距离项。
  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << neighbors << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"bins\":[" << profile.bins[0] << ','
            << profile.bins[1] << ',' << profile.bins[2] << "],\"row_order\":\"" << profile.name
            << "\",\"max_abs_error\":" << std::setprecision(9) << ideal.maximum
            << ",\"max_abs_error_bin\":" << ideal.bin
            << ",\"max_abs_standard_error\":" << standard.maximum
            << ",\"max_abs_standard_error_bin\":" << standard.bin << "}\n";
}
} // namespace

int
main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if ((argc == 2 || argc == 6) && option == "--check") {
    const auto profile = argc == 6 ? parse_profile(argv + 2) : Profile{};
    const std::vector<int> sizes = argc == 6 ? std::vector<int>{1, 4, 8, 16, 32, 64, 128, 256, 512} :
                                             std::vector<int>{1, 8, 16, 32, 64};
    for (const int neighbors : sizes) {
      const auto error = check(neighbors, profile);
      std::cout << "method=" << method << " neighbors=" << neighbors
                << " bins=" << profile.bins[0] << '/' << profile.bins[1] << '/' << profile.bins[2]
                << " row_order=" << profile.name << " max_abs_error=" << error.ideal.maximum
                << " bin=" << error.ideal.bin << " max_abs_standard_error=" << error.standard.maximum
                << " standard_bin=" << error.standard.bin << '\n';
    }
    return std::cout.good() ? 0 : 1;
  }
#if defined(__RVV10__)
  if (argc == 2 && option == "--vlen") {
    std::cout << checked_vlen() << '\n';
    return std::cout.good() ? 0 : 1;
  }
#endif
  if ((argc == 7 || argc == 11) && option == "--measure" && method == argv[2]) {
    const auto neighbors = count(argv[3]);
    const auto iterations = count(argv[4]);
    const auto round = count(argv[5]);
    const auto warmup = count(argv[6]);
    if (neighbors == 0 || neighbors > fpfh::max_neighbors || iterations == 0 || round == 0)
      throw std::invalid_argument("expected 1..4096 neighbors and positive iterations and round");
    const auto profile = argc == 11 ? parse_profile(argv + 7) : Profile{};
    measure(static_cast<int>(neighbors), iterations, round, warmup, profile);
    return std::cout.good() ? 0 : 1;
  }
  const bool help = argc == 2 && option == "--help";
  auto& stream = help ? std::cout : std::cerr;
  stream << "Usage: bench_weighted_spfh --check [B1 B2 B3 ORDER] | --measure " << method
         << " NEIGHBORS ITERATIONS ROUND WARMUP [B1 B2 B3 ORDER]\n";
  return help ? 0 : 2;
}
catch (const std::exception& error) {
  std::cerr << "bench_weighted_spfh: " << error.what() << '\n';
  return 1;
}
