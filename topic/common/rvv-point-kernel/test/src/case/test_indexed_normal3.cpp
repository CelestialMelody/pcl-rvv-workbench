/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：normal 三字段的索引读写及相邻字段保留。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.IndexedNormalFieldsUsePermutationAndTail
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_indexed_normal3.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makeNormalPoints;
using pcl_rvv_point_test::readVector;
using pcl_rvv_point_test::laneValues;

TEST(RVVPointLoadStore, IndexedNormalFieldsUsePermutationAndTail)
{
  constexpr std::size_t count = 37;
  auto points = makeNormalPoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());
  constexpr std::size_t kNX = offsetof(pcl::PointXYZINormal, normal_x);
  constexpr std::size_t kNY = offsetof(pcl::PointXYZINormal, normal_y);
  constexpr std::size_t kNZ = offsetof(pcl::PointXYZINormal, normal_z);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    const vuint32m2_t local_reversed = __riscv_vrsub_vx_u32m2(
        __riscv_vid_v_u32m2(vl), static_cast<std::uint32_t>(vl - 1), vl);
    const vuint32m2_t indices =
        __riscv_vadd_vx_u32m2(local_reversed, static_cast<std::uint32_t>(i), vl);
    const vuint32m2_t offsets =
        pcl::rvv_load::byte_offsets_u32m2<pcl::PointXYZINormal>(indices, vl);

    vfloat32m2_t normal_x, normal_y, normal_z;
    pcl::rvv_load::indexed_load3_f32m2<pcl::PointXYZINormal, kNX, kNY, kNZ>(
        base, offsets, vl, normal_x, normal_y, normal_z);
    const auto xs = readVector(normal_x, vl);
    const auto ys = readVector(normal_y, vl);
    const auto zs = readVector(normal_z, vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t point = i + vl - 1 - lane;
      EXPECT_FLOAT_EQ(xs[lane], static_cast<float>(point) + 1.1f);
      EXPECT_FLOAT_EQ(ys[lane], static_cast<float>(point) + 1.2f);
      EXPECT_FLOAT_EQ(zs[lane], static_cast<float>(point) + 1.3f);
    }

    pcl::rvv_store::scatter_store3_f32m2<kNX, kNY, kNZ>(
        base,
        offsets,
        vl,
        laneValues(4000.0f + static_cast<float>(i), vl),
        laneValues(5000.0f + static_cast<float>(i), vl),
        laneValues(6000.0f + static_cast<float>(i), vl));
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t point = i + vl - 1 - lane;
      EXPECT_FLOAT_EQ(points[point].normal_x, 4000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].normal_y, 5000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].normal_z, 6000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].x, static_cast<float>(point) + 0.1f);
      EXPECT_FLOAT_EQ(points[point].curvature, static_cast<float>(point) + 1.4f);
    }
    i += vl;
  }
}

#endif // __RVV10__
