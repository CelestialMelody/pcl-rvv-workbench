// 生成带相邻换位索引的 PointXYZ 点云，测量球模型公开计数接口。
// make perf-check 验证返回值，make board-benchmark 预热并输出带计数的 JSON 样本。
// 说明见 doc/mirror/topic/sample_consensus/sphere/count-within-distance/perf/src/bench_sphere_count.cpp.md。
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_sphere.h>

#include <perf/timer.hpp>

#ifdef SPHERE_STUDY
#include "xyz_index_input.hpp"
#endif

#if defined(XYZ_SPHERE_POINT_TYPE)
#include "xyz_data.hpp"
#define XYZ_SPHERE_STRING_IMPL(value) #value
#define XYZ_SPHERE_STRING(value) XYZ_SPHERE_STRING_IMPL(value)
#endif

#include <charconv>
#include <cmath>
#include <iostream>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string_view>
#include <utility>

#if defined(XYZ_SPHERE_POINT_TYPE)
using Point = pcl::XYZ_SPHERE_POINT_TYPE;
constexpr auto point_name = XYZ_SPHERE_STRING(XYZ_SPHERE_POINT_TYPE);
constexpr auto sphere_order = xyz_bench::IndexOrder::XYZ_SPHERE_INDEX_ORDER;
static_assert(sizeof(Point) == XYZ_SPHERE_POINT_BYTES);
static_assert(offsetof(Point, x) == 0 && offsetof(Point, y) == 4 && offsetof(Point, z) == 8);
#else
using Point = pcl::PointXYZ;
#endif
using Cloud = pcl::PointCloud<Point>;
using Model = pcl::SampleConsensusModelSphere<Point>;

extern "C" __attribute__((noipa)) std::size_t
sphere_count_call(const Model& model, const Eigen::VectorXf& coefficients, double threshold)
{
  return model.Model::countWithinDistance(coefficients, threshold);
}

namespace {

#if defined(__RVV10__) && defined(XYZ_SPHERE_POINT_TYPE)
#ifdef XYZ_SPHERE_FIELDS
constexpr std::string_view method = "field-wise";
#else
constexpr std::string_view method = "segment";
#endif
#elif defined(SPHERE_M1) && defined(__RVV10__)
constexpr std::string_view method = "rvv-m1";
#elif defined(__RVV10__)
constexpr std::string_view method = "rvv";
#else
constexpr std::string_view method = "compiler-auto-vec";
#endif
constexpr float center_x = 1.0f;
constexpr float center_y = -2.0f;
constexpr float center_z = 0.5f;
constexpr float radius = 1.35f;
constexpr double threshold = 0.18;
constexpr std::size_t max_points = 1u << 22;

Cloud::Ptr
make_cloud(std::size_t points)
{
  if (points == 0 || points > max_points || points - 1 > std::numeric_limits<pcl::index_t>::max())
    throw std::invalid_argument("point count must fit both 1..4194304 and the configured PCL index type");
  auto cloud = pcl::make_shared<Cloud>();
  cloud->resize(points);
  for (std::size_t i = 0; i < points; ++i) {
    const float t = static_cast<float>(i % 8192) / 8192.0f;
#if defined(XYZ_SPHERE_POINT_TYPE)
    auto point = xyz_bench::make_xyz_point<Point>(i);
    point.x = center_x + 2.0f * std::sin(t * 17.0f);
    point.y = center_y + 1.2f * std::cos(t * 19.0f);
    point.z = center_z + 0.8f * std::sin(t * 23.0f);
    (*cloud)[i] = point;
#else
    (*cloud)[i] = Point(center_x + 2.0f * std::sin(t * 17.0f),
                        center_y + 1.2f * std::cos(t * 19.0f),
                        center_z + 0.8f * std::sin(t * 23.0f));
#endif
  }
  return cloud;
}

pcl::Indices
make_indices(std::size_t points)
{
#if defined(XYZ_SPHERE_POINT_TYPE)
  const auto ids = xyz_bench::make_point_indices(points, sphere_order);
  return pcl::Indices(ids.begin(), ids.end());
#else
  pcl::Indices indices(points);
  std::iota(indices.begin(), indices.end(), 0);
  for (std::size_t i = 1; i < points; i += 4)
    std::swap(indices[i - 1], indices[i]);
  return indices;
#endif
}

std::size_t
reference_count(const Cloud& cloud)
{
  // 索引是全体点的排列。参考值直接以双精度径向距离判定每个点。
  std::size_t count = 0;
  for (const auto& point : cloud) {
    const double dx = static_cast<double>(point.x) - center_x;
    const double dy = static_cast<double>(point.y) - center_y;
    const double dz = static_cast<double>(point.z) - center_z;
    const double radial_error = std::abs(std::sqrt(dx * dx + dy * dy + dz * dz) - radius);
    count += radial_error <= threshold;
  }
  return count;
}

struct Input {
  explicit Input(std::size_t points)
  : cloud(make_cloud(points)), model(cloud, make_indices(points)), coefficients(4),
    expected(reference_count(*cloud))
  {
    coefficients << center_x, center_y, center_z, radius;
  }

#ifdef SPHERE_STUDY
  Input(std::size_t points, xyz_bench::IndexOrder order)
  : Input(points)
  {
    const auto ids = xyz_bench::make_point_indices(points, order);
    model.setIndices(pcl::Indices(ids.begin(), ids.end()));
  }
#endif

