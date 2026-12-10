// 从三个连续 float 数组散写 PointXYZI 的 xyz，目标索引构成无重复排列。
// 使用：make perf-check BENCH=indexed_xyz_store，measure 接口由 xyz_bench.hpp 提供。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/src/bench_indexed_xyz_store.cpp.md
#include "xyz_bench.hpp"
#if defined(__RVV10__)
#include <pcl/rvv_point_store.h>
#include <riscv_vector.h>
#endif

using xyz_bench::Point;
using xyz_bench::kX;
using xyz_bench::kY;
using xyz_bench::kZ;

#if defined(__RVV10__)
template <bool Segment>
inline __attribute__((always_inline)) void
write_xyz(Point* points, const std::uint32_t* offsets, std::size_t count,
          const float* x, const float* y, const float* z)
{
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    const auto bytes = __riscv_vle32_v_u32m2(offsets + i, vl);
    const auto vx = __riscv_vle32_v_f32m2(x + i, vl);
    const auto vy = __riscv_vle32_v_f32m2(y + i, vl);
    const auto vz = __riscv_vle32_v_f32m2(z + i, vl);
    if constexpr (Segment) {
      pcl::rvv_store::scatter_store3_seg_f32m2(&points[0].x, bytes, vl, vx, vy, vz);
    }
    else {
      pcl::rvv_store::scatter_store3_fields_f32m2<kX, kY, kZ>(
          reinterpret_cast<std::uint8_t*>(points), bytes, vl, vx, vy, vz);
    }
    i += vl;
  }
}

extern "C" __attribute__((noipa)) void
store_xyz_fields(Point* points, const std::uint32_t* offsets, std::size_t count,
                 const float* x, const float* y, const float* z)
{
  write_xyz<false>(points, offsets, count, x, y, z);
}

extern "C" __attribute__((noipa)) void
store_xyz_segment(Point* points, const std::uint32_t* offsets, std::size_t count,
                  const float* x, const float* y, const float* z)
{
  write_xyz<true>(points, offsets, count, x, y, z);
}
#else
extern "C" __attribute__((noipa)) void
store_xyz_auto(Point* points, const std::uint32_t* offsets, std::size_t count,
               const float* x, const float* y, const float* z)
{
  for (std::size_t i = 0; i < count; ++i) {
    auto& point = points[offsets[i] / sizeof(Point)];
    point.x = x[i];
    point.y = y[i];
    point.z = z[i];
  }
}
#endif

int
main(int argc, char** argv)
{
  constexpr xyz_bench::Method<xyz_bench::StoreData<true>> methods[] = {
#if defined(__RVV10__)
      {"field-wise", store_xyz_fields}, {"segment", store_xyz_segment}
#else
      {"compiler-auto-vec", store_xyz_auto}
#endif
  };
  return xyz_bench::run("indexed_xyz_store", argc, argv, methods);
}
