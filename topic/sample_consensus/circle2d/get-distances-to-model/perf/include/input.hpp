// 冻结输入、计时和结果校验。保留完整参考数组以复现实测前的分配和访问。由 make perf-check 调用。
// 见 doc/mirror/topic/sample_consensus/circle2d/get-distances-to-model/perf/include/input.hpp.md
#pragma once
#include <perf/timer.hpp>
#include <pcl/point_types.h>
#include <pcl/sample_consensus/sac_model_circle.h>
#include <charconv>
#include <cstring>
#include <iostream>
#include <numeric>
#include <random>
#include <linux/perf_event.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <cerrno>
#include <system_error>

namespace circle {
using Model = pcl::SampleConsensusModelCircle2D<pcl::PointXYZ>;
using Cloud = pcl::PointCloud<pcl::PointXYZ>;
#ifdef __RVV10__
constexpr auto method = "rvv";
#else
constexpr auto method = "compiler-auto-vec";
#endif

inline unsigned number(std::string_view s)
{
  unsigned value{};
  auto result = std::from_chars(s.data(), s.data()+s.size(), value);
  if (result.ec != std::errc{} || result.ptr != s.data()+s.size())
    throw std::invalid_argument("expected an unsigned integer");
  return value;
}

// 只对有效成员求摘要，不读取填充字节。
inline void mix(std::uint64_t& hash, float value)
{
  std::uint32_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  hash = (hash ^ bits) * 1099511628211ULL;
}

struct Input {
  Cloud::Ptr cloud = pcl::make_shared<Cloud>();
  pcl::Indices ids, expected;
  std::vector<double> distances, residuals;
  Eigen::VectorXf coefficients = Eigen::Vector3f(2,-1,1);
  std::uint64_t cloud_hash = 14695981039346656037ULL, index_hash = cloud_hash;
  unsigned rate;
  std::string order;