  std::size_t call() const { return sphere_count_call(model, coefficients, threshold); }

  void require_count(std::size_t count) const
  {
    if (count != expected)
      throw std::runtime_error("public sphere count differs from the radial reference");
  }

  Cloud::ConstPtr cloud;
  Model model;
  Eigen::VectorXf coefficients;
  std::size_t expected;
};

std::size_t
parse_count(std::string_view text)
{
  std::size_t value = 0;
  const auto* end = text.data() + text.size();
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
  const std::size_t bits = bytes * 8;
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

  std::cout << "{\"benchmark\":\"count\",\"method\":\"" << method
            << "\",\"points\":" << points << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"inliers\":" << count
            << ",\"expected_inliers\":" << input.expected;
#if defined(XYZ_SPHERE_POINT_TYPE)
  const auto& ids = *input.model.getIndices();
  const std::vector<std::uint32_t> point_ids(ids.begin(), ids.end());
  std::cout << ",\"point_type\":\"" << point_name << "\",\"point_bytes\":" << sizeof(Point)
            << ",\"index_order\":\"" << xyz_bench::order_name(sphere_order) << "\""
            << ",\"seed\":" << xyz_bench::shuffle_seed
            << ",\"index_digest\":" << xyz_bench::index_digest(point_ids);
#endif
  std::cout << "}\n";
}

#ifdef SPHERE_STUDY
#include "lmul.hpp"
#endif

} // namespace

int
main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
#ifdef SPHERE_STUDY
  if (argc == 3 && option == "--study-check") {
    if (argv[2] != std::string_view(study::variant))
      throw std::invalid_argument("unexpected study binary");
    checked_vlen();
    for (auto n : {65536u, 1024u, 1048576u})
      for (auto order : {"local_swap", "ascending", "shuffled"})
        study::run(order, n);
    return std::cout.good() ? 0 : 1;
  }
  if (argc == 7 && option == "--study") {
    checked_vlen();
    const auto iterations = parse_count(argv[4]);
    const auto round = parse_count(argv[5]);
    if (!iterations || !round)
      throw std::invalid_argument("expected positive iterations and round");
    study::run(argv[2], parse_count(argv[3]), iterations, round, parse_count(argv[6]));
    return std::cout.good() ? 0 : 1;
  }
#endif
  if (argc == 2 && option == "--check") {
    for (const auto points : {1u, 15u, 16u, 17u, 65u, 8192u}) {
      const Input input(points);
      const auto count = input.call();
      input.require_count(count);
      std::cout << "benchmark=count method=" << method << " points=" << points
                << " inliers=" << count << '\n';
    }
    return std::cout.good() ? 0 : 1;
  }
#if defined(XYZ_SPHERE_POINT_TYPE)
  if (argc == 3 && (option == "--check-size" || option == "--indices")) {
    const auto points = parse_count(argv[2]);
    const Input input(points);
    input.require_count(input.call());
    const auto& ids = *input.model.getIndices();
    const std::vector<std::uint32_t> point_ids(ids.begin(), ids.end());
    if (option == "--indices") {
      static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);
      std::cout.write(reinterpret_cast<const char*>(point_ids.data()),
                      point_ids.size() * sizeof(std::uint32_t));
    }
    else {
      std::cout << "checked sphere public count method=" << method << " type=" << point_name
                << " order=" << xyz_bench::order_name(sphere_order) << " points=" << points
                << " inliers=" << input.call() << " expected=" << input.expected
                << " index_digest=" << xyz_bench::index_digest(point_ids) << '\n';
    }
    return std::cout.good() ? 0 : 1;
  }
#endif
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
  std::cerr << "sphere count benchmark: " << error.what() << '\n';
  return 1;
}
