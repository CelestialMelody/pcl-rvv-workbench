// 从 PCL 实际近邻查询保存原云 XYZ、返回的点号及查询点号。
// 运行 access-trace 或捕获程序 CLOUD.pcd TRACE.bin，文件格式见 access_input.hpp。
// 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/src/capture_access_neighbors.cpp.md
#include <pcl/point_types.h>
#include <pcl/io/pcd_io.h>
#include <pcl/kdtree/kdtree_flann.h>
#include <pcl/common/point_tests.h>
#include <fstream>
#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

int main(int argc,char** argv)
try {
  static_assert(__BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__ && sizeof(float)==4);
  if (argc!=3) throw std::invalid_argument("usage: capture_access_neighbors CLOUD.pcd TRACE.bin");
  using Point=pcl::PointXYZ;
  auto cloud=pcl::make_shared<pcl::PointCloud<Point>>();
  if (pcl::io::loadPCDFile<Point>(argv[1],*cloud)<0 || cloud->empty())
    throw std::runtime_error("cannot read real PCD");
  constexpr std::uint32_t k=32,query_count=2048;
  std::vector<std::uint32_t> finite;
  for (std::size_t i=0;i<cloud->size();++i)
    if (pcl::isFinite((*cloud)[i])) finite.push_back(i);
  if (finite.size()<query_count || finite.size()<k)
    throw std::runtime_error("cloud has too few finite points for query fixture");
  pcl::KdTreeFLANN<Point> tree(true);
  tree.setInputCloud(cloud);
  std::vector<std::uint32_t> queries,ids;
  for (std::size_t q=0;q<query_count;++q) {
    const auto query=finite[q*finite.size()/query_count];
    pcl::Indices neighbors;
    std::vector<float> distances;
    if (tree.nearestKSearch((*cloud)[query],k,neighbors,distances)!=k)
      throw std::runtime_error("PCL nearestKSearch did not return k neighbors");
    queries.push_back(query);
    for (auto id:neighbors) {
      if (id<0 || static_cast<std::size_t>(id)>=cloud->size() || !pcl::isFinite((*cloud)[id]))
        throw std::runtime_error("invalid returned neighbor");
      ids.push_back(id);
    }
  }
  std::ofstream out(argv[2],std::ios::binary|std::ios::trunc);
  const std::array<char,8> magic={'X','Y','Z','K','N','N','1','\0'};
  const std::array<std::uint32_t,4> sizes={static_cast<std::uint32_t>(cloud->size()),
                                         static_cast<std::uint32_t>(ids.size()),query_count,k};
  out.write(magic.data(),magic.size());
  out.write(reinterpret_cast<const char*>(sizes.data()),sizeof(sizes));
  for (const auto& p:*cloud) {
    const float v[]={p.x,p.y,p.z};
    out.write(reinterpret_cast<const char*>(v),sizeof(v));
  }
  out.write(reinterpret_cast<const char*>(ids.data()),ids.size()*sizeof(std::uint32_t));
  out.write(reinterpret_cast<const char*>(queries.data()),queries.size()*sizeof(std::uint32_t));
  if (!out) throw std::runtime_error("failed writing trace");
  std::cout<<"{\"cloud_points\":"<<cloud->size()<<",\"finite_points\":"<<finite.size()
           <<",\"points\":"<<ids.size()<<",\"queries\":"<<query_count<<",\"k\":"<<k
           <<",\"api\":\"pcl::KdTreeFLANN<PointXYZ>::nearestKSearch\",\"sorted\":true}\n";
  return 0;
} catch (const std::exception& e) {
  std::cerr<<"capture neighbors: "<<e.what()<<'\n'; return 1;
}
