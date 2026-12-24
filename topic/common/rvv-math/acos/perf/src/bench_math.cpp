// 从根运行 make perf-check 或 make board-benchmark TOPIC=common/rvv-math/acos BENCH=acos|acute。
// 输入为固定种子的 float32 列。输出为校验信息或一条按轮硬件计时 JSON。
#include <acos.hpp>
#include <perf/timer.hpp>

#include <algorithm>
#include <cfenv>
#include <charconv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using namespace workbench::rvv_math;

constexpr bool acute = MATH_BENCH_ACUTE;
constexpr std::string_view benchmark = acute ? "acute" : "acos";
constexpr std::uint64_t initial_hash = 14695981039346656037ull;

std::uint64_t hash_float(std::uint64_t hash, float value)
{
  return (hash ^ bits(value)) * 1099511628211ull;
}

#ifdef MATH_STAGGERED_COLUMNS
constexpr bool staggered = true;
static_assert(acute);
#else
constexpr bool staggered = false;
#endif

// 七列连续数组，列内没有填充。按 4 KiB 页内偏移错开 14 条 64 字节缓存行。
// 这是 Jupiter 的可复测布局，不是调用方的对齐要求。
constexpr std::size_t page_bytes = 4096;
constexpr std::size_t page_floats = page_bytes / sizeof(float);
constexpr std::size_t step_floats = 14 * 64 / sizeof(float);
constexpr std::size_t column_stride(std::size_t n)
{
  return ((n + page_floats - 1 - step_floats) / page_floats) * page_floats + step_floats;
}
static_assert(column_stride(224) == 224 && column_stride(225) == 1248);

class Fixture {
public:
  explicit Fixture(std::size_t count) : size_(count)
  {
    std::array<float*, 6> columns{};
    if constexpr (staggered) {
      const auto stride = column_stride(count);
      const auto elements = 6 * stride + count;
      storage_.resize(elements + page_floats - 1);
      void* start = storage_.data();
      auto space = storage_.size() * sizeof(float);
      if (!std::align(page_bytes, elements * sizeof(float), start, space))
        throw std::logic_error("cannot align acute benchmark storage");
      out_ = static_cast<float*>(start);
      for (std::size_t j = 0; j < columns.size(); ++j)
        columns[j] = out_ + (j + 1) * stride;
    } else {
      storage_.resize(count);
      out_ = storage_.data();
      for (std::size_t j = 0; j < (acute ? 6u : 1u); ++j) {
        separate_[j].resize(count);
        columns[j] = separate_[j].data();
      }
    }
    for (std::size_t j = 0; j < columns.size(); ++j)
      input_.column[j] = columns[j];

    std::mt19937 random(0x261126u);
    const auto uniform = [&] { return static_cast<float>(random() >> 8u) * 0x1p-24f; };
    if constexpr (!acute) {
      std::generate_n(columns[0], count, uniform);
      const auto anchors = std::array{0.0f, 1.0f, 0.999f, std::nextafter(1.0f, 0.0f), 0.5f, 0.25f};
      std::copy_n(anchors.begin(), std::min(count, anchors.size()), columns[0]);
    } else {
      for (std::size_t i = 0; i < count; ++i) {
        for (std::size_t j : {0u, 3u}) {
          const double x = 2.0 * uniform() - 1, y = 2.0 * uniform() - 1, z = 2.0 * uniform() - 1;
          const double norm = std::sqrt(x*x + y*y + z*z);
          if (norm == 0)
            throw std::runtime_error("zero length benchmark direction");
          columns[j][i] = static_cast<float>(x/norm);
          columns[j+1][i] = static_cast<float>(y/norm);
          columns[j+2][i] = static_cast<float>(z/norm);
        }
      }
    }
    x_.resize(count);
    ref_.resize(count);
    for (std::size_t i = 0; i < count; ++i) {
      const auto& c = input_.column;
      x_[i] = acute ? clamped_dot(c[0][i], c[1][i], c[2][i], c[3][i], c[4][i], c[5][i]) : c[0][i];
      ref_[i] = std::acos(static_cast<double>(x_[i]));
    }
  }

  void invoke(Operation run)
  {
    run(input_, out_, size_);
  }

  struct Check { double error; std::uint64_t output_hash; };

  Check check(const Approximation& candidate) const
  {
    Check result{0.0, initial_hash};
    for (std::size_t i = 0; i < size_; ++i) {
      const auto actual = out_[i];
      const auto error = std::abs(static_cast<double>(actual) - ref_[i]);
      const float fma = candidate.method == Method::compiler_auto_vec ?
          static_cast<float>(ref_[i]) : scalar_acos(candidate.method, x_[i]);
      if (!std::isfinite(actual) || error > candidate.limit || bits(actual) != bits(fma))
        throw std::runtime_error("output check failed for " + std::string(candidate.name) +
                                 " at index " + std::to_string(i) + " x_bits " +
                                 std::to_string(bits(x_[i])) + " actual_bits " +
                                 std::to_string(bits(actual)) + " expected_bits " +
                                 std::to_string(bits(fma)));
      result.error = std::max(result.error, error);
      result.output_hash = hash_float(result.output_hash, actual);
    }
    return result;
  }

