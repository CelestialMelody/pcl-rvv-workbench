// 可选大地址试验。使用空构造，仅初始化访问的两点，需 4 GiB 以上虚拟地址。
// 见 doc/mirror/topic/sample_consensus/circle2d/select-within-distance/test/src/case/large.cpp.md
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_circle.h>
#include <pcl/rvv_point_traits.h>

struct SparseXY {
  SparseXY() {}
  float x,y,z;
  char pad[4096-12];
};
POINT_CLOUD_REGISTER_POINT_STRUCT(SparseXY,(float,x,x)(float,y,y)(float,z,z))
static_assert(sizeof(SparseXY)==4096 && pcl::rvv::XYZMembers<SparseXY>::alignedF32);
static_assert(!pcl::rvv::offsetsFitU32<SparseXY>(1048577));

TEST(Circle, OffsetOverflow) {
  auto cloud=pcl::make_shared<pcl::PointCloud<SparseXY>>();
  cloud->resize(1048577);
  constexpr int last=1048576;
  (*cloud)[0].x=4;
  (*cloud)[last].x=1;
  (*cloud)[last].y=(*cloud)[0].y=0;
  pcl::SampleConsensusModelCircle2D<SparseXY> model(cloud,pcl::Indices{last,0,last});
  Eigen::VectorXf c(3);
  c<<0,0,1;
  pcl::Indices out;
  model.selectWithinDistance(c,0,out);
  EXPECT_EQ(out,(pcl::Indices{last,last}));
  EXPECT_EQ(model.error_sqr_dists_,(std::vector<double>{0,0}));
}
int main(int argc,char** argv) {
  testing::InitGoogleTest(&argc,argv);
  return RUN_ALL_TESTS();
}
