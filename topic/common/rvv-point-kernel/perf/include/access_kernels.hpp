// 固定 f32m2 的直接跨步、实际索引和多字段加载热点；各路径写出同序数组。
// 使用 PCL 当前读助手及注册字段偏移。普通侧允许编译器自动向量化。
// 说明见 doc/mirror/topic/common/rvv-point-kernel/perf/include/access_kernels.hpp.md。
#pragma once
#include "access_data.hpp"
#include <pcl/rvv_point_traits.h>
#if defined(__RVV10__)
#include <pcl/rvv_point_load.h>
#include <riscv_vector.h>
#endif

namespace point_access {
#if !defined(__RVV10__)
template<class P,Fields F,bool Indexed>
__attribute__((noipa)) void access_kernel(const P* points,const NormalT<P,F>* normals,
    const std::uint32_t* offsets,const std::uint32_t* normal_offsets,std::size_t count,float* const* out)
{
  float* const output_x=out[0];
  float* const output_y=out[1];
  float* const output_z=out[2];
  float* const output_3=field_count<F> > 3 ? out[3] : nullptr;
  float* const output_4=field_count<F> > 4 ? out[4] : nullptr;
  float* const output_5=field_count<F> > 5 ? out[5] : nullptr;
  float* const output_6=field_count<F> > 6 ? out[6] : nullptr;
  for (std::size_t i=0;i<count;++i) {
    const auto& p=points[Indexed?offsets[i]/sizeof(P):i];
    output_x[i]=p.x; output_y[i]=p.y; output_z[i]=p.z;
    if constexpr (F==Fields::intensity) output_3[i]=p.intensity;
    if constexpr (has_normal<F>) {
      const auto& n=[&]() -> const NormalT<P,F>& {
        if constexpr (F==Fields::split) return normals[Indexed?normal_offsets[i]/sizeof(NormalT<P,F>):i];
        else return p;
      }();
      output_3[i]=n.normal_x; output_4[i]=n.normal_y; output_5[i]=n.normal_z;
      if constexpr (has_curvature<F>) output_6[i]=n.curvature;
    }
  }
}
#else
template<class P,class X,class Y,class Z,bool Indexed,bool Segment>
inline __attribute__((always_inline)) void read_three(const P* source,std::size_t i,
    vuint32m2_t bytes,std::size_t vl,vfloat32m2_t& x,vfloat32m2_t& y,vfloat32m2_t& z)
{
  static_assert(pcl::rvv::kRVVAlignedFloatFields<P,X,Y,Z>);
  constexpr auto a=pcl::traits::offset<P,X>::value;
  constexpr auto b=pcl::traits::offset<P,Y>::value;
  constexpr auto c=pcl::traits::offset<P,Z>::value;
  if constexpr (Segment) static_assert(b==a+4 && c==b+4);
  if constexpr (Indexed) {
    const auto* base=reinterpret_cast<const std::uint8_t*>(source);
    if constexpr (Segment)
      pcl::rvv_load::indexed_load3_seg_f32m2(reinterpret_cast<const float*>(base+a),bytes,vl,x,y,z);
    else
      pcl::rvv_load::indexed_load3_fields_f32m2<P,a,b,c>(base,bytes,vl,x,y,z);
  } else {
    const auto* base=reinterpret_cast<const std::uint8_t*>(source+i);
    if constexpr (Segment)
      pcl::rvv_load::strided_load3_seg_f32m2<sizeof(P)>(reinterpret_cast<const float*>(base+a),vl,x,y,z);
    else
      pcl::rvv_load::strided_load3_fields_f32m2<sizeof(P),a,b,c>(base,vl,x,y,z);
  }
}

template<class P,class Field,bool Indexed>
inline __attribute__((always_inline)) vfloat32m2_t read_one(const P* source,std::size_t i,
    vuint32m2_t bytes,std::size_t vl)
{
  if constexpr (Indexed)
    return pcl::rvv_load::indexed_load_field_f32m2<P,Field>(reinterpret_cast<const std::uint8_t*>(source),bytes,vl);
  else
    return pcl::rvv_load::strided_load_field_f32m2<P,Field>(reinterpret_cast<const std::uint8_t*>(source+i),vl);
}

template<bool Indexed>
inline __attribute__((always_inline)) vuint32m2_t read_offsets(const std::uint32_t* offsets,
    std::size_t i,std::size_t vl)
{
  if constexpr (Indexed) return __riscv_vle32_v_u32m2(offsets+i,vl);
  // The direct specialization never consumes byte offsets. This value is dead.
  else return __riscv_vmv_v_x_u32m2(0,vl);
}

template<class P,Fields F,bool Indexed,bool XYZSegment,bool NormalSegment=false>
__attribute__((noipa)) void access_kernel(const P* points,const NormalT<P,F>* normals,
    const std::uint32_t* offsets,const std::uint32_t* normal_offsets,std::size_t count,float* const* out)
{
  // All variants write XYZ, then normal_x/y/z, then the single extra field.
  using N=NormalT<P,F>;
  float* const output_x=out[0];
  float* const output_y=out[1];
  float* const output_z=out[2];
  float* const output_3=field_count<F> > 3 ? out[3] : nullptr;
  float* const output_4=field_count<F> > 4 ? out[4] : nullptr;
  float* const output_5=field_count<F> > 5 ? out[5] : nullptr;
  float* const output_6=field_count<F> > 6 ? out[6] : nullptr;
  for (std::size_t i=0;i<count;) {
    const auto vl=__riscv_vsetvl_e32m2(count-i);
    const auto bytes=read_offsets<Indexed>(offsets,i,vl);
    vfloat32m2_t x,y,z,nx,ny,nz,single;
    read_three<P,pcl::fields::x,pcl::fields::y,pcl::fields::z,Indexed,XYZSegment>(
        points,i,bytes,vl,x,y,z);
    if constexpr (F==Fields::intensity)
      single=read_one<P,pcl::fields::intensity,Indexed>(points,i,bytes,vl);
    if constexpr (has_normal<F>) {
      const N* source;
      if constexpr (F==Fields::split) source=normals;
      else source=points;
      const auto noff=[&] {
        if constexpr (F==Fields::split) return read_offsets<Indexed>(normal_offsets,i,vl);
        else return bytes;
      }();
      read_three<N,pcl::fields::normal_x,pcl::fields::normal_y,pcl::fields::normal_z,Indexed,NormalSegment>(
          source,i,noff,vl,nx,ny,nz);
      if constexpr (has_curvature<F>)
        single=read_one<N,pcl::fields::curvature,Indexed>(source,i,noff,vl);
    }
    __riscv_vse32_v_f32m2(output_x+i,x,vl);
    __riscv_vse32_v_f32m2(output_y+i,y,vl);
    __riscv_vse32_v_f32m2(output_z+i,z,vl);
    if constexpr (F==Fields::intensity) __riscv_vse32_v_f32m2(output_3+i,single,vl);
    if constexpr (has_normal<F>) {
      __riscv_vse32_v_f32m2(output_3+i,nx,vl);
      __riscv_vse32_v_f32m2(output_4+i,ny,vl);
      __riscv_vse32_v_f32m2(output_5+i,nz,vl);
      if constexpr (has_curvature<F>) __riscv_vse32_v_f32m2(output_6+i,single,vl);
    }
    i+=vl;
  }
}
#endif
} // namespace point_access
