/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 *  Point Cloud Library (PCL) - www.pointclouds.org
 *  Copyright (c) 2026-, Open Perception Inc.
 *
 *  All rights reserved
 */

// 用途：为本主题测试生成可区分字段的数据，构造输入向量并读回结果。
// 输入：点数或当前 vl；输出：标量点数组、向量输入或向量通道值。
// 使用：由 test_*.cpp 按需包含。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/test/include/point_data.hpp.md
#pragma once
#include <pcl/point_types.h>
#include <cstddef>
#include <vector>
#if defined(__RVV10__)
#include <riscv_vector.h>
#endif

namespace pcl_rvv_point_test {

// 各字段采用不同偏移，便于核对字段与点位置。
inline std::vector<pcl::PointXYZI>
makePoints(const std::size_t count)
{
  std::vector<pcl::PointXYZI> points(count);
  for (std::size_t i = 0; i < count; ++i) {
    points[i].x = static_cast<float>(i);
    points[i].y = static_cast<float>(i) + 0.25f;
    points[i].z = static_cast<float>(i) + 0.5f;
    points[i].intensity = static_cast<float>(i) + 0.75f;
  }
  return points;
}

// xyz、normal、intensity 和 curvature 分别赋值，检查写入隔离。
inline std::vector<pcl::PointXYZINormal>
makeNormalPoints(const std::size_t count)
{
  std::vector<pcl::PointXYZINormal> points(count);
  for (std::size_t i = 0; i < count; ++i) {
    const float value = static_cast<float>(i);
    points[i].x = value + 0.1f;
    points[i].y = value + 0.2f;
    points[i].z = value + 0.3f;
    points[i].intensity = value + 0.4f;
    points[i].normal_x = value + 1.1f;
    points[i].normal_y = value + 1.2f;
    points[i].normal_z = value + 1.3f;
    points[i].curvature = value + 1.4f;
  }
  return points;
}

#if defined(__RVV10__)
// 直接存到标量数组，调用方用成员值或独立期望值比较。
inline std::vector<float>
readVector(const vfloat32m2_t value, const std::size_t vl)
{
  std::vector<float> result(vl);
  __riscv_vse32_v_f32m2(result.data(), value, vl);
  return result;
}

// 输入通道采用 base+lane，索引存储可以独立核对每个目标点。
inline vfloat32m2_t
laneValues(const float base, const std::size_t vl)
{
  std::vector<float> values(vl);
  for (std::size_t lane = 0; lane < vl; ++lane)
    values[lane] = base + static_cast<float>(lane);
  return __riscv_vle32_v_f32m2(values.data(), vl);
}
#endif
} // namespace pcl_rvv_point_test
