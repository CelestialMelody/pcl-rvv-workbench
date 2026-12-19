// 从索引位置提取 XYZ，顺序写到三个连续 float 数组。
// 默认复跑 PointXYZI 互素步长测量；显式 XYZ_INDEXED_POINT_TYPE/ORDER 选择研究输入。
// make perf-check BENCH=indexed_xyz_load; 计时入口仍由 xyz_bench.hpp 提供。
#include "xyz_bench.hpp"

#if defined(__RVV10__)
#include <pcl/rvv_point_load.h>
#include <riscv_vector.h>
#endif

#if defined(XYZ_INDEXED_POINT_TYPE)
#define XYZ_STRINGIFY_IMPL(value) #value
#define XYZ_STRINGIFY(value) XYZ_STRINGIFY_IMPL(value)
using Point = pcl::XYZ_INDEXED_POINT_TYPE;
constexpr auto point_name = XYZ_STRINGIFY(XYZ_INDEXED_POINT_TYPE);
constexpr auto index_order = xyz_bench::IndexOrder::XYZ_INDEXED_ORDER;
using Data = xyz_bench::LoadData<true, Point, index_order>;
static_assert(sizeof(Point) == XYZ_INDEXED_POINT_BYTES && alignof(Point) == 16);
static_assert(offsetof(Point, x) == 0 && offsetof(Point, y) == 4 && offsetof(Point, z) == 8);
static_assert(index_order == xyz_bench::IndexOrder::ascending ||
              index_order == xyz_bench::IndexOrder::shuffled);
#else
using Point = xyz_bench::Point;
using Data = xyz_bench::LoadData<true>;
constexpr auto point_name = "PointXYZI";
#endif

#if defined(__RVV10__)
enum class ReadMode { fields, segment, layout };

