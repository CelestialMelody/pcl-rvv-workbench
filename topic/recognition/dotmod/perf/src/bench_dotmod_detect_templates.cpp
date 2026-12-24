// 用合成量化图检查并测量 pcl::DOTMOD::detectTemplates()。
// 输出为非计时检查信息或一行实板 JSON 样本。从工作台根运行
// make perf-check TOPIC=recognition/dotmod 或 make board-benchmark TOPIC=recognition/dotmod。
#include <pcl/recognition/dotmod.h>

#include <perf/timer.hpp>

#include <array>
#include <charconv>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr std::string_view benchmark = "dotmod_detect_templates";
#if defined(__RVV10__)
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif

#define DOTMOD_STRING_IMPL(x) #x
#define DOTMOD_STRING(x) DOTMOD_STRING_IMPL(x)
#ifdef __RVV10__
constexpr std::string_view group = DOTMOD_STRING(DOTMOD_GROUP);
#else
constexpr std::string_view group = "plain";
#endif
constexpr std::size_t template_count = 8;
constexpr std::size_t modality_count = 2;
constexpr std::size_t period = 8;
constexpr float threshold = 0.9f;

std::size_t
orientation(std::size_t x, std::size_t y, std::size_t salt)
{
  return (3 * y + 5 * x + x * y + salt * (1 + x)) % period;
}

class FixedModality final : public pcl::DOTModality {
public:
  FixedModality(std::size_t width, std::size_t height, std::size_t salt) : map_(width, height)
  {
    for (std::size_t y = 0; y < height; ++y)
      for (std::size_t x = 0; x < width; ++x)
        map_(x, y) = static_cast<unsigned char>(1u << orientation(x, y, salt));
  }

  pcl::QuantizedMap&
  getDominantQuantizedMap() override
  {
    return map_;
  }

  pcl::QuantizedMap
  computeInvariantQuantizedMap(const pcl::MaskMap&, const pcl::RegionXY& region) override
  {
    return map_.getSubMap(region.x, region.y, region.width, region.height);
  }

private:
  pcl::QuantizedMap map_;
};

using Detections = std::vector<pcl::DOTMODDetection>;

Detections
expected_detections(std::size_t width, std::size_t height,
                    std::size_t template_width, std::size_t template_height)
{
  // 方向编号沿两个轴各以 8 为周期。起点只需 64 种，窗内逐格遍历，包括不足一个周期的余边。
  std::array<std::array<float, template_count>, period * period> scores{};
  for (std::size_t y = 0; y < period; ++y)
    for (std::size_t x = 0; x < period; ++x)
      for (std::size_t id = 0; id < template_count; ++id) {
        std::size_t hits = 0;
        for (std::size_t salt = 1; salt <= modality_count; ++salt)
          for (std::size_t row = 0; row < template_height; ++row)
            for (std::size_t col = 0; col < template_width; ++col)
              hits += orientation(x + col, y + row, salt) == orientation(id + col, row, salt);
        scores[y * period + x][id] = hits * (1.f / (template_width * template_height));
      }

  Detections result;
  for (std::size_t y = 0; y < height - template_height; ++y)
    for (std::size_t x = 0; x < width - template_width; ++x)
      for (std::size_t id = 0; id < template_count; ++id) {
        const float score = scores[(y % period) * period + x % period][id];
        if (score > threshold)
          result.push_back({x, y, id, score});
      }
  return result;
}

class Fixture {
public:
  Fixture(std::size_t width, std::size_t image_height, std::size_t template_width,
          std::size_t template_height)
  : height(image_height),
    first_(width, height, 1),
    second_(width, height, 2),
    modalities_{&first_, &second_},
    expected_(expected_detections(width, height, template_width, template_height)),
    detector_(template_width, template_height)
  {
    pcl::MaskMap mask(width, height);
    const std::vector<pcl::MaskMap*> masks(modality_count, &mask);
    pcl::RegionXY region{};
    region.width = template_width;
    region.height = template_height;
    for (std::size_t id = 0; id < template_count; ++id)
      detector_.createAndAddTemplate(modalities_, masks, id, 0, region);
  }

  void
  detect()
  {
    detections.clear();
    detector_.detectTemplates(modalities_, threshold, detections, 1);
  }

  void
  check() const
  {
    if (detections.size() != expected_.size())
      throw std::runtime_error("unexpected detection count: " + std::to_string(detections.size()) +
                               ", expected " + std::to_string(expected_.size()));
    for (std::size_t i = 0; i < detections.size(); ++i) {
      const auto& got = detections[i];
      const auto& want = expected_[i];
      if (got.bin_x != want.bin_x || got.bin_y != want.bin_y ||
          got.template_id != want.template_id || got.score != want.score)
        throw std::runtime_error("unexpected position, template ID or score at detection " +
                                 std::to_string(i));
    }
  }

  std::uint64_t
  checksum() const
  {
    std::uint64_t result = 14695981039346656037ull;
    for (const auto& detection : detections) {
      std::uint32_t score_bits;
      static_assert(sizeof(score_bits) == sizeof(detection.score));
      std::memcpy(&score_bits, &detection.score, sizeof(score_bits));
      for (const std::uint64_t value : {std::uint64_t{detection.bin_x},
                                       std::uint64_t{detection.bin_y},
                                       std::uint64_t{detection.template_id},
                                       std::uint64_t{score_bits}})
        result = (result ^ value) * 1099511628211ull;
    }
    return result;
  }

