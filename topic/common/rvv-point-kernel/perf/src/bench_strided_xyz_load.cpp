// 比较从连续 PointXYZI 点数组提取 xyz 的三种实现，输出为三个连续 float 数组。
// 工作台运行 make perf-check 检查字段，make perf-asm 查看各热函数的指令。
// 在目标硬件运行 --measure METHOD POINTS ITERATIONS [ROUND [WARMUP]]，成功后输出一行 JSON 样本。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/src/bench_strided_xyz_load.cpp.md
#include "xyz_bench.hpp"
#if defined(__RVV10__)
#include <pcl/rvv_point_load.h>
#include <riscv_vector.h>
#endif

using xyz_bench::Point;
using xyz_bench::kX;
using xyz_bench::kY;
using xyz_bench::kZ;

// 三个外部符号便于按函数反汇编。GCC 的 noipa 保留调用边界，函数内沿用 -O3。
#if defined(__RVV10__)
template <bool Segment>
inline __attribute__((always_inline)) void
extract_xyz(const Point* points, std::size_t count, float* x, float* y, float* z)
{
  for (std::size_t i = 0; i < count;) {
    const std::size_t vl = __riscv_vsetvl_e32m2(count - i);
    vfloat32m2_t vx, vy, vz;
    if constexpr (Segment) {
      pcl::rvv_load::strided_load3_seg_f32m2<sizeof(Point)>(&points[i].x, vl, vx, vy, vz);
    }
    else {
      const auto* base = reinterpret_cast<const std::uint8_t*>(points + i);
      pcl::rvv_load::strided_load3_fields_f32m2<sizeof(Point), kX, kY, kZ>(
          base, vl, vx, vy, vz);
    }
    // 两条 RVV 路径使用完全相同的三次连续写出以及实际返回的活动通道数。
    __riscv_vse32_v_f32m2(x + i, vx, vl);
    __riscv_vse32_v_f32m2(y + i, vy, vl);
    __riscv_vse32_v_f32m2(z + i, vz, vl);
    i += vl;
  }
}

extern "C" __attribute__((noipa)) void
load_xyz_fields(const Point* points, std::size_t count, float* x, float* y, float* z)
{
  extract_xyz<false>(points, count, x, y, z);
}

extern "C" __attribute__((noipa)) void
load_xyz_segment(const Point* points, std::size_t count, float* x, float* y, float* z)
{
  extract_xyz<true>(points, count, x, y, z);
}
#else
extern "C" __attribute__((noipa)) void
load_xyz_auto(const Point* points, std::size_t count, float* x, float* y, float* z)
{
  for (std::size_t i = 0; i < count; ++i) {
    x[i] = points[i].x;
    y[i] = points[i].y;
    z[i] = points[i].z;
  }
}
#endif

int
main(int argc, char** argv)
{
  constexpr xyz_bench::Method<xyz_bench::LoadData<false>> methods[] = {
#if defined(__RVV10__)
      {"field-wise", load_xyz_fields}, {"segment", load_xyz_segment}
#else
      {"compiler-auto-vec", load_xyz_auto}
#endif
  };
  return xyz_bench::run("strided_xyz_load", argc, argv, methods);
}
