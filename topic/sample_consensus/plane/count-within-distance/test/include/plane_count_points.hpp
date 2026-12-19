// 为公开计数与路径检查构造注册字段有前缀、间隔或不能安全按字段读取的点型。
// 说明见 doc/mirror/topic/sample_consensus/plane/count-within-distance/test/include/plane_count_points.hpp.md。
#pragma once
#include <pcl/point_types.h>
#include <pcl/rvv_point_traits.h>
#include <cstddef>
#include <cstdint>

struct PlanePointWithPrefix {
  float tag = 100;
  PCL_ADD_POINT4D;
};

struct PlanePointWithGaps {
  float tag = 100;
  float x, gap_xy = 100, y, gap_yz = 100, z;
  // Other model methods require PCL's map interface. The test initializes the map
  // and named coordinates consistently; the count reads the named coordinates.
  alignas(16) float data[4];
  PCL_ADD_EIGEN_MAPS_POINT4D;
};

struct PlanePointWithUnregisteredXYZ {
  PCL_ADD_POINT4D;
  float intensity = 100;
};

#pragma pack(push, 1)
struct alignas(16) PlanePointWithUnalignedXYZ {
  char tag = 42;
  float x, y, z;
  char padding[3];
  float data[4];
  PCL_ADD_EIGEN_MAPS_POINT4D;
};
#pragma pack(pop)

// A logical 4 GiB cloud needs only a few thousand pages. The user-defined
// constructor initializes the coordinates only; the padding is never read.
struct PlaneWidePoint {
  PCL_ADD_POINT4D;
  std::uint8_t padding[(1u << 20) - 16];
  PlaneWidePoint() { x = y = z = 0; data[3] = 1; }
};

POINT_CLOUD_REGISTER_POINT_STRUCT(PlanePointWithPrefix, (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(PlanePointWithGaps, (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(PlanePointWithUnregisteredXYZ, (float, intensity, intensity))
POINT_CLOUD_REGISTER_POINT_STRUCT(PlanePointWithUnalignedXYZ, (float, x, x)(float, y, y)(float, z, z))
POINT_CLOUD_REGISTER_POINT_STRUCT(PlaneWidePoint, (float, x, x)(float, y, y)(float, z, z))

namespace plane_count_test {
template <typename PointT>
constexpr bool field_layout = pcl::rvv::kRVVAlignedFloatFields<PointT, pcl::fields::x, pcl::fields::y, pcl::fields::z>;
static_assert(field_layout<pcl::PointXYZI> && field_layout<PlanePointWithPrefix> && field_layout<PlanePointWithGaps>);
static_assert(!field_layout<PlanePointWithUnregisteredXYZ> && !field_layout<PlanePointWithUnalignedXYZ>);
static_assert(offsetof(PlanePointWithPrefix, x) != 0);
static_assert(offsetof(PlanePointWithGaps, y) - offsetof(PlanePointWithGaps, x) == 8);
static_assert(offsetof(PlanePointWithUnalignedXYZ, x) == 1 && offsetof(PlanePointWithUnalignedXYZ, data) == 16);
static_assert(sizeof(PlaneWidePoint) == 1u << 20 && field_layout<PlaneWidePoint>);

template <typename PointT>
void set_point(PointT& point, float x, float y, float z)
{
  point.x = x;
  point.y = y;
  point.z = z;
  point.data[0] = x;
  point.data[1] = y;
  point.data[2] = z;
  point.data[3] = 97; // 计数的齐次坐标使用 1。
}
} // namespace plane_count_test
