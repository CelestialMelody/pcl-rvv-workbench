// make verify 检查 distance。见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/test/src/case/circle.cpp.md
#include "fixture.hpp"

TEST(Circle, Boundaries) { for(int n : {0,1,15,16,17,31,32,33,67}) check<pcl::PointXYZ>(n); }
TEST(Circle, AliasAndGap) { check<AliasXY>(67); }
TEST(Circle, Fallback) { check<DerivedXY>(67); }
TEST(Circle, ZeroThresholdRounding) { checkZeroThreshold(); }

// 非零圆心，首个和最后一个点号相同；第三点在环带之外。
TEST(Circle, TranslatedCenter) {
  auto cloud=pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->resize(4);
  (*cloud)[0]=pcl::PointXYZ(2,-.25f,7);
  (*cloud)[1]=pcl::PointXYZ(.75f,-1,11);
  (*cloud)[2]=pcl::PointXYZ(2,-3,3);
  pcl::SampleConsensusModelCircle2D<pcl::PointXYZ> model(cloud,pcl::Indices{1,2,0,1});
  Eigen::VectorXf c(3);
  c<<2,-1,1;
  std::vector<double> out;
  model.getDistancesToModel(c,out);
  EXPECT_EQ(out,(std::vector<double>{.25,1,.25,.25}));
}
#ifndef CIRCLE_NATIVE
int main(int argc,char** argv) {
  testing::InitGoogleTest(&argc,argv);
  return RUN_ALL_TESTS();
}
#endif
