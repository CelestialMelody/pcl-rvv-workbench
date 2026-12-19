// 按注册字段标签索引读取三个 float 字段，将字段偏移交给 PCL 选择加载指令。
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
  using Layout = pcl::rvv::Fields<PointT, Field0, Field1, Field2>;
  static_assert(Layout::alignedF32,
                "Fields must be registered single floats with aligned byte offsets.");
  pcl::rvv_load::indexed_load3_f32m2<
      PointT, Layout::offsets[0], Layout::offsets[1], Layout::offsets[2]>(
      base, offsets, vl, v0, v1, v2);
}

} // namespace pcl_rvv_workbench
#endif // __RVV10__
