// 首轮球模型公开计数的正式重放，复用实际点号与原夹具。
// 本次补充实验的主测不包含此可选入口的重新计时。
#include "access_input.hpp"
#include "xyz_data.hpp"
#include <pcl/sample_consensus/sac_model_sphere.h>
#include <perf/timer.hpp>
#include <riscv_vector.h>
#include <cmath>

using namespace point_access;
#ifndef __RVV10__
constexpr std::string_view method="compiler-auto-vec";
#elif defined(ACCESS_SPHERE_FIELDS)
constexpr std::string_view method="field-wise";
#else
constexpr std::string_view method="segment";
#endif
constexpr float cx=1.f,cy=-2.f,cz=.5f,radius=1.35f;
constexpr double threshold=.18;

template<class P>
typename pcl::PointCloud<P>::Ptr make_cloud(std::size_t points)
{
  auto cloud=pcl::make_shared<pcl::PointCloud<P>>();
  cloud->resize(points);
  for (std::size_t i=0;i<points;++i) {
    auto p=xyz_bench::make_xyz_point<P>(i);
    const float t=static_cast<float>(i%8192)/8192.f;
    p.x=cx+2.f*std::sin(t*17.f);
    p.y=cy+1.2f*std::cos(t*19.f);
    p.z=cz+.8f*std::sin(t*23.f);
    (*cloud)[i]=p;
  }
  return cloud;
}
template<class P>
__attribute__((noipa)) std::size_t sphere_public_call(const pcl::SampleConsensusModelSphere<P>& model,
                                                       const Eigen::VectorXf& coeff)
{
  using Model=pcl::SampleConsensusModelSphere<P>;
  return model.Model::countWithinDistance(coeff,threshold);
}
template<class P>
int execute(const Request& req,bool measure=false,std::size_t iterations=1,std::size_t number=1,std::size_t warmup=0)
{
  if (req.method!=method || req.cloud_size!=req.count)
    throw std::invalid_argument("sphere replay requires the original full-list input and named method");
  if (req.access!=Access::identity && req.access!=Access::shuffled && req.access!=Access::repeated)
    throw std::invalid_argument("unsupported sphere replay order");
  check_sizes(req.cloud_size,req.count,req.access);
  auto cloud=make_cloud<P>(req.cloud_size);
  auto ids=make_ids(req.access,req.cloud_size,req.count);
  pcl::Indices indices(ids.begin(),ids.end());
  const pcl::SampleConsensusModelSphere<P> model(cloud,indices);
  if (*model.getIndices()!=indices) throw std::runtime_error("sphere point list changed");
  Eigen::VectorXf coeff(4);coeff<<cx,cy,cz,radius;
  std::size_t expected=0;
  for (auto id:ids) {
    const auto& p=(*cloud)[id];
    const double dx=double(p.x)-cx,dy=double(p.y)-cy,dz=double(p.z)-cz;
    expected+=std::abs(std::sqrt(dx*dx+dy*dy+dz*dz)-radius)<=threshold;
  }
  std::size_t count=sphere_public_call(model,coeff);
  if (count!=expected) throw std::runtime_error("sphere reference count mismatch");
  if (!measure) {
    std::cout<<"CHECK "<<req.workload<<' '<<access_name(req.access)<<" N="<<req.cloud_size<<" M="<<req.count
             <<' '<<method<<" inliers="<<count<<" index_digest="<<xyz_bench::index_digest(ids)<<'\n';
    return 0;
  }
  const workbench::perf::HardwareTimer timer;
  for (std::size_t i=0;i<warmup;++i) sphere_public_call(model,coeff);
  const auto elapsed=timer.elapsed_ns(iterations,[&]{count=sphere_public_call(model,coeff);});
  if (count!=expected || elapsed<=0) throw std::runtime_error("sphere timed count mismatch");
  std::cout<<"{\"benchmark\":\"access_sphere\",\"group\":\""<<req.group
           <<"\",\"workload\":\""<<req.workload<<"\",\"access\":\""<<access_name(req.access)
           <<"\",\"method\":\""<<method<<"\",\"cloud_points\":"<<req.cloud_size
           <<",\"points\":"<<req.count<<",\"round\":"<<number<<",\"iterations\":"<<iterations
           <<",\"warmup\":"<<warmup<<",\"total_ns\":"<<elapsed
           <<",\"point_bytes\":"<<sizeof(P)<<",\"normal_bytes\":0,\"output_fields\":0"
           <<",\"inliers\":"<<count<<",\"expected_inliers\":"<<expected
           <<",\"index_digest\":"<<xyz_bench::index_digest(ids)<<"}\n";
  return std::cout.good()?0:1;
}
int dispatch(const Request& r,bool measure=false,std::size_t it=1,std::size_t round=1,std::size_t warmup=0)
{
  if (r.workload=="sphere-PointXYZ") return execute<pcl::PointXYZ>(r,measure,it,round,warmup);
  if (r.workload=="sphere-PointXYZRGBNormal") return execute<pcl::PointXYZRGBNormal>(r,measure,it,round,warmup);
  throw std::invalid_argument("unsupported sphere point type");
}
int main(int argc,char** argv)
try {
  const std::string_view option=argc>1?argv[1]:"";
  if (argc==2 && option=="--vlen") {std::cout<<__riscv_vlenb()*8<<'\n';return 0;}
  if (argc==5 && option=="--indices") return write_ids(make_ids(parse_access(argv[2]),parse_size(argv[3]),parse_size(argv[4])));
  if (argc==4 && option=="--check-case") return dispatch(parse_request(argv[2],parse_size(argv[3])));
  if (argc==2 && option=="--check") {
    for (auto w : {"sphere-PointXYZ","sphere-PointXYZRGBNormal"}) {
      for (auto n : {0u,1u,8u,15u,16u,17u,31u,32u,33u,37u,65536u,1048576u})
        for (auto a : {Access::identity,Access::shuffled})
          if (dispatch({"check",w,method,a,n,n})) return 1;
      if (dispatch({"check",w,method,Access::repeated,37,37})) return 1;
    }
    return 0;
  }
  if (argc==7 && option=="--measure") {
    const auto r=parse_request(argv[2],parse_size(argv[3]));
    auto it=parse_size(argv[4]),round=parse_size(argv[5]),warmup=parse_size(argv[6]);
    if (!r.count || !it || !round) throw std::invalid_argument("positive count, iteration and round required");
    return dispatch(r,true,it,round,warmup);
  }
  throw std::invalid_argument("expected --check, --check-case, --indices, --vlen or --measure");
} catch (const std::exception& e) {std::cerr<<"sphere replay: "<<e.what()<<'\n';return 1;}
