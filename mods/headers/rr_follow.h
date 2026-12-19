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
 static auto* fp=std::fopen("../../logs/ai_follow.tsv","w");
 if(fp){std::fprintf(fp,"%lld\t%s\t%x\t%u\t%u.%u\n",rr_elapsed(),fn,actor,roll,(cmd>>8)&255,cmd&255);std::fflush(fp);}
}
#pragma once
struct RRHistory {
 unsigned actor=0, key=0;
 long long last=-1;
};
inline unsigned rr_variety(unsigned actor,unsigned selected,unsigned count,unsigned column,const unsigned char* rows,long long now){
 const unsigned group=selected>>8;
 if(!((group>=3 && group<=8)||group==21||group==22)||column>2||count<2||count>64||!(selected&255))return selected;
 static thread_local RRHistory history[128]{};
 RRHistory* slot=&history[0];
 for(auto& h:history){
  if(h.actor==actor&&h.key==selected){slot=&h;break;}
  if(h.last<slot->last)slot=&h;
 }
 if(slot->last<0||slot->actor!=actor||slot->key!=selected||now-slot->last>=45000){
  *slot={actor,selected,now};return selected;
 }
 if(now-slot->last<900)return selected;
 unsigned result=selected,best=0;
 for(unsigned i=0;i<count;i++){
  auto p=rows+6*i;
  unsigned k=(unsigned(p[0])<<8)|p[1], weight=p[2+column];
  if(p[0]!=group||!p[1]||k==selected||!weight||weight>100||p[5]!=34)continue;
  bool recent=false;
  for(auto& h:history)if(h.actor==actor&&h.key==k&&now-h.last<15000)recent=true;
  if(!recent&&weight>best){best=weight;result=k;}
 }
 if(result!=selected){
  auto* dest=&history[0];
  for(auto& h:history){
   if(h.actor==actor&&h.key==result){dest=&h;break;}
   if(h.last<dest->last)dest=&h;
  }
  *dest={actor,result,now};
 }else slot->last=now;
 return result;
}

#pragma once
inline unsigned rr_follow(unsigned self,unsigned dist,unsigned enemy,unsigned cmd,unsigned roll){
 if(enemy!=0x0800 || self!=0x0103)return cmd;
 unsigned gap=dist>>8,group=cmd>>8;
 if(gap==4||gap==5)return 0x0101;
 if(gap!=3)return cmd;
 if(group==3||group==4||group==6||group==12)return cmd;
 return roll%100<60?0x0600:0x0300;
}
