// 普通平面公开计数在 N/M 与稀疏递增子集上的完整调用复验。
// 原 PCL 及独立逐字段候选用相同夹具、真实点号、公开虚函数与阈值。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/src/bench_access_plane.cpp.md
#include "access_input.hpp"
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_plane.h>
#include <perf/timer.hpp>
#include <riscv_vector.h>
#include <cmath>
#include <limits>
#include <type_traits>

using Point=pcl::PointXYZI;
using Cloud=pcl::PointCloud<Point>;
using Model=pcl::SampleConsensusModelPlane<Point>;
using namespace point_access;
#ifndef __RVV10__
constexpr std::string_view method="compiler-auto-vec";
#elif defined(ACCESS_PLANE_FIELDS)
constexpr std::string_view method="field-wise";
#else
constexpr std::string_view method="current";
#endif
constexpr float a=.6f,b=.64f,c=.48f,d=-.125f;
constexpr double threshold=.03;

extern "C" __attribute__((noipa)) std::size_t
plane_count_call(const pcl::SampleConsensusModel<Point>& model,const Eigen::VectorXf& plane,double tolerance)
{
  return model.countWithinDistance(plane,tolerance);
}

bool inside(std::size_t i) {return i%5<3;}
Cloud::Ptr make_cloud(std::size_t count)
{
  auto cloud=pcl::make_shared<Cloud>();
  cloud->resize(count);
  for (std::size_t i=0;i<count;++i) {
    auto& p=(*cloud)[i];
    p.x=static_cast<float>(static_cast<int>((i*97+11)%1021)-510)/64.f;
    p.y=static_cast<float>(static_cast<int>((i*57+29)%1019)-509)/64.f;
    const float z_on_plane=-(a*p.x+b*p.y+d)/c;
    const float jitter=(inside(i)?.015625f:.25f)*(i%2?-1:1);
    p.z=z_on_plane+jitter;
    p.intensity=static_cast<float>(i%127);
  }
  return cloud;
}
struct Input {
  const Cloud::Ptr cloud;
  const std::vector<std::uint32_t> ids;
  const pcl::Indices indices;
  const Eigen::VectorXf plane;
  const Model model;
  const std::size_t expected;
  explicit Input(const Request& r):
    cloud(make_cloud(r.cloud_size)),ids(make_ids(r.access,r.cloud_size,r.count)),
    indices(ids.begin(),ids.end()),plane(Eigen::Vector4f(a,b,c,d)),model(cloud,indices),
    expected(std::count_if(ids.begin(),ids.end(),inside))
  {
    if (*model.getIndices()!=indices)
      throw std::runtime_error("plane model did not preserve the explicit point list");
    // The original plane benchmark classifies points by the two jitter values.
    // Independently verify the double dot product is on the intended side.
    for (auto id:ids) {
      const auto& p=(*cloud)[id];
      const double distance=std::abs(double(a)*p.x+double(b)*p.y+double(c)*p.z+double(d));
      if ((distance<threshold)!=inside(id))
        throw std::runtime_error("plane fixture violates reference classification");
    }
  }
  std::size_t call() const {return plane_count_call(model,plane,threshold);}
  void check(std::size_t actual) const
  {
    if (actual!=expected) throw std::runtime_error("public plane count mismatch");
  }
};

int execute(const Request& r,bool measure=false,std::size_t iterations=1,std::size_t round=1,std::size_t warmup=0)
{
  if (r.workload!="plane-PointXYZI" || r.method!=method || r.count>r.cloud_size)
    throw std::invalid_argument("invalid plane workload or method");
  check_sizes(r.cloud_size,r.count,r.access);
  Input input(r);
  auto count=input.call();
  input.check(count);
  if (!measure) {
    std::cout<<"CHECK "<<r.workload<<' '<<access_name(r.access)<<" N="<<r.cloud_size<<" M="<<r.count
             <<' '<<method<<" inliers="<<count<<" index_digest="<<xyz_bench::index_digest(input.ids)<<'\n';
    return 0;
  }
  const workbench::perf::HardwareTimer timer;
  for (std::size_t i=0;i<warmup;++i) input.call();
  const auto elapsed=timer.elapsed_ns(iterations,[&]{count=input.call();});
  input.check(count);
  if (elapsed<=0) throw std::runtime_error("expected positive elapsed time");
  std::cout<<"{\"benchmark\":\"access_plane\",\"group\":\""<<r.group
           <<"\",\"workload\":\""<<r.workload<<"\",\"access\":\""<<access_name(r.access)
           <<"\",\"method\":\""<<method<<"\",\"cloud_points\":"<<r.cloud_size
           <<",\"points\":"<<r.count<<",\"round\":"<<round<<",\"iterations\":"<<iterations
           <<",\"warmup\":"<<warmup<<",\"total_ns\":"<<elapsed
           <<",\"point_bytes\":"<<sizeof(Point)<<",\"normal_bytes\":0,\"output_fields\":0"
           <<",\"inliers\":"<<count<<",\"expected_inliers\":"<<input.expected
           <<",\"index_digest\":"<<xyz_bench::index_digest(input.ids)<<"}\n";
  return std::cout.good()?0:1;
}

int main(int argc,char** argv)
try {
  const std::string_view option=argc>1?argv[1]:"";
  if (argc==2 && option=="--vlen") {
    std::cout<<__riscv_vlenb()*8<<'\n'; return 0;
  }
  if (argc==5 && option=="--indices") return write_ids(make_ids(parse_access(argv[2]),parse_size(argv[3]),parse_size(argv[4])));
  if (argc==4 && option=="--check-case") return execute(parse_request(argv[2],parse_size(argv[3])));
  if (argc==2 && option=="--check") {
    for (auto n : {0u,1u,8u,15u,16u,17u,31u,32u,33u,37u}) {
      for (auto order : {Access::identity,Access::shuffled,Access::repeated})
        if (execute({"check","plane-PointXYZI",method,order,n,n})) return 1;
      if (execute({"check","plane-PointXYZI",method,Access::odd,2*n,n})) return 1;
    }
    for (auto order : {Access::identity,Access::shuffled}) {
      if (execute({"check","plane-PointXYZI",method,order,65536,65536})) return 1;
      if (execute({"check","plane-PointXYZI",method,order,1048576,65536})) return 1;
    }
    if (execute({"check","plane-PointXYZI",method,Access::stride16,1048576,65536})) return 1;
    if (execute({"check","plane-PointXYZI",method,Access::odd,131072,65536})) return 1;
    if (execute({"check","plane-PointXYZI",method,Access::odd,2097152,1048576})) return 1;
    return 0;
  }
  if (argc==7 && option=="--measure") {
    const auto r=parse_request(argv[2],parse_size(argv[3]));
    const auto iterations=parse_size(argv[4]),round=parse_size(argv[5]),warmup=parse_size(argv[6]);
    if (!r.count || !iterations || !round) throw std::invalid_argument("positive count, iterations and round required");
    return execute(r,true,iterations,round,warmup);
  }
  throw std::invalid_argument("expected --check, --check-case TOKEN COUNT, --indices ACCESS N M, --vlen or --measure TOKEN COUNT ITERATIONS ROUND WARMUP");
} catch (const std::exception& e) {
  std::cerr<<"access plane: "<<e.what()<<'\n'; return 1;
}
