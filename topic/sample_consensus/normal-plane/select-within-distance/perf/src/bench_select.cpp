// 生成选点输入，验证有序索引及残差并产生一条板卡计时样本。
// 从工作台根运行 make perf-check 或 make board-benchmark。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/perf/src/bench_select.cpp.md。
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_normal_plane.h>

#include <perf/timer.hpp>

#include <charconv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string_view>

using PlaneModel = pcl::SampleConsensusModelNormalPlane<pcl::PointXYZ, pcl::Normal>;

// 保留公开选点调用，防止跨计时迭代消去重复工作。
extern "C" __attribute__((noipa)) void
normal_plane_select_call(PlaneModel& model, const Eigen::VectorXf& plane, double threshold,
                         pcl::Indices& inliers)
{
  model.PlaneModel::selectWithinDistance(plane, threshold, inliers);
}

namespace {
constexpr bool dense = NORMAL_PLANE_SELECT_DENSE;
constexpr std::string_view benchmark = dense ? "select-dense" : "select";
#if defined(__RVV10__)
constexpr std::string_view method = "rvv";
constexpr double residual_tolerance = NORMAL_PLANE_SELECT_RESIDUAL_TOLERANCE;
#else
constexpr std::string_view method = "compiler-auto-vec";
constexpr double residual_tolerance = 0.0;
#endif
constexpr double threshold = 0.03;
constexpr std::size_t max_indices = 1 << 20;

struct Model : PlaneModel {
  using PlaneModel::PlaneModel;
  using PlaneModel::error_sqr_dists_;
};

struct Input {
  explicit Input(std::size_t size)
      : points(pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>(size, 1)),
        normals(pcl::make_shared<pcl::PointCloud<pcl::Normal>>(size, 1)), model(points)
  {
    for (std::size_t i = 0; i < size; ++i) {
      // (0.8, 0, -0.6) 沿平面，(0.6, 0, 0.8) 沿单位法线。
      // 近点的点距小于 0.008，最坏锐角贡献小于 0.016。远点的点距约 0.125。
      const float tangent = static_cast<float>(static_cast<int>(i % 257) - 128) / 32;
      const float height = dense || i % 2 == 0 ? 0.25f + static_cast<float>(i % 5) / 512 : 0.375f;
      (*points)[i] = pcl::PointXYZ(0.8f * tangent + 0.6f * height,
                                  -static_cast<float>(i % 47) / 16,
                                  -0.6f * tangent + 0.8f * height);
      // 用小的切向分量模拟平面附近估计出的法线，曲率取原生点云覆盖的量级。
      const float normal_tangent = static_cast<float>(static_cast<int>(i % 7) - 3) / 16;
      const float normal_y = static_cast<float>(static_cast<int>(i % 5) - 2) / 16;
      const Eigen::Vector3f direction(0.6f + 0.8f * normal_tangent, normal_y,
                                      0.8f - 0.6f * normal_tangent);
      const Eigen::Vector3f unit = direction.normalized();
      (*normals)[i] = pcl::Normal(unit.x(), unit.y(), unit.z(), static_cast<float>(i % 5) / 16);
    }
    model.setInputNormals(normals);
    model.setNormalDistanceWeight(0.01);

    // getDistancesToModel 沿用普通公式。成员整体比较之外，检查独立构造的奇偶预期。
    std::vector<double> all_distances;
    model.getDistancesToModel(plane, all_distances);
    for (std::size_t i = 0; i < size; ++i) {
      if (dense || i % 2 == 0) {
        if (!(all_distances[i] < threshold))
          throw std::runtime_error("fixture inlier is outside the threshold");
        expected_indices.push_back(static_cast<pcl::index_t>(i));
        expected_distances.push_back(all_distances[i]);
      } else if (!(all_distances[i] >= threshold)) {
        throw std::runtime_error("fixture outlier is inside the threshold");
      }
    }
  }

  void invoke() { normal_plane_select_call(model, plane, threshold, inliers); }

  double check_result() const
  {
    if (inliers != expected_indices || model.error_sqr_dists_.size() != expected_distances.size())
      throw std::runtime_error("ordered inliers or residual count differ from the reference");
    double max_error = 0.0;
    for (std::size_t i = 0; i < expected_distances.size(); ++i) {
      const double error = std::abs(model.error_sqr_dists_[i] - expected_distances[i]);
      if (!(error <= residual_tolerance))
        throw std::runtime_error("mixed residual exceeds the selected candidate tolerance");
      max_error = (std::max)(max_error, error);
    }
    return max_error;
  }

  pcl::PointCloud<pcl::PointXYZ>::Ptr points;
  pcl::PointCloud<pcl::Normal>::Ptr normals;
  Model model;
  const Eigen::VectorXf plane = Eigen::Vector4f(0.6f, 0, 0.8f, -0.25f);
  pcl::Indices inliers, expected_indices;
  std::vector<double> expected_distances;
};

std::size_t parse_count(std::string_view text)
{
  std::size_t value = 0;
  const char* end = text.data() + text.size();
  const auto result = std::from_chars(text.data(), end, value);
  if (result.ec != std::errc{} || result.ptr != end)
    throw std::invalid_argument("expected an unsigned integer");
  return value;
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

void measure(std::size_t size, std::size_t iterations, std::size_t round, std::size_t warmup)
{
  const workbench::perf::HardwareTimer timer;
#if defined(__riscv_vector)
  checked_vlen();
#endif
  Input input(size);
  input.invoke();
  const double error_before = input.check_result();
  for (std::size_t i = 0; i < warmup; ++i)
    input.invoke();

  // 计时区间包含公开选点、写出双份结果以及累加输出长度。两份容量在区间外建立。
  std::size_t selected = 0;
  const auto elapsed = timer.elapsed_ns(iterations, [&] {
    input.invoke();
    selected += input.inliers.size();
  });
  const double max_error = (std::max)(error_before, input.check_result());
  if (elapsed <= 0 || selected != input.expected_indices.size() * iterations)
    throw std::runtime_error("invalid elapsed time or timed inlier total");

  std::cout << "{\"benchmark\":\"" << benchmark << "\",\"method\":\"" << method
            << "\",\"points\":" << size << ",\"round\":" << round
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"total_ns\":" << elapsed << ",\"inliers\":" << input.inliers.size()
            << ",\"count_sum\":" << selected
            << std::setprecision(std::numeric_limits<double>::max_digits10)
            << ",\"max_abs_residual_error\":" << max_error
            << ",\"residual_tolerance\":" << residual_tolerance << "}\n";
}
} // namespace

int main(int argc, char** argv)
try {
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check") {
    for (const auto size : {1, 15, 16, 17, 33, 128, 1024, 4096}) {
      Input input(size);
      for (const auto& normal : *input.normals) {
        constexpr float tolerance = 4 * std::numeric_limits<float>::epsilon();
        if (!(std::abs(normal.getNormalVector3fMap().squaredNorm() - 1.0f) <= tolerance))
          throw std::runtime_error("fixture requires unit point normals");
      }
      input.invoke();
      const double max_error = input.check_result();
      std::cout << "benchmark=" << benchmark << " method=" << method << " indices=" << size
                << " inliers=" << input.inliers.size() << " max_abs_residual_error=" << max_error << '\n';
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
    measure(size, iterations, round, warmup);
    return std::cout.good() ? 0 : 1;
  }
  throw std::invalid_argument("expected --check, --vlen or --measure METHOD N ITERATIONS ROUND WARMUP");
}
catch (const std::exception& error) {
  std::cerr << "normal plane selection benchmark: " << error.what() << '\n';
  return 1;
}
