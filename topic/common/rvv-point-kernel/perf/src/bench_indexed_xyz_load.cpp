// 从 PointXYZI 的索引位置提取 xyz，顺序写到三个连续 float 数组。
// 使用：make perf-check BENCH=indexed_xyz_load，measure 接口由 xyz_bench.hpp 提供。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_load.cpp.md
#include "xyz_bench.hpp"
#if defined(__RVV10__)
#include <pcl/rvv_point_load.h>
#include <riscv_vector.h>
#endif

using xyz_bench::Point;
using xyz_bench::kX;
using xyz_bench::kY;
using xyz_bench::kZ;

#if defined(__RVV10__)
template <bool Segment>
inline __attribute__((always_inline)) void
extract_xyz(const Point* points, const std::uint32_t* offsets, std::size_t count,
            float* x, float* y, float* z)
{
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    const auto bytes = __riscv_vle32_v_u32m2(offsets + i, vl);
    vfloat32m2_t vx, vy, vz;
    if constexpr (Segment) {
      pcl::rvv_load::indexed_load3_seg_f32m2(&points[0].x, bytes, vl, vx, vy, vz);
    }
    else {
      pcl::rvv_load::indexed_load3_fields_f32m2<Point, kX, kY, kZ>(
          reinterpret_cast<const std::uint8_t*>(points), bytes, vl, vx, vy, vz);
    }
    __riscv_vse32_v_f32m2(x + i, vx, vl);
    __riscv_vse32_v_f32m2(y + i, vy, vl);
    __riscv_vse32_v_f32m2(z + i, vz, vl);
    i += vl;
  }
}

extern "C" __attribute__((noipa)) void
load_xyz_fields(const Point* points, const std::uint32_t* offsets, std::size_t count,
                float* x, float* y, float* z)
{
  extract_xyz<false>(points, offsets, count, x, y, z);
}

extern "C" __attribute__((noipa)) void
load_xyz_segment(const Point* points, const std::uint32_t* offsets, std::size_t count,
                 float* x, float* y, float* z)
{
  extract_xyz<true>(points, offsets, count, x, y, z);
}
#else
extern "C" __attribute__((noipa)) void
load_xyz_auto(const Point* points, const std::uint32_t* offsets, std::size_t count,
              float* x, float* y, float* z)
{
  for (std::size_t i = 0; i < count; ++i) {
    const auto& point = points[offsets[i] / sizeof(Point)];
    x[i] = point.x;
    y[i] = point.y;
    z[i] = point.z;
  }
}
#endif

int
main(int argc, char** argv)
{
  constexpr xyz_bench::Method<xyz_bench::LoadData<true>> methods[] = {
#if defined(__RVV10__)
      {"field-wise", load_xyz_fields}, {"segment", load_xyz_segment}
#else
      {"compiler-auto-vec", load_xyz_auto}
#endif
  };
  return xyz_bench::run("indexed_xyz_load", argc, argv, methods);
}
