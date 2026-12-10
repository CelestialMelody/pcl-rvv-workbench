/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：按 curvature 标签使用点字节偏移完成索引读写。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.NamedFieldIndexedLoadAndScatterStoreUsePointOffsets
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_curvature_indexed.cpp.md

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

TEST(RVVPointLoadStore, NamedFieldIndexedLoadAndScatterStoreUsePointOffsets)
{
  constexpr std::size_t count = 37;
  auto points = makeNormalPoints(count);
  auto* base = reinterpret_cast<std::uint8_t*>(points.data());

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    const vuint32m2_t local_reversed = __riscv_vrsub_vx_u32m2(
        __riscv_vid_v_u32m2(vl), static_cast<std::uint32_t>(vl - 1), vl);
    const vuint32m2_t indices =
        __riscv_vadd_vx_u32m2(local_reversed, static_cast<std::uint32_t>(i), vl);
    const vuint32m2_t offsets =
        pcl::rvv_load::byte_offsets_u32m2<pcl::PointXYZINormal>(indices, vl);

    const vfloat32m2_t loaded =
        pcl::rvv_load::indexed_load_field_f32m2<pcl::PointXYZINormal,
                                                pcl::fields::curvature>(
            base, offsets, vl);
    pcl::rvv_store::scatter_store_field_f32m2<pcl::PointXYZINormal,
                                              pcl::fields::curvature>(
        base, offsets, __riscv_vfadd_vf_f32m2(loaded, 20.0f, vl), vl);

    const auto values =
        readVector(pcl::rvv_load::indexed_load_field_f32m2<pcl::PointXYZINormal,
                                                           pcl::fields::curvature>(
                       base, offsets, vl),
                   vl);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t point = i + vl - 1 - lane;
      EXPECT_FLOAT_EQ(values[lane], static_cast<float>(point) + 21.4f);
      EXPECT_FLOAT_EQ(points[point].normal_x, static_cast<float>(point) + 1.1f);
      EXPECT_FLOAT_EQ(points[point].normal_y, static_cast<float>(point) + 1.2f);
    }
    i += vl;
  }
}

#endif // __RVV10__
