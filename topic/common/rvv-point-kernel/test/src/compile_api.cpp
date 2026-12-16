/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：检查字段合同与公开原语的模板实例化；编译覆盖单独记录。
// 运行：make build。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/compile_api.cpp.md
#include <pcl/point_types.h>
#include <pcl/rvv_point_traits.h>
#include <cstddef>
#include <cstdint>
#include <limits>

// 三个坐标都注册为单个 float，但首项位于偏移 1，不能按对齐的点记录访问。
#pragma pack(push, 1)
struct PackedKernelPoint {
  char label;
  float x, y, z;
};
#pragma pack(pop)

POINT_CLOUD_REGISTER_POINT_STRUCT(PackedKernelPoint, (float, x, x)(float, y, y)(float, z, z))

static_assert(pcl::rvv::RVVXYZFloatFields<PackedKernelPoint>::value);
static_assert(!pcl::rvv::RVVXYZFloatLayout<PackedKernelPoint>::value);
static_assert(!pcl::rvv::kRVVXYZLayoutCompatible<PackedKernelPoint>);
static_assert(pcl::rvv::RVVXYZFloatFields<pcl::PointXYZ>::value,
              "PointXYZ registers single-float x/y/z");
static_assert(pcl::rvv::kRVVXYZPointCompatible<pcl::PointXYZI>,
              "PointXYZI has standard layout and float x/y/z members");
static_assert(!pcl::rvv::RVVXYZFloatFields<pcl::PointXY>::value,
              "PointXY has no z field");
static_assert(pcl::rvv::RVVXYZFloatLayout<pcl::PointXYZ>::value,
              "PointXYZ is a standard-layout AoS point with aligned float fields");
static_assert(pcl::rvv::kRVVXYZNormalPointCompatible<pcl::PointNormal>,
              "PointNormal registers single-float x/y/z and normal_x/y/z");
static_assert(pcl::rvv::RVVXYZNormalFloatLayout<pcl::PointXYZINormal>::value,
              "PointXYZINormal has AoS single-float xyz and normal fields");
static_assert(pcl::rvv::RVVNormalFloatFields<pcl::Normal>::value,
              "Normal registers single-float normal fields");
static_assert(
    pcl::rvv::RVVFloatFieldLayout<pcl::PointXYZI, pcl::fields::intensity>::value,
    "PointXYZI registers a single-float intensity field");
static_assert(
    pcl::rvv::RVVFloatFieldLayout<pcl::PointXYZINormal, pcl::fields::curvature>::value,
    "PointXYZINormal registers a single-float curvature field");
static_assert(
    !pcl::rvv::RVVFloatFieldLayout<pcl::PointXYZI, pcl::fields::normal_x>::value,
    "An unregistered field must not satisfy the field-tag gate");
static_assert(!pcl::rvv::RVVFloatFieldLayout<pcl::PointXY, pcl::fields::z>::value,
              "PointXY has no registered z field");
static_assert(!pcl::rvv::RVVFloatFieldLayout<pcl::Normal, pcl::fields::x>::value,
              "Normal has no registered x field");

#if defined(__RVV10__)
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include <riscv_vector.h>

