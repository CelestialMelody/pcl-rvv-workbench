// 按注册字段标签索引读取三个 float 字段，编译时按字段间距选取指令。
// 调用者传入记录数组的基址与各通道的记录字节偏移，结果写入三个向量。
// 说明见 doc/mirror/topic/common/rvv-point-kernel/include/rvv_point_load_candidate.hpp.md。
#pragma once

#include <pcl/rvv_point_load.h>
#include <pcl/rvv_point_traits.h>

#include <cstddef>
#include <cstdint>

#if defined(__RVV10__)
namespace pcl_rvv_workbench {

template <typename PointT, typename Field0, typename Field1, typename Field2>
inline void
indexed_load3_f32m2(const std::uint8_t* base,
                          vuint32m2_t offsets,
                          std::size_t vl,
                          vfloat32m2_t& v0,
                          vfloat32m2_t& v1,
                          vfloat32m2_t& v2)
{
  static_assert(pcl::rvv::kRVVAlignedFloatFields<PointT, Field0, Field1, Field2>,
                "Fields must be registered single floats with aligned byte offsets.");
  constexpr auto offset0 = pcl::traits::offset<PointT, Field0>::value;
  constexpr auto offset1 = pcl::traits::offset<PointT, Field1>::value;
  constexpr auto offset2 = pcl::traits::offset<PointT, Field2>::value;

  if constexpr (offset1 == offset0 + sizeof(float) && offset2 == offset1 + sizeof(float)) {
    pcl::rvv_load::indexed_load3_seg_f32m2(
        reinterpret_cast<const float*>(base + offset0), offsets, vl, v0, v1, v2);
  } else {
    pcl::rvv_load::indexed_load3_fields_f32m2<PointT, offset0, offset1, offset2>(
        base, offsets, vl, v0, v1, v2);
  }
}

} // namespace pcl_rvv_workbench
#endif // __RVV10__
