// 为直接、索引及多字段读取提供相同坐标、独立期望值及首尾保护值。
// 与首轮 xyz_data.hpp 共用实际值。说明见 doc/mirror/topic/common/rvv-point-kernel/perf/include/access_data.hpp.md。
#pragma once
#include "access_input.hpp"
#include "xyz_data.hpp"
#include <array>
#include <cmath>

namespace point_access {
enum class Fields { xyz, intensity, normals, curvature, split };
template<Fields F> constexpr bool has_normal=F==Fields::normals || F==Fields::curvature || F==Fields::split;
template<Fields F> constexpr bool has_curvature=F==Fields::curvature || F==Fields::split;
template<Fields F> constexpr std::size_t field_count=F==Fields::xyz ? 3 : (F==Fields::intensity ? 4 : (F==Fields::normals ? 6 : 7));
template<class PointT,Fields F> using NormalT=std::conditional_t<F==Fields::split,pcl::Normal,PointT>;

template<class PointT,Fields F>
struct Data {
  using NormalPoint=NormalT<PointT,F>;
  using Kernel=void(*)(const PointT*,const NormalPoint*,const std::uint32_t*,const std::uint32_t*,
                        std::size_t,float* const*);
  static constexpr auto fields=field_count<F>;
  std::vector<PointT> points;
  std::vector<NormalPoint> normals;
  std::vector<std::uint32_t> ids, offsets, normal_offsets;
  std::array<std::vector<float>,fields> out;
  std::array<float*,fields> output;
  const Access access;
  const std::size_t count;

  explicit Data(const Request& r):points(r.cloud_size),access(r.access),count(r.count)
  {
    check_sizes(r.cloud_size,count,access);
    if (access==Access::neighbors) {
      if constexpr (std::is_same_v<PointT,pcl::PointXYZ> && F==Fields::xyz) {
        auto trace=read_trace();
        if (trace.xyz.size()!=points.size() || trace.indices.size()!=count)
          throw std::invalid_argument("trace dimensions differ");
        ids=std::move(trace.indices);
        for (std::size_t i=0;i<points.size();++i) {
          const auto& p=trace.xyz[i];
          points[i]=PointT(p[0],p[1],p[2]);
        }
      } else throw std::invalid_argument("neighbor trace requires PointXYZ");
    } else {
      for (std::size_t i=0;i<points.size();++i)
        points[i]=xyz_bench::make_xyz_point<PointT>(i);
      if (access!=Access::direct)
        ids=make_ids(access,points.size(),count);
    }
    if (access!=Access::direct)
      offsets=xyz_bench::make_byte_offsets<PointT>(ids,points.size());
    if constexpr (F==Fields::split) {
      normals.resize(points.size());
      for (std::size_t i=0;i<normals.size();++i) {
        const float p=static_cast<float>(i);
        normals[i].normal_x=-p-2.f;
        normals[i].normal_y=p+3.f;
        normals[i].normal_z=-p-4.f;
        normals[i].data_n[3]=5.f;
        normals[i].curvature=p+6.f;
      }
      if (access!=Access::direct)
        normal_offsets=xyz_bench::make_byte_offsets<NormalPoint>(ids,normals.size());
    }
    for (std::size_t i=0;i<fields;++i) {
      out[i].assign(count+2,xyz_bench::guard);
      output[i]=out[i].data()+1;
    }
  }

  void run(Kernel kernel)
  {
    kernel(points.data(),normals.data(),offsets.data(),normal_offsets.data(),count,output.data());
  }

  void reset()
  {
    for (auto& field : out)
      std::fill(field.begin(),field.end(),xyz_bench::guard);
  }

  bool correct(std::string_view name) const
  {
    for (std::size_t f=0;f<fields;++f)
      if (out[f].front()!=xyz_bench::guard || out[f].back()!=xyz_bench::guard) {
        std::cerr<<"output guard changed: "<<name<<" field="<<f<<'\n'; return false;
      }
    for (std::size_t i=0;i<count;++i) {
      const std::size_t id=access==Access::direct ? i : ids[i];
      if (id>=points.size() || (access!=Access::direct && offsets[i]!=id*sizeof(PointT)))
        return false;
      if constexpr (F==Fields::split)
        if (access!=Access::direct && normal_offsets[i]!=id*sizeof(NormalPoint))
          return false;
      const auto& p=points[id];
      std::array<float,fields> expected{};
      expected[0]=p.x; expected[1]=p.y; expected[2]=p.z;
      if constexpr (F==Fields::intensity) expected[3]=p.intensity;
      if constexpr (has_normal<F>) {
        const auto& n=[&]() -> const NormalPoint& {
          if constexpr (F==Fields::split) return normals[id];
          else return p;
        }();
        expected[3]=n.normal_x; expected[4]=n.normal_y; expected[5]=n.normal_z;
        if constexpr (has_curvature<F>) expected[6]=n.curvature;
      }
      for (std::size_t f=0;f<fields;++f)
        if (out[f][i+1]!=expected[f]) {
          std::cerr<<"output mismatch: "<<name<<" lane="<<i<<" ID="<<id<<" field="<<f
                   <<" expected="<<expected[f]<<" actual="<<out[f][i+1]<<'\n';
          return false;
        }
    }
    // Packed RGB/RGBA is an integer bit pattern even when PCL registers RGB as float.
    if constexpr (std::is_same_v<PointT,pcl::PointXYZRGB> ||
                  std::is_same_v<PointT,pcl::PointXYZRGBA> ||
                  std::is_same_v<PointT,pcl::PointXYZRGBNormal>) {
      for (std::size_t i=0;i<points.size();++i)
        if (points[i].rgba!=(0xa5000000u|(static_cast<std::uint32_t>(i)&0xffffffu)))
          return false;
    }
    return true;
  }

  std::uint64_t index_digest() const
  {
    if (access==Access::direct)
      return xyz_bench::index_digest(make_ids(Access::direct,points.size(),count));
    return xyz_bench::index_digest(ids);
  }

  void write_context(std::ostream& s) const
  {
    s<<",\"point_bytes\":"<<sizeof(PointT)
     <<",\"normal_bytes\":"<<(F==Fields::split?sizeof(NormalPoint):0)
     <<",\"output_fields\":"<<fields<<",\"index_digest\":"<<index_digest()
     <<",\"offset_digest\":"<<(access==Access::direct?0:xyz_bench::index_digest(offsets))
     <<",\"normal_offset_digest\":"<<((access!=Access::direct && F==Fields::split)
                                        ?xyz_bench::index_digest(normal_offsets):0);
  }
};
} // namespace point_access