  std::uint64_t input_hash() const
  {
    std::uint64_t hash = initial_hash;
    for (std::size_t j = 0; j < (acute ? 6u : 1u); ++j)
      for (std::size_t i = 0; i < size_; ++i)
        hash = hash_float(hash, input_.column[j][i]);
    return hash;
  }

  std::size_t stride() const
  {
    if constexpr (staggered)
      return static_cast<std::size_t>(input_.column[0] - out_);
    return 0;
  }

  std::size_t offset() const
  {
    return reinterpret_cast<std::uintptr_t>(out_) % page_bytes;
  }

private:
  std::size_t size_;
  std::array<std::vector<float>, 6> separate_;
  std::vector<float> storage_;
  float* out_;
  Input input_;
  std::vector<float> x_;
  std::vector<double> ref_;
};

std::size_t unsigned_count(std::string_view text)
{
  std::size_t value = 0;
  const auto end = text.data() + text.size();
  const auto parsed = std::from_chars(text.data(), end, value);
  if (parsed.ec != std::errc{} || parsed.ptr != end)
    throw std::invalid_argument("expected an unsigned integer");
  return value;
}

bool compiled_for(const Approximation& candidate)
{
#if defined(__RVV10__)
  return candidate.method != Method::compiler_auto_vec;
#else
  return candidate.method == Method::compiler_auto_vec;
#endif
}

void measure(const Approximation& candidate, std::size_t n, std::size_t iterations,
             std::size_t round, std::size_t warmup)
{
  const workbench::perf::HardwareTimer timer;
  vector_lanes();
  if (n < 1 || n > (1u << 22u) || iterations == 0 || round == 0)
    throw std::invalid_argument("expected 1..4194304 elements, positive iterations and round");
  Fixture fixture(n);
  const auto run = operation(candidate.method, acute);
  const auto invoke = [&] { fixture.invoke(run); };
  invoke();
  fixture.check(candidate);
  for (std::size_t i = 0; i < warmup; ++i)
    invoke();
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
  const auto [error, checksum] = fixture.check(candidate);
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");

  std::cout << std::setprecision(std::numeric_limits<double>::max_digits10)
            << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << candidate.name
            << "\",\"points\":" << n << ",\"round\":" << round << ",\"iterations\":" << iterations
            << ",\"warmup\":" << warmup << ",\"total_ns\":" << elapsed
            << ",\"max_abs_rad\":" << error << ",\"input_checksum\":" << fixture.input_hash()
            << ",\"checksum\":" << checksum;
  if constexpr (acute)
    std::cout << ",\"layout\":\"" << (staggered ? "staggered" : "independent")
              << "\",\"stride_floats\":" << fixture.stride()
              << ",\"output_offset\":" << fixture.offset();
  std::cout << "}\n";
}

} // namespace

int main(int argc, char** argv)
try {
  if (std::fegetround() != FE_TONEAREST)
    throw std::runtime_error("benchmark requires FE_TONEAREST");
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--vlen") {
    std::cout << vector_lanes() * sizeof(float) * 4 << '\n';
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 2 && option == "--check") {
    const auto lanes = vector_lanes();
    std::vector<std::size_t> sizes{lanes-1, lanes, lanes+1, 4099};
    if constexpr (acute)
      sizes.insert(sizes.end(), {224, 225, 4096, 16384});
    for (const auto n : sizes) {
      Fixture fixture(n);
      if constexpr (staggered) {
        if (fixture.offset() || fixture.stride() < n || fixture.stride() - n >= page_floats ||
            fixture.stride() % page_floats != step_floats)
          throw std::logic_error("invalid acute benchmark layout");
      }
      for (const auto& candidate : approximations) {
        if (!compiled_for(candidate))
          continue;
        fixture.invoke(operation(candidate.method, acute));
        const auto [error, checksum] = fixture.check(candidate);
        std::cout << "benchmark=" << benchmark << " method=" << candidate.name << " n=" << n
                  << " max_abs_rad=" << error << " input_checksum=" << fixture.input_hash()
                  << " checksum=" << checksum << '\n';
      }
    }
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 7 && option == "--measure") {
    const auto method = std::find_if(approximations.begin(), approximations.end(), [&](const auto& candidate) {
      return compiled_for(candidate) && candidate.name == argv[2];
    });
    if (method == approximations.end())
      throw std::invalid_argument("unknown method for this executable");
    measure(*method, unsigned_count(argv[3]), unsigned_count(argv[4]),
            unsigned_count(argv[5]), unsigned_count(argv[6]));
    return std::cout.good() ? 0 : 1;
  }
  throw std::invalid_argument("expected --check, --vlen or --measure METHOD N ITERATIONS ROUND WARMUP");
} catch (const std::exception& error) {
  std::cerr << benchmark << ": " << error.what() << '\n';
  return 1;
}
// 文件说明见 doc/mirror/topic/common/rvv-math/acos/perf/src/bench_math.cpp.md。