  Input(unsigned n, const std::string& bench) : ids(n)
  {
    auto split = bench.find('-');
    order = bench.substr(0,split);
    rate = number(bench.substr(split+1));
    const bool windowed=order.compare(0,6,"window")==0;
    const unsigned width=windowed ? number(order.substr(6)) : 0;
    if (windowed && (width==0 || width>n || n!=65536))
      throw std::invalid_argument("invalid window");
    if ((!windowed && order!="ascending" && order!="local" && order!="shuffle") ||
        (rate!=10 && rate!=50 && rate!=90))
      throw std::invalid_argument("invalid benchmark");
    std::mt19937 index_rng(12345), cloud_rng(67890);
    std::iota(ids.begin(),ids.end(),0);
    if (order=="local")
      for (unsigned i=1;i<n;i+=4) std::swap(ids[i],ids[i-1]);
    if (order=="shuffle") std::shuffle(ids.begin(),ids.end(),index_rng);
    if (windowed && width>1)
      for (unsigned begin=0; begin<n; begin+=width)
        std::shuffle(ids.begin()+begin,ids.begin()+std::min(n,begin+width),index_rng);
    pcl::Indices rank(n);
    std::iota(rank.begin(),rank.end(),0);
    std::shuffle(rank.begin(),rank.end(),cloud_rng);
    cloud->resize(n);
    for (unsigned i=0;i<n;++i) {
      float dx = rank[i]<int(n*rate/100) ? .875f : 1.5f;
      auto& p = (*cloud)[i];
      p = pcl::PointXYZ(2+(i%2 ? dx:-dx),-1+(i%7)*.0625f,i);
      mix(cloud_hash,p.x);
      mix(cloud_hash,p.y);
      mix(cloud_hash,p.z);
    }
    // 计时外验证全排列，避免漏项和重复项改变工作量。
    std::vector<bool> seen(n);
    for (int i : ids) {
      if (i<0 || unsigned(i)>=n || seen[i])
        throw std::runtime_error("not a permutation");
      seen[i]=true;
      index_hash = (index_hash ^ i) * 1099511628211ULL;
      const auto& p = (*cloud)[i];
      float x=p.x-2,y=p.y+1,q=x*x+y*y;
      distances.push_back(std::abs(std::sqrt(q)-1.f));
      if (q>=.5625f && q<=1.5625f) {
        expected.push_back(i);
        residuals.push_back(distances.back());
      }
    }
  }
};

template<class Operation>
void run(const std::string& bench, unsigned n, unsigned iterations, unsigned round, unsigned warmup, std::string event = {})
{
  Input input(n,bench);
  Model model(input.cloud,input.ids);
  Operation op;
  auto call = [&] {
    op.call(model,input.coefficients);
    asm volatile("" ::: "memory");
  };
  auto check = [&] {
    if (!op.valid(model,input) || input.expected.size()!=n*input.rate/100)
      throw std::runtime_error("incorrect public result");
  };
  call();
  check();
  if (!round) {
    std::cout << Operation::name << " " << method << " " << bench << " " << n
              << " " << input.cloud_hash << " " << input.index_hash << "\n";
    return;
  }
  const workbench::perf::HardwareTimer timer;
  for (unsigned j=0;j<warmup;++j) call();
  // 单事件复跑独立于正式时间样本，不将打开计数器或读取计数器计入循环。
  int fd=-1;
  if (!event.empty()) {
    perf_event_attr attr{};
    attr.size=sizeof(attr);
    attr.disabled=1;
    attr.read_format=PERF_FORMAT_TOTAL_TIME_ENABLED | PERF_FORMAT_TOTAL_TIME_RUNNING;
    attr.type=PERF_TYPE_HARDWARE;
    if (event=="cycles") attr.config=PERF_COUNT_HW_CPU_CYCLES;
    else if (event=="instructions") attr.config=PERF_COUNT_HW_INSTRUCTIONS;
    else if (event=="misses") attr.config=PERF_COUNT_HW_CACHE_MISSES;
    else if (event=="l1d" || event=="llc" || event=="dtlb") {
      attr.type=PERF_TYPE_HW_CACHE;
      attr.config=(event=="l1d" ? PERF_COUNT_HW_CACHE_L1D :
                   event=="llc" ? PERF_COUNT_HW_CACHE_LL : PERF_COUNT_HW_CACHE_DTLB)
                   | (PERF_COUNT_HW_CACHE_RESULT_MISS << 16);
    }
    else throw std::invalid_argument("unknown event");
    fd=syscall(SYS_perf_event_open,&attr,0,-1,-1,PERF_FLAG_FD_CLOEXEC);
    if (fd<0 || ioctl(fd,PERF_EVENT_IOC_ENABLE,0)<0)
      throw std::system_error(errno,std::generic_category(),"perf_event_open/enable");
  }
  auto ns=timer.elapsed_ns(iterations,call);
  std::uint64_t counters[3]{};
  if (fd>=0) {
    if (ioctl(fd,PERF_EVENT_IOC_DISABLE,0)<0 ||
        read(fd,counters,sizeof(counters))!=sizeof(counters) ||
        counters[1]==0 || counters[1]!=counters[2])
      throw std::runtime_error("invalid or multiplexed counter");
    close(fd);
  }
  check();
  std::cout << "{\"benchmark\":\"" << bench << "\",\"method\":\"" << method
            << "\",\"entry\":\"" << Operation::name << "\",\"order\":\"" << input.order
            << "\",\"rate\":" << input.rate << ",\"points\":" << n
            << ",\"iterations\":" << iterations << ",\"warmup\":" << warmup
            << ",\"round\":" << round << ",\"total_ns\":" << ns
            << ",\"inliers\":" << input.expected.size()
            << ",\"cloud_digest\":" << input.cloud_hash
            << ",\"index_digest\":" << input.index_hash;
  if (!event.empty())
    std::cout << ",\"event\":\"" << event << "\",\"count\":" << counters[0]
              << ",\"enabled_ns\":" << counters[1] << ",\"running_ns\":" << counters[2];
  std::cout << "}\n";
}

template<class Operation>
int execute(int argc, char** argv) try
{
  std::size_t bytes;
  asm volatile("csrr %0, vlenb" : "=r"(bytes));
  if (bytes*8 != __riscv_v_fixed_vlen)
    throw std::runtime_error("unexpected VLEN");
  const std::string_view option = argc>1 ? argv[1] : "";
  if (argc==2 && option=="--vlen") {
    std::cout << bytes*8 << "\n";
    return 0;
  }
  if (argc==2 && option=="--check") {
    for (auto order : {"ascending-","local-","shuffle-"})
      for (unsigned rate : {10,50,90}) {
        if (Operation::full && rate!=50) continue;
        for (unsigned n : {1,15,16,17,32,64,256,1024,1536,2048,3072,4096,8192,16384,24576,32768,65536})
          run<Operation>(order+std::to_string(rate),n,0,0,0);
      }
    for (unsigned width : {1,64,256,1024,1536,2048,4096,16384,65536})
      run<Operation>("window"+std::to_string(width)+"-50",65536,0,0,0);
    return 0;
  }
  if ((argc==7 || argc==8) && option=="--measure") {
    auto n=number(argv[3]), it=number(argv[4]), r=number(argv[5]), w=number(argv[6]);
    if (!n || n>(1u<<22) || !it || !r) throw std::invalid_argument("invalid sampling plan");
    // 三程序采集共用板端协议，将编译模式与具体输入一起传入。
    const std::string request=argv[2];
    const auto split=request.find(':');
    if (request.substr(0,split)!=method || (argc==8 && split!=std::string::npos))
      throw std::invalid_argument("wrong method or duplicate input");
    std::string bench=split==std::string::npos
        ? (argc==8 ? argv[7] : CIRCLE_BENCH) : request.substr(split+1);
    const auto suffix=bench.find(':');
    std::string event;
    if (suffix!=std::string::npos) {
      event=bench.substr(suffix+1);
      bench.resize(suffix);
    }
    if (Operation::full && bench.substr(bench.find('-')+1)!="50")
      throw std::invalid_argument("distance uses the 50 percent cloud");
    run<Operation>(bench,n,it,r,w,event);
    return 0;
  }
  throw std::invalid_argument("expected --check, --vlen or --measure METHOD N I R W [BENCH]");
} catch (const std::exception& error) {
  std::cerr << error.what() << "\n";
  return 1;
}
} // namespace circle
