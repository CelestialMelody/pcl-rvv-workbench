// 使用给定的锐角测量索引读取、点距、加权与内点计数。
// 在工作台根运行 make perf-check 或 make board-benchmark，BENCH 取 count-precomputed-angle
// 或 count-precomputed-angle-ordered。一次采样输出一行 JSON。
// 说明见 doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_precomputed_angle.cpp.md。
#include "bench_normal_plane.hpp"

#if defined(__RVV10__)
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_traits.h>
#endif

#include <cmath>
#include <cstdint>
#include <type_traits>
#include <vector>

using normal_plane_bench::CountInput;
using normal_plane_bench::normal_weight;
using normal_plane_bench::threshold;

// 保留实际被测函数，便于核对指令及计时调用边界。
extern "C" __attribute__((noipa)) std::size_t
normal_plane_count_precomputed_angle(const CountInput& input, const std::vector<float>& angles)
{
  const auto& indices = *input.model.getIndices();
  const float a = input.plane[0], b = input.plane[1], c = input.plane[2], d = input.plane[3];
  constexpr float weight_scale = static_cast<float>(normal_weight);
  constexpr float limit = static_cast<float>(threshold);
  std::size_t count = 0;
#if defined(__RVV10__)
  static_assert(std::is_same_v<std::make_unsigned_t<pcl::index_t>, std::uint32_t>,
                "precomputed-angle RVV benchmark requires 32-bit indices");
  using XYZ = pcl::rvv::XYZFields<pcl::PointXYZ>;
  static_assert(XYZ::alignedF32);
  // 稀疏子集的原云最多有两倍的记录。角度也按原云点号访问。
  constexpr auto max_cloud_size = 2 * normal_plane_bench::max_indices;
  static_assert(pcl::rvv::offsetsFitU32<pcl::PointXYZ>(max_cloud_size));
  static_assert(pcl::rvv::offsetsFitU32<pcl::Normal>(max_cloud_size));
  static_assert(pcl::rvv::offsetsFitU32<float>(max_cloud_size));
  const auto* point_base = reinterpret_cast<const std::uint8_t*>(input.points->points.data());
  const auto* normal_base = reinterpret_cast<const std::uint8_t*>(input.normals->points.data());
  const auto* index_base = reinterpret_cast<const std::uint32_t*>(indices.data());
  for (std::size_t i = 0; i < indices.size();) {
    const auto vl = __riscv_vsetvl_e32m2(indices.size() - i);
    const auto index = __riscv_vle32_v_u32m2(index_base + i, vl);
    const auto point_offsets = pcl::rvv::byte_offsets_u32m2<pcl::PointXYZ>(index, vl);
    const auto normal_offsets = pcl::rvv::byte_offsets_u32m2<pcl::Normal>(index, vl);
    vfloat32m2_t px, py, pz;
    pcl::rvv_load::indexed_load3_f32m2<
        pcl::PointXYZ, XYZ::offsets[0], XYZ::offsets[1], XYZ::offsets[2]>(
        point_base, point_offsets, vl, px, py, pz);
    const auto euclidean = normal_plane_bench::Model::distRVV_f32m2(px, py, pz, a, b, c, d, vl);
    const auto curvature = pcl::rvv_load::indexed_load_field_f32m2<pcl::Normal, pcl::fields::curvature>(
        normal_base, normal_offsets, vl);
    const auto angle = __riscv_vluxei32_v_f32m2(
        angles.data(), pcl::rvv::byte_offsets_u32m2<float>(index, vl), vl);
    const auto weight = __riscv_vfmul_vf_f32m2(
        __riscv_vfrsub_vf_f32m2(curvature, 1.0f, vl), weight_scale, vl);
    const auto distance = __riscv_vfmacc_vv_f32m2(
        __riscv_vfmul_vv_f32m2(weight, angle, vl),
        __riscv_vfrsub_vf_f32m2(weight, 1.0f, vl), euclidean, vl);
    const auto absolute = __riscv_vfsgnjx_vv_f32m2(distance, distance, vl);
    count += __riscv_vcpop_m_b16(__riscv_vmflt_vf_f32m2_b16(absolute, limit, vl), vl);
    i += vl;
  }
#else
  for (const auto index : indices) {
    const auto& point = (*input.points)[index];
    // 与 RVV 点距、权重和阈值采用相同的 float 运算顺序。
    const float euclidean = std::abs(std::fma(c, point.z, std::fma(b, point.y, std::fma(a, point.x, d))));
    const float weight = weight_scale * (1.0f - (*input.normals)[index].curvature);
    const float distance = std::fma(1.0f - weight, euclidean, weight * angles[index]);
    count += std::abs(distance) < limit;
  }
#endif
  return count;
}

namespace {
struct Input : CountInput {
  explicit Input(std::size_t size) : CountInput(size), angles(normals->size())
  {
    const Eigen::Vector4f plane_normal(plane[0], plane[1], plane[2], 0.0f);
    for (const auto index : *model.getIndices()) {
      const auto& normal = (*normals)[index];
      const Eigen::Vector4f direction(normal.normal_x, normal.normal_y, normal.normal_z, 0.0f);
      const double angle = std::abs(pcl::getAngle3D(direction, plane_normal));
      angles[index] = static_cast<float>((std::min)(angle, M_PI - angle));
    }
  }

  std::size_t invoke() const { return normal_plane_count_precomputed_angle(*this, angles); }

  static void check_inputs()
  {
    // 点距 0.0234375 时，给定角度 1.5 和曲率 0 均为外点。
    // 将首项角度改为 0，将尾项曲率改为 0.75，两个改动各增加一个内点。
    Input input(17);
    const auto& indices = *input.model.getIndices();
    for (const auto index : indices) {
      (*input.points)[index].z = 0.2734375f;
      (*input.normals)[index].curvature = 0.0f;
      input.angles[index] = 1.5f;
    }
    if (input.invoke() != 0)
      throw std::runtime_error("expected given angles to exclude all 17 points");
    input.angles[indices.front()] = 0.0f;
    if (input.invoke() != 1)
      throw std::runtime_error("expected first given angle to add one inlier");
    (*input.normals)[indices.back()].curvature = 0.75f;
    if (input.invoke() != 2)
      throw std::runtime_error("expected tail curvature to add one inlier");
    std::cout << "given angle and curvature check: 0, 1, 2 inliers\n";
  }

  std::vector<float> angles;
};
} // namespace

int main(int argc, char** argv)
{
  constexpr auto benchmark = normal_plane_bench::ordered
                                 ? "count-precomputed-angle-ordered"
                                 : "count-precomputed-angle";
  return normal_plane_bench::run<Input>(argc, argv, benchmark, Input::check_inputs);
}
