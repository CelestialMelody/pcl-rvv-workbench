// 点字段读法矩阵，按实际点型、访问方式、原云大小和访问数比较三种/五种方法。
// make access-check、access-benchmark 使用 --check、--measure 等入口。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/src/bench_access_matrix.cpp.md
#include "access_kernels.hpp"
#include <perf/timer.hpp>
#include <riscv_vector.h>

namespace point_access {
template<class P,Fields F,bool Indexed>
typename Data<P,F>::Kernel choose_kernel(std::string_view method)
{
#if !defined(__RVV10__)
  if (method=="compiler-auto-vec") return access_kernel<P,F,Indexed>;
#else
  if constexpr (!has_normal<F>) {
    if (method=="field-wise") return access_kernel<P,F,Indexed,false>;
    if (method=="segment") return access_kernel<P,F,Indexed,true>;
  } else {
    if (method=="fields-fields") return access_kernel<P,F,Indexed,false,false>;
    if (method=="segment-fields") return access_kernel<P,F,Indexed,true,false>;
    if (method=="fields-segment") return access_kernel<P,F,Indexed,false,true>;
    if (method=="segment-segment") return access_kernel<P,F,Indexed,true,true>;
  }
#endif
  throw std::invalid_argument("method not available in this build or workload");
}

template<class P,Fields F>
void check_layout()
{
  static_assert(pcl::traits::offset<P,pcl::fields::x>::value==offsetof(P,x));
  static_assert(pcl::traits::offset<P,pcl::fields::y>::value==offsetof(P,y));
  static_assert(pcl::traits::offset<P,pcl::fields::z>::value==offsetof(P,z));
  static_assert(offsetof(P,x)==0 && offsetof(P,y)==4 && offsetof(P,z)==8 && alignof(P)==16);
  using N=NormalT<P,F>;
  if constexpr (has_normal<F>) {
    static_assert(pcl::traits::offset<N,pcl::fields::normal_x>::value==offsetof(N,normal_x));
    static_assert(pcl::traits::offset<N,pcl::fields::normal_y>::value==offsetof(N,normal_y));
    static_assert(pcl::traits::offset<N,pcl::fields::normal_z>::value==offsetof(N,normal_z));
    static_assert(offsetof(N,normal_y)==offsetof(N,normal_x)+4 && offsetof(N,normal_z)==offsetof(N,normal_y)+4);
  }
  if constexpr (F==Fields::intensity)
    static_assert(pcl::traits::offset<P,pcl::fields::intensity>::value==offsetof(P,intensity));
  if constexpr (has_curvature<F>)
    static_assert(pcl::traits::offset<N,pcl::fields::curvature>::value==offsetof(N,curvature));
}

template<class P,Fields F>
int execute(const Request& r,bool measure,std::size_t iterations,std::size_t round,std::size_t warmup)
{
  check_sizes(r.cloud_size,r.count,r.access);
  check_layout<P,F>();
  const auto kernel=r.access==Access::direct ? choose_kernel<P,F,false>(r.method) : choose_kernel<P,F,true>(r.method);
  Data<P,F> data(r);
  if (!measure) {
    data.run(kernel);
    if (!data.correct(r.method)) return 1;
    std::cout<<"CHECK "<<r.workload<<' '<<access_name(r.access)<<" N="<<r.cloud_size
             <<" M="<<r.count<<' '<<r.method<<" outputs="<<field_count<F><<" guards=ok\n";
    return 0;
  }
  const workbench::perf::HardwareTimer timer;
  for (std::size_t i=0;i<warmup;++i)
    data.run(kernel);
  if (warmup && !data.correct(r.method)) return 1;
  data.reset();
  const auto elapsed=timer.elapsed_ns(iterations,[&]{data.run(kernel);});
  if (elapsed<=0 || !data.correct(r.method)) return 1;
  std::cout<<"{\"benchmark\":\"access_matrix\",\"group\":\""<<r.group
           <<"\",\"workload\":\""<<r.workload<<"\",\"access\":\""<<access_name(r.access)
           <<"\",\"method\":\""<<r.method<<"\",\"cloud_points\":"<<r.cloud_size
           <<",\"points\":"<<r.count<<",\"round\":"<<round<<",\"iterations\":"<<iterations
           <<",\"warmup\":"<<warmup<<",\"total_ns\":"<<elapsed;
  data.write_context(std::cout);
  std::cout<<"}\n";
  return std::cout.good()?0:1;
}

int dispatch(const Request& r,bool measure=false,std::size_t iterations=1,std::size_t round=1,std::size_t warmup=0)
{
#define XYZ_CASE(Type) if (r.workload==#Type) return execute<pcl::Type,Fields::xyz>(r,measure,iterations,round,warmup)
  XYZ_CASE(PointXYZ);
  XYZ_CASE(PointXYZI);
  XYZ_CASE(PointXYZRGB);
  XYZ_CASE(PointXYZRGBA);
  XYZ_CASE(PointNormal);
  XYZ_CASE(PointXYZRGBNormal);
  XYZ_CASE(PointXYZINormal);
#undef XYZ_CASE
  if (r.workload=="xyzi-intensity") return execute<pcl::PointXYZI,Fields::intensity>(r,measure,iterations,round,warmup);
  if (r.workload=="point-normal") return execute<pcl::PointNormal,Fields::normals>(r,measure,iterations,round,warmup);
  if (r.workload=="point-normal-curvature") return execute<pcl::PointNormal,Fields::curvature>(r,measure,iterations,round,warmup);
  if (r.workload=="split-normal-curvature") return execute<pcl::PointXYZ,Fields::split>(r,measure,iterations,round,warmup);
  throw std::invalid_argument("unknown workload");
}

constexpr std::string_view xyz_workloads[]={"PointXYZ","PointXYZI","PointXYZRGB","PointXYZRGBA",
                                            "PointNormal","PointXYZRGBNormal","PointXYZINormal"};
constexpr std::string_view multi_workloads[]={"xyzi-intensity","point-normal","point-normal-curvature","split-normal-curvature"};
constexpr std::size_t xyz_sizes[]={0,1,8,15,16,17,31,32,33,37,64,128,256,512,1024,2048,4096,
                                  32768,65536,131072,262144,524288,1048576};
constexpr std::size_t multi_sizes[]={0,1,8,15,16,17,31,32,33,37,4096,65536};

int check_case(std::string_view work,Access access,std::size_t cloud,std::size_t count)
{
#ifndef __RVV10__
  return dispatch({"check",work,"compiler-auto-vec",access,cloud,count});
#else
  const bool multi_normal=work=="point-normal" || work=="point-normal-curvature" || work=="split-normal-curvature";
  const std::vector<std::string_view> methods=multi_normal?
      std::vector<std::string_view>{"fields-fields","segment-fields","fields-segment","segment-segment"}:
      std::vector<std::string_view>{"field-wise","segment"};
  for (const auto method : methods)
    if (dispatch({"check",work,method,access,cloud,count})) return 1;
  return 0;
#endif
}

#if defined(__RVV10__)
struct alignas(16) Gapped {float fill0,x,fill1,y,fill2,z,fill3,fill4;};
extern "C" __attribute__((noipa)) void gap_direct(const Gapped* p,std::size_t n,float* x,float* y,float* z)
{
  for (std::size_t i=0;i<n;) {
    const auto vl=__riscv_vsetvl_e32m2(n-i);
    vfloat32m2_t a,b,c;
    pcl::rvv_load::strided_load3_f32m2<sizeof(Gapped),4,12,20>(
        reinterpret_cast<const std::uint8_t*>(p+i),vl,a,b,c);
    __riscv_vse32_v_f32m2(x+i,a,vl); __riscv_vse32_v_f32m2(y+i,b,vl); __riscv_vse32_v_f32m2(z+i,c,vl);
    i+=vl;
  }
}
extern "C" __attribute__((noipa)) void gap_indexed(const Gapped* p,const std::uint32_t* off,std::size_t n,float* x,float* y,float* z)
{
  for (std::size_t i=0;i<n;) {
    const auto vl=__riscv_vsetvl_e32m2(n-i);
    const auto bytes=__riscv_vle32_v_u32m2(off+i,vl);
    vfloat32m2_t a,b,c;
    pcl::rvv_load::indexed_load3_f32m2<Gapped,4,12,20>(
        reinterpret_cast<const std::uint8_t*>(p),bytes,vl,a,b,c);
    __riscv_vse32_v_f32m2(x+i,a,vl); __riscv_vse32_v_f32m2(y+i,b,vl); __riscv_vse32_v_f32m2(z+i,c,vl);
    i+=vl;
  }
}
bool check_gap()
{
  std::vector<Gapped> points(37);
  for (std::size_t i=0;i<points.size();++i)
    points[i]={101.f,float(i)+.25f,102.f,-float(i)-.5f,103.f,float(i)+.75f,104.f,105.f};
  for (const auto n : {0u,1u,8u,15u,16u,17u,31u,32u,33u,37u}) {
    for (bool indexed : {false,true}) {
      auto ids=make_ids(indexed?Access::repeated:Access::identity,points.size(),n);
      auto offs=xyz_bench::make_byte_offsets<Gapped>(ids,points.size());
      std::vector<float> x(n+2,xyz_bench::guard),y(x),z(x);
      if (indexed) gap_indexed(points.data(),offs.data(),n,x.data()+1,y.data()+1,z.data()+1);
      else gap_direct(points.data(),n,x.data()+1,y.data()+1,z.data()+1);
      for (auto f : {&x,&y,&z})
        if (f->front()!=xyz_bench::guard || f->back()!=xyz_bench::guard) return false;
      for (std::size_t i=0;i<n;++i) {
        const auto& p=points[ids[i]];
        if (x[i+1]!=p.x || y[i+1]!=p.y || z[i+1]!=p.z) return false;
      }
    }
  }
  std::cout<<"CHECK gaps 4,12,20 direct/indexed repeated guards=ok\n";
  return true;
}
#endif

template<class P,Fields F>
void layout(std::string_view work)
{
  check_layout<P,F>();
  using N=NormalT<P,F>;
  std::cout<<"{\"workload\":\""<<work<<"\",\"point_bytes\":"<<sizeof(P)
           <<",\"point_alignment\":"<<alignof(P)<<",\"xyz_offsets\":["<<offsetof(P,x)<<','<<offsetof(P,y)<<','<<offsetof(P,z)<<']';
  if constexpr (F==Fields::intensity) std::cout<<",\"intensity_offset\":"<<offsetof(P,intensity);
  if constexpr (has_normal<F>) {
    std::cout<<",\"normal_bytes\":"<<sizeof(N)<<",\"normal_offsets\":["<<offsetof(N,normal_x)<<','<<offsetof(N,normal_y)<<','<<offsetof(N,normal_z)<<']';
    if constexpr (has_curvature<F>) std::cout<<",\"curvature_offset\":"<<offsetof(N,curvature);
  }
  std::cout<<"}\n";
}
} // namespace point_access

