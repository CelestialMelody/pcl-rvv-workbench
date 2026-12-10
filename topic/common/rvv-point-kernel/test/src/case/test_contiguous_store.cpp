/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：连续数组与紧密打包的三/四字段存储结果。
// 运行：make verify TEST_FILTER=RVVPointLoadStore.ContiguousStoreFamiliesWriteThreeAndFourFields
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_contiguous_store.cpp.md

#include <gtest/gtest.h>
#include <cstddef>
#include <vector>

#if defined(__RVV10__)
#include <pcl/point_types.h>
#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_store.h>

TEST(RVVPointLoadStore, ContiguousStoreFamiliesWriteThreeAndFourFields)
{
  constexpr std::size_t count = 37;
  std::vector<float> plain3_0(count, -1.0f);
  std::vector<float> plain3_1(count, -1.0f);
  std::vector<float> plain3_2(count, -1.0f);
  std::vector<float> plain4_0(count, -1.0f);
  std::vector<float> plain4_1(count, -1.0f);
  std::vector<float> plain4_2(count, -1.0f);
  std::vector<float> plain4_3(count, -1.0f);
  std::vector<float> packed3(count * 3, -1.0f);
  std::vector<float> packed4(count * 4, -1.0f);

  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    const vfloat32m2_t v0 = __riscv_vfmv_v_f_f32m2(10.0f, vl);
    const vfloat32m2_t v1 = __riscv_vfmv_v_f_f32m2(20.0f, vl);
    const vfloat32m2_t v2 = __riscv_vfmv_v_f_f32m2(30.0f, vl);
    const vfloat32m2_t v3 = __riscv_vfmv_v_f_f32m2(40.0f, vl);
    pcl::rvv_store::contiguous_store3_f32m2(
        plain3_0.data() + i, plain3_1.data() + i, plain3_2.data() + i, vl, v0, v1, v2);
    pcl::rvv_store::contiguous_seg3_store_f32m2(packed3.data() + i * 3, vl, v0, v1, v2);
    pcl::rvv_store::contiguous_store4_f32m2(plain4_0.data() + i,
                                            plain4_1.data() + i,
                                            plain4_2.data() + i,
                                            plain4_3.data() + i,
                                            vl,
                                            v0,
                                            v1,
                                            v2,
                                            v3);
    pcl::rvv_store::contiguous_seg4_store_f32m2(
        packed4.data() + i * 4, vl, v0, v1, v2, v3);
    for (std::size_t lane = 0; lane < vl; ++lane) {
      const std::size_t point = i + lane;
      EXPECT_FLOAT_EQ(plain3_0[point], 10.0f);
      EXPECT_FLOAT_EQ(plain3_1[point], 20.0f);
      EXPECT_FLOAT_EQ(plain3_2[point], 30.0f);
      EXPECT_FLOAT_EQ(plain4_0[point], 10.0f);
      EXPECT_FLOAT_EQ(plain4_1[point], 20.0f);
      EXPECT_FLOAT_EQ(plain4_2[point], 30.0f);
      EXPECT_FLOAT_EQ(plain4_3[point], 40.0f);
      EXPECT_FLOAT_EQ(packed3[point * 3 + 0], 10.0f);
      EXPECT_FLOAT_EQ(packed3[point * 3 + 1], 20.0f);
      EXPECT_FLOAT_EQ(packed3[point * 3 + 2], 30.0f);
      EXPECT_FLOAT_EQ(packed4[point * 4 + 0], 10.0f);
      EXPECT_FLOAT_EQ(packed4[point * 4 + 1], 20.0f);
      EXPECT_FLOAT_EQ(packed4[point * 4 + 2], 30.0f);
      EXPECT_FLOAT_EQ(packed4[point * 4 + 3], 40.0f);
    }
    i += vl;
  }
}

#endif // __RVV10__
