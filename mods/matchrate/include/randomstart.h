#pragma once
#include <random>
#include <chrono>
#include <cstdint>
#include <cstdio>
namespace rrstart {
inline unsigned roll(unsigned original,unsigned tick){
 if(tick>=480 || original>=100)return original;
 static thread_local std::mt19937 rng=[](){
  auto t=static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
  unsigned extra=0;
  try{extra=std::random_device{}();}catch(...){}
  std::seed_seq seed{unsigned(t),unsigned(t>>32),extra};
  return std::mt19937(seed);
 }();
 return std::uniform_int_distribution<unsigned>(0,99)(rng);
}
inline unsigned choose(unsigned original,unsigned tick,unsigned site){
 unsigned result=roll(original,tick);
 if(tick<480){
  static auto fp=std::fopen("../../logs/randomstart.tsv","w");
  if(fp){std::fprintf(fp,"%u %u %u %u\n",tick,site,original,result);std::fflush(fp);}
 }
 return result;
}
}