int main(int argc,char** argv)
try {
  using namespace point_access;
  const std::string_view option=argc>1?argv[1]:"";
  if (argc==2 && option=="--vlen") {
    std::cout<<__riscv_vlenb()*8<<'\n'; return 0;
  }
  if (argc==2 && option=="--layout") {
    layout<pcl::PointXYZ,Fields::xyz>("PointXYZ");
    layout<pcl::PointXYZI,Fields::xyz>("PointXYZI");
    layout<pcl::PointXYZRGB,Fields::xyz>("PointXYZRGB");
    layout<pcl::PointXYZRGBA,Fields::xyz>("PointXYZRGBA");
    layout<pcl::PointNormal,Fields::xyz>("PointNormal");
    layout<pcl::PointXYZRGBNormal,Fields::xyz>("PointXYZRGBNormal");
    layout<pcl::PointXYZINormal,Fields::xyz>("PointXYZINormal");
    layout<pcl::PointXYZI,Fields::intensity>("xyzi-intensity");
    layout<pcl::PointNormal,Fields::normals>("point-normal");
    layout<pcl::PointNormal,Fields::curvature>("point-normal-curvature");
    layout<pcl::PointXYZ,Fields::split>("split-normal-curvature");
    return 0;
  }
  if (argc==5 && option=="--indices")
    return write_ids(make_ids(parse_access(argv[2]),parse_size(argv[3]),parse_size(argv[4])));
  if (argc==4 && option=="--check-case") return dispatch(parse_request(argv[2],parse_size(argv[3])));
  if (argc==2 && option=="--check") {
    for (auto w : xyz_workloads) {
      for (auto n : xyz_sizes)
        for (auto a : {Access::direct,Access::identity,Access::shuffled})
          if (check_case(w,a,n,n)) return 1;
      if (check_case(w,Access::repeated,8,37)) return 1;
    }
    for (auto w : multi_workloads) {
      for (auto n : multi_sizes)
        for (auto a : {Access::direct,Access::identity,Access::shuffled})
          if (check_case(w,a,n,n)) return 1;
      if (check_case(w,Access::repeated,8,37)) return 1;
    }
    for (auto a : {Access::identity,Access::shuffled,Access::stride16})
      if (check_case("PointXYZI",a,1048576,65536)) return 1;
#ifdef __RVV10__
    if (!check_gap()) return 1;
#endif
    return 0;
  }
  if (argc==7 && option=="--measure") {
    const auto r=parse_request(argv[2],parse_size(argv[3]));
    const auto iterations=parse_size(argv[4]),round=parse_size(argv[5]),warmup=parse_size(argv[6]);
    if (!r.count || !iterations || !round) throw std::invalid_argument("positive count, iterations and round required");
    return dispatch(r,true,iterations,round,warmup);
  }
  throw std::invalid_argument("expected --check, --check-case TOKEN COUNT, --layout, --indices ACCESS N M, --vlen or --measure TOKEN COUNT ITERATIONS ROUND WARMUP");
} catch (const std::exception& e) {
  std::cerr<<"access matrix: "<<e.what()<<'\n'; return 1;
}
