/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：逐通道不同值按反向索引写入 xyz，保留 intensity。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.IndexedThreeFieldScatterStoreUsesPermutationAndTail
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_indexed_store3.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>
#include "point_data.hpp"

using pcl_rvv_point_test::makePoints;
using pcl_rvv_point_test::laneValues;

TEST(RVVPointLoadStore, IndexedThreeFieldScatterStoreUsesPermutationAndTail)
{
  constexpr std::size_t count = 37;
  auto points = makePoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());
  constexpr std::size_t kX = offsetof(pcl::PointXYZI, x);
  constexpr std::size_t kY = offsetof(pcl::PointXYZI, y);
  constexpr std::size_t kZ = offsetof(pcl::PointXYZI, z);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    const vuint32m2_t local_reversed = __riscv_vrsub_vx_u32m2(
        __riscv_vid_v_u32m2(vl), static_cast<std::uint32_t>(vl - 1), vl);
    const vuint32m2_t indices =
        __riscv_vadd_vx_u32m2(local_reversed, static_cast<std::uint32_t>(i), vl);
    const vuint32m2_t offsets =
        pcl::rvv_store::byte_offsets_u32m2<pcl::PointXYZI>(indices, vl);

    pcl::rvv_store::scatter_store3_f32m2<kX, kY, kZ>(
        base,
        offsets,
        vl,
        laneValues(1000.0f + static_cast<float>(i), vl),
        laneValues(2000.0f + static_cast<float>(i), vl),
        laneValues(3000.0f + static_cast<float>(i), vl));

    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t point = i + vl - 1 - lane;
      EXPECT_FLOAT_EQ(points[point].x, 1000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].y, 2000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].z, 3000.0f + static_cast<float>(i + lane));
      EXPECT_FLOAT_EQ(points[point].intensity, static_cast<float>(point) + 0.75f);
    }
    i += vl;
  }
}

#endif // __RVV10__
