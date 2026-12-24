// 边界、回退与跨入口舍入检查。见 doc/mirror/topic/sample_consensus/circle2d/select-within-distance/test/include/fixture.hpp.md
#pragma once
#include <gtest/gtest.h>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_circle.h>

struct AliasXY { float dummy=42, x, gap=99, y, z; };
POINT_CLOUD_REGISTER_POINT_STRUCT(AliasXY,(float,dummy,x)(float,y,y)(float,z,z))
struct ParentXY { float x, y; };
struct DerivedXY : ParentXY { float z; };
POINT_CLOUD_REGISTER_POINT_STRUCT(DerivedXY,(float,x,x)(float,y,y)(float,z,z))

template<class P>
void check(int n)
{
  auto cloud = pcl::make_shared<pcl::PointCloud<P>>();
  cloud->resize(67);
  const float xs[] = {0, .75f, 1.25f, std::nextafter(.75f,0.f), std::nextafter(.75f,1.f),
                      std::nextafter(1.25f,1.f), std::nextafter(1.25f,2.f), 1, 1, NAN,
                      INFINITY, 1.0014497f, .125f, .5f};
  for(int i=0;i<67;++i) {
    auto& p=(*cloud)[i];
    p.x=xs[i%14];
    p.y=i%14==12 ? .875f : i%14==13 ? -.875f : 0;
    p.z=i*37;
  }
  pcl::Indices ids;
  for(int i=0;i<n;++i) ids.push_back((i*11)%29);
  pcl::SampleConsensusModelCircle2D<P> m(cloud);
  m.setIndices(ids);
  Eigen::VectorXf c(3);
  c << 0,0,1;
  pcl::Indices out{42};
  for(double t : {.25,0.,1.,1.125,.0014496841702270507}) {
    SCOPED_TRACE(::testing::Message()<<n<<" threshold "<<t);
    m.selectWithinDistance(c,t,out);
    ASSERT_EQ(out.size(),m.error_sqr_dists_.size());
    // 通用入口先以 double 计算边界，最后一步才舍入到 float。
    double a=std::max(0.,1-t), b=1+t;
    float lo=a*a, hi=b*b;
    std::size_t k=0;
    for(std::size_t i=0;i<ids.size();++i) {
      const auto& p=(*cloud)[ids[i]];
      const float q=std::fma(p.x,p.x,float(p.y*p.y));
      if(lo<=q && q<=hi) {
        ASSERT_LT(k,out.size());
        EXPECT_EQ(out[k],ids[i]);
        EXPECT_EQ(m.error_sqr_dists_[k],std::fabs(std::sqrt(q)-1.f));
        ++k;
      }
    }
    EXPECT_EQ(k,out.size());
    EXPECT_EQ(m.countWithinDistance(c,t),k);
  }
  m.setRadiusLimits(2,3);
  m.selectWithinDistance(c,.25,out);
  EXPECT_TRUE(out.empty());
}
// 单独检查临界点与交换坐标的点，避免两个相反的判定在计数中抵消。
inline void checkZeroThreshold() {
  auto cloud=pcl::make_shared<pcl::PointCloud<pcl::PointXYZ>>();
  cloud->push_back(pcl::PointXYZ(.1056056f,.9944081f,42));
  cloud->push_back(pcl::PointXYZ(.9944081f,.1056056f,42));
  pcl::SampleConsensusModelCircle2D<pcl::PointXYZ> m(cloud);
  Eigen::VectorXf c(3);
  c<<0,0,1;
  for (double t : {0., 0x1p-28}) {
    SCOPED_TRACE(t);
    ASSERT_EQ(float((1.-t)*(1.-t)),1.f);
    ASSERT_EQ(float((1.+t)*(1.+t)),1.f);
    for (int i : {0,1}) {
      SCOPED_TRACE(i);
      m.setIndices(pcl::Indices{i});
      std::vector<double> distances;
      pcl::Indices selected;
      m.getDistancesToModel(c,distances);
      m.selectWithinDistance(c,t,selected);
      const auto count=m.countWithinDistance(c,t);
      ASSERT_EQ(distances.size(),1u);
      const auto& p=(*cloud)[i];
      const float q=std::fma(p.x,p.x,float(p.y*p.y));
      ASSERT_EQ(q,i==0 ? 1.f : 0x1.fffffep-1f);
      EXPECT_EQ(count,i==0 ? 1u : 0u);
#ifdef __RVV10__
      // 显式实现固定先舍入 y²，三个入口共用同一平方距离。
      EXPECT_EQ(distances.front(),i==0 ? 0. : 0x1p-24);
      EXPECT_EQ(selected.size(),count);
#else
      // 普通输出循环的两个已知收缩次序分别产生 0 和 2⁻²⁴。
      EXPECT_TRUE(distances.front()==0. || distances.front()==0x1p-24);
#endif
      if (distances.front()==0.) {
        EXPECT_EQ(selected,(pcl::Indices{i}));
        EXPECT_EQ(m.error_sqr_dists_,(std::vector<double>{0.}));
      }
      else {
        EXPECT_TRUE(selected.empty());
        EXPECT_TRUE(m.error_sqr_dists_.empty());
      }
    }
#ifdef __RVV10__
    // 同一批交错两个临界点，最后一项再次命中，检查尾批和保序写回。
    pcl::Indices ids, expected;
    std::vector<double> reference, distances;
    for (int i=0; i<17; ++i) {
      ids.push_back(i%2);
      reference.push_back(i%2 ? 0x1p-24 : 0.);
      if (i%2==0) expected.push_back(0);
    }
    m.setIndices(ids);
    pcl::Indices selected;
    m.getDistancesToModel(c,distances);
    m.selectWithinDistance(c,t,selected);
    EXPECT_EQ(distances,reference);
    EXPECT_EQ(selected,expected);
    EXPECT_EQ(m.error_sqr_dists_,std::vector<double>(expected.size(),0.));
    EXPECT_EQ(m.countWithinDistance(c,t),expected.size());
#endif
  }
}
