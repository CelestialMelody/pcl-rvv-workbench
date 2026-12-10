// 从三个连续 float 数组顺序写回 PointXYZI 的 xyz 字段。
// 使用：make perf-check BENCH=strided_xyz_store，measure 接口由 xyz_bench.hpp 提供。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/src/bench_strided_xyz_store.cpp.md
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
write_xyz(Point* points, std::size_t count, const float* x, const float* y, const float* z)
{
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    const auto vx = __riscv_vle32_v_f32m2(x + i, vl);
    const auto vy = __riscv_vle32_v_f32m2(y + i, vl);
    const auto vz = __riscv_vle32_v_f32m2(z + i, vl);
    if constexpr (Segment) {
      pcl::rvv_store::strided_store3_seg_f32m2<sizeof(Point)>(&points[i].x, vl, vx, vy, vz);
    }
    else {
      pcl::rvv_store::strided_store3_fields_f32m2<sizeof(Point), kX, kY, kZ>(
          reinterpret_cast<std::uint8_t*>(points + i), vl, vx, vy, vz);
    }
    i += vl;
  }
}

extern "C" __attribute__((noipa)) void
store_xyz_fields(Point* points, std::size_t count, const float* x, const float* y, const float* z)
{
  write_xyz<false>(points, count, x, y, z);
}

extern "C" __attribute__((noipa)) void
store_xyz_segment(Point* points, std::size_t count, const float* x, const float* y, const float* z)
{
  write_xyz<true>(points, count, x, y, z);
}
#else
extern "C" __attribute__((noipa)) void
store_xyz_auto(Point* points, std::size_t count, const float* x, const float* y, const float* z)
{
  for (std::size_t i = 0; i < count; ++i) {
    points[i].x = x[i];
    points[i].y = y[i];
    points[i].z = z[i];
  }
}
#endif

int
main(int argc, char** argv)
{
  constexpr xyz_bench::Method<xyz_bench::StoreData<false>> methods[] = {
#if defined(__RVV10__)
      {"field-wise", store_xyz_fields}, {"segment", store_xyz_segment}
#else
      {"compiler-auto-vec", store_xyz_auto}
#endif
  };
  return xyz_bench::run("strided_xyz_store", argc, argv, methods);
}
