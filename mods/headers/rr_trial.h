#pragma once
#include <chrono>
#include <cstdio>
#include <atomic>
#include <cstdlib>
inline long long rr_elapsed(){
 using clock=std::chrono::steady_clock;
 static auto first=clock::now();
 return std::chrono::duration_cast<std::chrono::milliseconds>(clock::now()-first).count();
}
inline unsigned rr_open_roll(unsigned r){
 static const bool shift=std::getenv("RR_OPEN_TEST")!=nullptr;
 return shift && rr_elapsed()<12000 && r<100 ? (r+37)%100 : r;
}
inline void rr_record(const char* fn,unsigned actor,unsigned roll,unsigned cmd){
 static std::atomic<unsigned> count{0};
 if(count.load()>=3000||count.fetch_add(1)>=3000)return;
 static auto* fp=std::fopen("../../logs/ai_choices.tsv","w");
 if(fp){std::fprintf(fp,"%lld\t%s\t%x\t%u\t%u.%u\n",rr_elapsed(),fn,actor,roll,(cmd>>8)&255,cmd&255);std::fflush(fp);}
}