template <ReadMode Mode, class PointT>
inline __attribute__((always_inline)) void
extract_xyz(const PointT* points, const std::uint32_t* offsets, std::size_t count,
            float* x, float* y, float* z)
{
  constexpr auto kX = offsetof(PointT, x);
  constexpr auto kY = offsetof(PointT, y);
  constexpr auto kZ = offsetof(PointT, z);
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    const auto bytes = __riscv_vle32_v_u32m2(offsets + i, vl);
    vfloat32m2_t vx, vy, vz;
    if constexpr (Mode == ReadMode::segment) {
      static_assert(kY == kX + sizeof(float) && kZ == kY + sizeof(float));
      pcl::rvv_load::indexed_load3_seg_f32m2(&points[0].x, bytes, vl, vx, vy, vz);
    }
    else if constexpr (Mode == ReadMode::fields) {
      pcl::rvv_load::indexed_load3_fields_f32m2<PointT, kX, kY, kZ>(
          reinterpret_cast<const std::uint8_t*>(points), bytes, vl, vx, vy, vz);
    }
    else {
      pcl::rvv_load::indexed_load3_f32m2<PointT, kX, kY, kZ>(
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
  extract_xyz<ReadMode::fields>(points, offsets, count, x, y, z);
}

extern "C" __attribute__((noipa)) void
load_xyz_segment(const Point* points, const std::uint32_t* offsets, std::size_t count,
                 float* x, float* y, float* z)
{
  extract_xyz<ReadMode::segment>(points, offsets, count, x, y, z);
}

#if defined(XYZ_INDEXED_POINT_TYPE)
// x/y/z 不相邻。自动布局选择必须绕过填充值，回退到三次独立读取。
struct alignas(16) GappedPoint {
  float before, x, between_xy, y, between_yz, z, after[2];
};

extern "C" __attribute__((noipa)) void
load_xyz_gapped_layout(const GappedPoint* points, const std::uint32_t* offsets, std::size_t count,
                       float* x, float* y, float* z)
{
  extract_xyz<ReadMode::layout>(points, offsets, count, x, y, z);
}

bool
check_gapped_layout()
{
  std::vector<GappedPoint> points(8);
  for (std::size_t i = 0; i < points.size(); ++i) {
    const float p = static_cast<float>(i);
    points[i] = {101.f, p + 0.25f, 102.f, -p - 0.5f, 103.f, p + 0.75f, {104.f, 105.f}};
  }
  for (const std::size_t count : {0, 1, 8, 15, 16, 17, 31, 32, 33, 37}) {
    std::vector<std::uint32_t> ids(count);
    for (std::size_t i = 0; i < count; ++i)
      ids[i] = static_cast<std::uint32_t>((7 - (i % 8)));
    const auto offsets = xyz_bench::make_byte_offsets<GappedPoint>(ids, points.size());
    std::vector<float> x(count + 2, xyz_bench::guard), y(x), z(x);
    load_xyz_gapped_layout(points.data(), offsets.data(), count,
                           x.data() + 1, y.data() + 1, z.data() + 1);
    for (auto* field : {&x, &y, &z})
      if (field->front() != xyz_bench::guard || field->back() != xyz_bench::guard)
        return false;
    for (std::size_t i = 0; i < count; ++i) {
      const auto& p = points[ids[i]];
      if (x[i + 1] != p.x || y[i + 1] != p.y || z[i + 1] != p.z)
        return false;
    }
  }
  std::cout << "checked gapped XYZ offsets=4,12,20 with sentinels and repeated indices; layout fallback\n";
  return true;
}
#endif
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

#if defined(XYZ_INDEXED_POINT_TYPE)
template <std::size_t NumMethods>
int
check_study(const xyz_bench::Method<Data> (&methods)[NumMethods])
{
  // Verify actual member addresses and the coordinate constructor.
  const Point point = xyz_bench::make_xyz_point<Point>(5);
  const auto* base = reinterpret_cast<const std::uint8_t*>(&point);
  if (reinterpret_cast<const std::uint8_t*>(&point.x) - base != 0 ||
      reinterpret_cast<const std::uint8_t*>(&point.y) - base != 4 ||
      reinterpret_cast<const std::uint8_t*>(&point.z) - base != 8 ||
      point.x != 5.25f || point.y != -5.5f || point.z != 5.75f)
    return 1;

  // All measured sizes and the short/partial-vector boundaries.
  for (const std::size_t count : {0, 1, 8, 15, 16, 17, 31, 32, 33, 37,
                                  64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384,
                                  32768, 65536, 131072, 262144, 524288, 1048576}) {
    Data data(count);
    for (const auto& method : methods) {
      data.reset_output();
      data.run(method.kernel);
      if (!data.correct(method.name))
        return 1;
      std::cout << "checked point_type=" << point_name << " bytes=" << sizeof(Point)
                << " order=" << xyz_bench::order_name(index_order) << " method=" << method.name
                << " points=" << count << " fields=x,y,z guards=ok\n";
    }
  }
  std::vector<std::uint32_t> ids(37);
  for (std::size_t i = 0; i < ids.size(); ++i)
    ids[i] = static_cast<std::uint32_t>(i % 5 == 2 ? 7 : 7 - (i % 8));
  Data repeated(8, ids);
  for (const auto& method : methods) {
    repeated.reset_output();
    repeated.run(method.kernel);
    if (!repeated.correct(method.name))
      return 1;
    std::cout << "checked repeated method=" << method.name << " cloud=8 indices=37\n";
  }
#if defined(__RVV10__)
  if (!check_gapped_layout())
    return 1;
#endif
  return 0;
}

int
export_indices(std::size_t count, xyz_bench::IndexOrder order)
{
  const auto ids = xyz_bench::make_point_indices(count, order);
  static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);
  std::cout.write(reinterpret_cast<const char*>(ids.data()), ids.size() * sizeof(std::uint32_t));
  return std::cout.good() ? 0 : 1;
}
#endif

int
main(int argc, char** argv)
try {
  constexpr xyz_bench::Method<Data> methods[] = {
#if defined(__RVV10__)
      {"field-wise", load_xyz_fields}, {"segment", load_xyz_segment}
#else
      {"compiler-auto-vec", load_xyz_auto}
#endif
  };
#if defined(XYZ_INDEXED_POINT_TYPE)
  const std::string_view option = argc > 1 ? argv[1] : "";
  if (argc == 2 && option == "--check")
    return check_study(methods);
  if (argc == 3 && (option == "--indices" || option == "--indices-local")) {
    std::size_t count = 0;
    if (!xyz_bench::parse_count(argv[2], count) || count == 0 || count > xyz_bench::max_points)
      throw std::invalid_argument("index export requires a valid positive point count");
    return export_indices(count, option == "--indices" ? index_order : xyz_bench::IndexOrder::local_swap);
  }
#endif
  return xyz_bench::run("indexed_xyz_load", argc, argv, methods, point_name);
}
catch (const std::exception& error) {
  std::cerr << "bench_indexed_xyz_load: " << error.what() << '\n';
  return 1;
}
