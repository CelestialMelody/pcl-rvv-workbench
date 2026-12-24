// Row timing probe. See doc/run-command.md for the cross compiler and --check.
#include <perf/timer.hpp>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <riscv_vector.h>

alignas(64) unsigned char a[512], b[512];
using Fn = unsigned long(*)(const unsigned char*, const unsigned char*, unsigned long, unsigned long);
#define LD "vle8.v v8,(%[a])\n vle8.v v16,(%[b])\n"
#define AND "vand.vv v24,v8,v16\n"
#define NZ "vmsne.vi v0,v24,0\n"
#define POP "vcpop.m t0,v0\n add %[s],%[s],t0\n"
#define SET "vsetvli t1,%[w],e8," GROUP ",ta,ma\n"
#define TEST(NAME, PRE, BODY) \
__attribute__((noinline,noclone,aligned(64))) unsigned long NAME(const unsigned char* x,const unsigned char* y,unsigned long w,unsigned long n) { \
 unsigned long s=0; \
 asm volatile(SET PRE ".balign 64\n 1:\n" BODY "addi %[n],%[n],-1\n bnez %[n],1b\n" \
  : [s] "+&r"(s),[n] "+&r"(n) : [w] "r"(w),[a] "r"(x),[b] "r"(y) : "t0","t1","memory","v0","v8","v16","v24"); return s; }
TEST(reconfig, "", SET LD AND NZ POP)
TEST(fixed, "", LD AND NZ POP)
TEST(registers, LD, AND NZ POP)
TEST(compare, LD AND, NZ POP)
TEST(count_only, LD AND NZ, POP)
TEST(load_count, LD AND NZ, LD POP)
TEST(overlap, "", LD "vand.vv v8,v8,v16\n vmsne.vi v8,v8,0\n vcpop.m t0,v8\n add %[s],%[s],t0\n")
TEST(chain, LD "vmv.v.v v24,v8\n", "vand.vv v24,v24,v16\n" NZ POP)

__attribute__((noinline,noclone)) unsigned long row(const unsigned char* x,const unsigned char* y,unsigned long w,unsigned long n) {
 unsigned long sum=0;
 while(n--) {
   asm volatile("" ::: "memory");
   for (unsigned long j=0;j<w;) {
     unsigned long vl,hits;
     asm volatile("vsetvli %0,%2,e8," GROUP ",ta,ma\n vle8.v v8,(%3)\n vle8.v v16,(%4)\n vand.vv v8,v8,v16\n vmsne.vi v8,v8,0\n vcpop.m %1,v8"
         : "=&r"(vl),"=r"(hits) : "r"(w-j),"r"(x+j),"r"(y+j): "memory","v8","v16");
     sum+=hits; j+=vl;
   }
 }
 return sum;
}
int main(int argc,char**argv) {
 bool check=argc==2&&!std::strcmp(argv[1],"--check");
 for(int i=0;i<512;i++) { a[i]=1u<<(i%8); b[i]=i%3? a[i]:0; }
 auto test=[&](const char* name,Fn fn,int width,int off){
   auto x=a+off,y=b+off;
   unsigned long expect=0;
   for(int j=0;j<width;++j) expect+=!!(x[j]&y[j]);
   if(fn(x,y,width,11)!=11*expect) throw std::runtime_error(name);
   if(check) return;
   workbench::perf::HardwareTimer t;
   unsigned long n=200000, sum=0;
   auto ns=t.elapsed_ns(1,[&](){sum=fn(x,y,width,n);});
   if(sum!=n*expect) throw std::runtime_error(name);
   printf("%s,%s,%d,%d,%lu,%lld,%lu\n",name,GROUP,width,off,n,(long long)ns,sum);
 };
 for (int off : {0,1,17}) {
#define DO(f) test(#f,f,24,off)
   DO(reconfig); DO(fixed); DO(registers); DO(compare); DO(count_only); DO(load_count); DO(overlap); DO(chain);
 }
 for (int w : {8,16,24,31,32,33,40,48,63,64,65,80,96,127,128,129,160,192,224,255,256,257}) test("row",row,w,0);
}
