// make verify 检查 select。见 doc/mirror/topic/sample_consensus/circle2d/select-within-distance/test/src/case/circle.cpp.md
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
  pcl::Indices out;
  model.selectWithinDistance(c,.25,out);
  EXPECT_EQ(out,(pcl::Indices{1,0,1}));
  EXPECT_EQ(model.error_sqr_dists_,(std::vector<double>{.25,.25,.25}));
}
// 无效模型只清空点号，合法但无人命中时才清空两组输出。
TEST(Circle, SelectionState) {
  auto cloud=pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  for(float x : {1.f,1.25f,2.f}) cloud->push_back(pcl::PointXYZ(x,0,0));
  pcl::SampleConsensusModelCircle2D<pcl::PointXYZ> model(cloud,pcl::Indices{1,0});
  Eigen::VectorXf c(3);
  c<<0,0,1;
  pcl::Indices ids;
  const std::vector<double> expected{.25,0};
  model.selectWithinDistance(c,.25,ids);
  ASSERT_EQ(ids,(pcl::Indices{1,0}));
  ASSERT_EQ(model.error_sqr_dists_,expected);
  model.setRadiusLimits(2,3);
  model.selectWithinDistance(c,.25,ids);
  EXPECT_TRUE(ids.empty());
  EXPECT_EQ(model.error_sqr_dists_,expected);
  model.setRadiusLimits(0,3);
  model.selectWithinDistance(c,.25,ids);
  ASSERT_EQ(ids,(pcl::Indices{1,0}));
  ASSERT_EQ(model.error_sqr_dists_,expected);
  model.setIndices(pcl::Indices{2});
  model.selectWithinDistance(c,.25,ids);
  EXPECT_TRUE(ids.empty());
  EXPECT_TRUE(model.error_sqr_dists_.empty());
}

#ifndef CIRCLE_NATIVE
int main(int argc,char** argv) {
  testing::InitGoogleTest(&argc,argv);
  return RUN_ALL_TESTS();
}
#endif
