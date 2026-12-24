/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：反向索引下的源点与向量通道对应。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.IndexedThreeFieldLoadReadsEveryLane
// 也可筛选 RVVPointLoadStore.IndexedThreeFieldLoadUsesFieldTags。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_indexed_load3.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_traits.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makePoints;
using pcl_rvv_point_test::readVector;

struct PointWithGappedXYZ {
  float x;
  float gap;
  float y;
  float z;
};

POINT_CLOUD_REGISTER_POINT_STRUCT(PointWithGappedXYZ,
                                  (float, x, x)
                                  (float, y, y)
                                  (float, z, z))

namespace {
namespace fields = pcl::fields;

template <typename Field0, typename Field1, typename Field2, typename PointT>
void checkIndexedLoad3ByTag(const PointT (&points)[2], const float (&expected)[2][3])
{
  const std::uint32_t indices[] = {1, 0, 1};
  const std::size_t vl = __riscv_vsetvl_e32m2(3);
  ASSERT_EQ(3u, vl);
  const auto offsets = pcl::rvv::byte_offsets_u32m2<PointT>(
      __riscv_vle32_v_u32m2(indices, vl), vl);
  vfloat32m2_t v0, v1, v2;
  using Layout = pcl::rvv::Fields<PointT, Field0, Field1, Field2>;
  static_assert(Layout::alignedF32);
  pcl::rvv_load::indexed_load3_f32m2<
      PointT, Layout::offsets[0], Layout::offsets[1], Layout::offsets[2]>(
      reinterpret_cast<const std::uint8_t*>(points), offsets, vl, v0, v1, v2);
  const auto values0 = readVector(v0, vl);
  const auto values1 = readVector(v1, vl);
  const auto values2 = readVector(v2, vl);
  for (std::size_t i = 0; i < vl; ++i) {
    EXPECT_FLOAT_EQ(expected[indices[i]][0], values0[i]);
    EXPECT_FLOAT_EQ(expected[indices[i]][1], values1[i]);
    EXPECT_FLOAT_EQ(expected[indices[i]][2], values2[i]);
  }
}
} // namespace

TEST(RVVPointLoadStore, IndexedThreeFieldLoadReadsEveryLane)
{
  constexpr std::size_t count = 37;
  auto points = makePoints(count);
  const auto* base = reinterpret_cast<const std::uint8_t*>(points.data());
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);
  constexpr std::size_t kY = offsetof(pcl::PointXYZI, y);
  constexpr std::size_t kZ = offsetof(pcl::PointXYZI, z);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    // 反向排列使通道与源点的对应可逐项核对。
    const vuint32m2_t local_reversed = __riscv_vrsub_vx_u32m2(
        __riscv_vid_v_u32m2(vl), static_cast<std::uint32_t>(vl - 1), vl);
    const vuint32m2_t indices =
        __riscv_vadd_vx_u32m2(local_reversed, static_cast<std::uint32_t>(i), vl);
    const vuint32m2_t offsets =
        pcl::rvv::byte_offsets_u32m2<pcl::PointXYZI>(indices, vl);

    vfloat32m2_t vx, vy, vz;
    pcl::rvv_load::indexed_load3_f32m2<pcl::PointXYZI, kX, kY, kZ>(
        base, offsets, vl, vx, vy, vz);

    const auto xs = readVector(vx, vl);
    const auto ys = readVector(vy, vl);
    const auto zs = readVector(vz, vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t source = i + vl - 1 - lane;
      EXPECT_FLOAT_EQ(xs[lane], points[source].x);
      EXPECT_FLOAT_EQ(ys[lane], points[source].y);
      EXPECT_FLOAT_EQ(zs[lane], points[source].z);
    }
    i += vl;
  }
}

TEST(RVVPointLoadStore, IndexedThreeFieldLoadUsesFieldTags)
{
  // X 后的填充值可以暴露误用分段读取。法线三字段连续且使用不同的标签。
  const PointWithGappedXYZ points[] = {{1.0f, 90.0f, 2.0f, 3.0f},
                                      {4.0f, 91.0f, 5.0f, 6.0f}};
  const float xyz[][3] = {{1.0f, 2.0f, 3.0f}, {4.0f, 5.0f, 6.0f}};
  checkIndexedLoad3ByTag<fields::x, fields::y, fields::z>(points, xyz);

  const pcl::Normal normals[] = {pcl::Normal(7.0f, 8.0f, 9.0f),
                                  pcl::Normal(10.0f, 11.0f, 12.0f)};
  const float directions[][3] = {{7.0f, 8.0f, 9.0f}, {10.0f, 11.0f, 12.0f}};
  checkIndexedLoad3ByTag<fields::normal_x, fields::normal_y, fields::normal_z>(normals, directions);
}

#endif // __RVV10__