// 显式实例化覆盖字段标签、加载与存储原语，和运行用例计数分开。
namespace {
// 对代表性注册字段实例化单字段加载与写回接口。
template <typename PointT, typename Field>
[[maybe_unused]] void
instantiate_field_tag_api(std::uint8_t* base_u8,
                          const vuint32m2_t v_indices,
                          const std::size_t vl)
{
  const vuint32m2_t offsets = pcl::rvv_load::byte_offsets_u32m2<PointT>(v_indices, vl);
  const vfloat32m2_t strided =
      pcl::rvv_load::strided_load_field_f32m2<PointT, Field>(base_u8, vl);
  const vfloat32m2_t indexed =
      pcl::rvv_load::indexed_load_field_f32m2<PointT, Field>(base_u8, offsets, vl);
  pcl::rvv_store::strided_store_field_f32m2<PointT, Field>(base_u8, strided, vl);
  pcl::rvv_store::scatter_store_field_f32m2<PointT, Field>(
      base_u8, offsets, indexed, vl);
}

// 汇集 PointXY、xyz、normal 与附加单精度字段的编译覆盖。
[[maybe_unused]] void
instantiate_all_field_tag_apis(std::uint8_t* base_u8,
                               const std::uint32_t* index_data,
                               const std::size_t vl)
{
  const vuint32m2_t indices = __riscv_vle32_v_u32m2(index_data, vl);
  instantiate_field_tag_api<pcl::PointXY, pcl::fields::x>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXY, pcl::fields::y>(base_u8, indices, vl);

  instantiate_field_tag_api<pcl::PointXYZI, pcl::fields::x>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZI, pcl::fields::y>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZI, pcl::fields::z>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZI, pcl::fields::intensity>(
      base_u8, indices, vl);

  instantiate_field_tag_api<pcl::PointXYZINormal, pcl::fields::x>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZINormal, pcl::fields::intensity>(
      base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZINormal, pcl::fields::normal_x>(
      base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZINormal, pcl::fields::normal_y>(
      base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZINormal, pcl::fields::normal_z>(
      base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointXYZINormal, pcl::fields::curvature>(
      base_u8, indices, vl);

  instantiate_field_tag_api<pcl::Normal, pcl::fields::normal_x>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::Normal, pcl::fields::normal_y>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::Normal, pcl::fields::normal_z>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::Normal, pcl::fields::curvature>(base_u8, indices, vl);

  instantiate_field_tag_api<pcl::PointNormal, pcl::fields::x>(base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointNormal, pcl::fields::normal_x>(
      base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointNormal, pcl::fields::normal_y>(
      base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointNormal, pcl::fields::normal_z>(
      base_u8, indices, vl);
  instantiate_field_tag_api<pcl::PointNormal, pcl::fields::curvature>(
      base_u8, indices, vl);
}

// 实例化逐字段、段、连续与索引加载的公开入口。
[[maybe_unused]] void
instantiate_all_load_apis(const std::uint8_t* base_u8,
                          const float* contiguous,
                          const std::uint32_t* index_data,
                          const std::size_t vl)
{
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);
  constexpr std::size_t kY = offsetof(pcl::PointXYZI, y);
  constexpr std::size_t kZ = offsetof(pcl::PointXYZI, z);
  const vuint32m2_t indices = __riscv_vle32_v_u32m2(index_data, vl);
  const vuint32m2_t offsets =
      pcl::rvv_load::byte_offsets_u32m2<pcl::PointXYZI>(indices, vl);
  vfloat32m2_t vx, vy, vz;

  (void)pcl::rvv_load::gather_load_f32m2<pcl::PointXYZI, kX>(base_u8, offsets, vl);
  (void)pcl::rvv_load::strided_load_f32m2<sizeof(pcl::PointXYZI)>(
      reinterpret_cast<const float*>(base_u8 + kX), vl);
  pcl::rvv_load::strided_load3_seg_f32m2<sizeof(pcl::PointXYZI)>(
      reinterpret_cast<const float*>(base_u8 + kX), vl, vx, vy, vz);
  pcl::rvv_load::strided_load3_fields_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
      base_u8, vl, vx, vy, vz);
  pcl::rvv_load::indexed_load3_seg_f32m2(
      reinterpret_cast<const float*>(base_u8 + kX), offsets, vl, vx, vy, vz);
  pcl::rvv_load::indexed_load3_fields_f32m2<pcl::PointXYZI, kX, kY, kZ>(
      base_u8, offsets, vl, vx, vy, vz);
  pcl::rvv_load::contiguous_seg3_load_f32m2(contiguous, vl, vx, vy, vz);
  pcl::rvv_load::indexed_load3_f32m2<pcl::PointXYZI, kX, kY, kZ>(
      base_u8, offsets, vl, vx, vy, vz);
  vfloat32m1_t x1, y1, z1;
  pcl::rvv_load::strided_load3_f32m1<sizeof(pcl::PointXYZI), kX, kY, kZ>(
      base_u8, __riscv_vsetvl_e32m1(vl), x1, y1, z1);
  pcl::rvv_load::strided_load3_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
      base_u8, vl, vx, vy, vz);
}

// 实例化三/四字段、掩码、连续与索引存储的公开入口。
[[maybe_unused]] void
instantiate_all_store_apis(std::uint8_t* base_u8,
                           float* contiguous,
                           const std::uint32_t* index_data,
                           const std::size_t vl)
{
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);
  constexpr std::size_t kY = offsetof(pcl::PointXYZI, y);
  constexpr std::size_t kZ = offsetof(pcl::PointXYZI, z);
  constexpr std::size_t kI = offsetof(pcl::PointXYZI, intensity);
  const vuint32m2_t indices = __riscv_vle32_v_u32m2(index_data, vl);
  const vuint32m2_t offsets =
      pcl::rvv_store::byte_offsets_u32m2<pcl::PointXYZI>(indices, vl);
  const vfloat32m2_t v0 = __riscv_vfmv_v_f_f32m2(1.0f, vl);
  const vfloat32m2_t v1 = __riscv_vfmv_v_f_f32m2(2.0f, vl);
  const vfloat32m2_t v2 = __riscv_vfmv_v_f_f32m2(3.0f, vl);
  const vfloat32m2_t v3 = __riscv_vfmv_v_f_f32m2(4.0f, vl);
  const vbool16_t mask = __riscv_vmsne_vx_u32m2_b16(indices, 0u, vl);

  pcl::rvv_store::strided_store_f32m2<sizeof(pcl::PointXYZI)>(
      reinterpret_cast<float*>(base_u8 + kX), v0, vl);
  pcl::rvv_store::masked_strided_store_f32m2<sizeof(pcl::PointXYZI)>(
      mask, reinterpret_cast<float*>(base_u8 + kY), v1, vl);
  pcl::rvv_store::strided_store_field_f32m2<pcl::PointXYZI, pcl::fields::intensity>(
      base_u8, v3, vl);

  pcl::rvv_store::strided_store3_seg_f32m2<sizeof(pcl::PointXYZI)>(
      reinterpret_cast<float*>(base_u8 + kX), vl, v0, v1, v2);
  pcl::rvv_store::strided_store3_fields_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
      base_u8, vl, v0, v1, v2);
  pcl::rvv_store::strided_store3_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ>(
      base_u8, vl, v0, v1, v2);
  pcl::rvv_store::strided_store4_seg_f32m2<sizeof(pcl::PointXYZI)>(
      reinterpret_cast<float*>(base_u8 + kX), vl, v0, v1, v2, v3);
  pcl::rvv_store::strided_store4_fields_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ, kI>(
      base_u8, vl, v0, v1, v2, v3);
  pcl::rvv_store::strided_store4_f32m2<sizeof(pcl::PointXYZI), kX, kY, kZ, kI>(
      base_u8, vl, v0, v1, v2, v3);

  pcl::rvv_store::contiguous_store3_f32m2(
      contiguous, contiguous, contiguous, vl, v0, v1, v2);
  pcl::rvv_store::contiguous_seg3_store_f32m2(contiguous, vl, v0, v1, v2);
  pcl::rvv_store::contiguous_store4_f32m2(
      contiguous, contiguous, contiguous, contiguous, vl, v0, v1, v2, v3);
  pcl::rvv_store::contiguous_seg4_store_f32m2(contiguous, vl, v0, v1, v2, v3);

  pcl::rvv_store::scatter_store_f32m2<kX>(base_u8, offsets, v0, vl);
  pcl::rvv_store::scatter_store_field_f32m2<pcl::PointXYZI, pcl::fields::intensity>(
      base_u8, offsets, v3, vl);
  pcl::rvv_store::scatter_store3_seg_f32m2(
      reinterpret_cast<float*>(base_u8 + kX), offsets, vl, v0, v1, v2);
  pcl::rvv_store::scatter_store3_fields_f32m2<kX, kY, kZ>(
      base_u8, offsets, vl, v0, v1, v2);
  pcl::rvv_store::scatter_store3_f32m2<kX, kY, kZ>(base_u8, offsets, vl, v0, v1, v2);
  pcl::rvv_store::scatter_store4_seg_f32m2(
      reinterpret_cast<float*>(base_u8 + kX), offsets, vl, v0, v1, v2, v3);
  pcl::rvv_store::scatter_store4_fields_f32m2<kX, kY, kZ, kI>(
      base_u8, offsets, vl, v0, v1, v2, v3);
  pcl::rvv_store::scatter_store4_f32m2<kX, kY, kZ, kI>(
      base_u8, offsets, vl, v0, v1, v2, v3);
}

} // namespace
#endif // __RVV10__