  const std::size_t height;
  Detections detections;

private:
  FixedModality first_;
  FixedModality second_;
  const std::vector<pcl::DOTModality*> modalities_;
  const Detections expected_;
  pcl::DOTMOD detector_;
};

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

std::size_t
hardware_vlen()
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
measure(std::size_t width, std::size_t iterations, std::size_t round, std::size_t warmup,
        std::size_t height, std::size_t tw, std::size_t th, bool study)
{
  const workbench::perf::HardwareTimer timer;
  hardware_vlen();
  Fixture fixture(width, height, tw, th);
  const auto invoke = [&] { fixture.detect(); };
  // 两侧都先检查，并复用首轮形成的输出容量。后续清空和完整检测纳入计时。
  invoke();
  fixture.check();
  for (std::size_t i = 0; i < warmup; ++i)
    invoke();
  const auto elapsed = timer.elapsed_ns(iterations, invoke);
  fixture.check();
  if (elapsed <= 0)
    throw std::runtime_error("expected positive elapsed time");

  // 共用协议的 points 字段传输合成图像宽度。
  std::cout << "{\"benchmark\":\"" << (study ? "dotmod_lmul" : benchmark) << "\",\"method\":\"" << (study ? group : method)
            << "\",\"points\":" << width << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"image_height\":" << fixture.height
            << ",\"detections\":" << fixture.detections.size()
            << ",\"checksum\":" << fixture.checksum();
  if (study)
    std::cout << ",\"tw\":" << tw << ",\"th\":" << th << ",\"scope\":\"clear+detect\"";
  std::cout << "}\n";
}

} // namespace

int
main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    for (const std::size_t width : {32u, 36u, 64u, 96u, 128u, 256u}) {
      Fixture fixture(width, width * 3 / 4, 24, 16);
      fixture.detect();
      fixture.check();
      std::cout << "method=" << method << " image=" << width << 'x' << fixture.height
                << " detections=" << fixture.detections.size()
                << " checksum=" << fixture.checksum() << '\n';
    }
    for (const auto tw : {31u, 32u, 33u, 63u, 64u, 65u, 127u, 128u, 129u, 255u, 256u, 257u}) {
      Fixture fixture(tw + 9, 13, tw, 11);
      fixture.detect();
      fixture.check();
    }
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 2 && option == "--vlen") {
    std::cout << hardware_vlen() << '\n';
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 7 && option == "--measure" && method == argv[2]) {
    const auto width = count(argv[3]);
    const auto iterations = count(argv[4]);
    const auto round = count(argv[5]);
    const auto warmup = count(argv[6]);
    if (width < 32 || width > 1024 || width % 4 != 0 || iterations == 0 || round == 0)
      throw std::invalid_argument("expected a width in 32..1024 divisible by four, "
                                  "and positive iterations and round");
    measure(width, iterations, round, warmup, width * 3 / 4, 24, 16, false);
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 3 && option == "--probe") {
    auto remaining = count(argv[2]);
    if (!remaining || remaining > 1024)
      throw std::invalid_argument("invalid probe width");
    std::cout << group << ' ' << hardware_vlen();
#ifdef __RVV10__
    // 独立诊断分支与热循环采用相同的 e8 分组。读取实际返回值，不进入测量。
    while (remaining) {
      std::size_t vl;
      asm volatile("vsetvli %0,%1,e8," DOTMOD_STRING(DOTMOD_GROUP) ",ta,ma"
                   : "=r"(vl) : "r"(remaining));
      if (!vl || vl > remaining)
        throw std::runtime_error("invalid vl");
      remaining -= vl;
      std::cout << ' ' << vl;
    }
#endif
    std::cout << '\n';
    return 0;
  }
  if (argc == 10 && (option == "--window" || option == "--validate") && group == argv[2]) {
    const auto w = count(argv[3]), h = count(argv[4]);
    const auto tw = count(argv[5]), th = count(argv[6]);
    const auto iterations = count(argv[7]), round = count(argv[8]);
    if (!tw || !th || w > 1024 || h > 1024 || tw + 7 > w || tw >= w || th >= h ||
        !iterations || !round)
      throw std::invalid_argument("invalid window, image or repetition count");
    if (option == "--validate") {
      Fixture fixture(w, h, tw, th);
      fixture.detect();
      fixture.check();
      std::cout << group << ' ' << fixture.detections.size() << ' ' << fixture.checksum() << '\n';
      return 0;
    }
    measure(w, iterations, round, count(argv[9]), h, tw, th, true);
    return 0;
  }
  const bool help = argc == 2 && option == "--help";
  auto& stream = help ? std::cout : std::cerr;
  stream << "Usage: bench_dotmod_detect_templates --check | --measure " << method
         << " WIDTH ITERATIONS ROUND WARMUP\n";
  return help ? 0 : 2;
}
catch (const std::exception& error) {
  std::cerr << "bench_dotmod_detect_templates: " << error.what() << '\n';
  return 1;
}
