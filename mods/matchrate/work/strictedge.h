#pragma once
#include <bit>
#include <cstdio>
#include <mutex>
namespace rrsubmission {
struct Actor { unsigned id, phase, tick; };
inline Actor slots[8]{};
inline unsigned cursor=0;
inline std::mutex lock;
inline void mark(unsigned id,unsigned phase,unsigned tick){
 if(!id)return;
 std::lock_guard guard(lock);
 for(auto &a:slots) if(a.id==id){a={id,phase,tick};return;}
 slots[cursor++%8]={id,phase,tick};
}
inline unsigned stage(unsigned id,unsigned tick){
 std::lock_guard guard(lock);
 for(auto a:slots) if(id && a.id==id && tick-a.tick<=2)return a.phase;
 return 99;
}
// The game subtracts 0.7 before polling the defender.
inline bool delay(unsigned phase,unsigned duration,float left,unsigned taps){
 if(phase>=3 || !taps || !duration || duration>100000)return false;
 float age=duration-left;
 return age>0 && age<=(phase==0?126.05f:phase==1?63.05f:21.05f)
     && left>0.7f*(taps+10.f);
}
inline bool filter(unsigned id,unsigned tick,unsigned duration,float left,unsigned taps,bool input){
 unsigned p=stage(id,tick);
 bool skip=input && delay(p,duration,left,taps);
 if(input || duration-left<1.f){
  static auto fp=fopen("../../logs/skyhold.tsv","w");
  if(fp){fprintf(fp,"%u %x %u %u %.2f %u %d %d\n",tick,id,p,duration,left,taps,input,skip);fflush(fp);}
 }
 return skip;
}
}

namespace rrsubmission {
struct Pin {
 unsigned id=0, start=0,last=0,move=0;
 bool pending(unsigned who,unsigned tick,unsigned motion,unsigned phase,unsigned state){
  if(!who||phase>2||state!=2){id=0;return false;}
  if(id!=who||tick-last>1||move!=motion){id=who;start=tick;move=motion;}
  last=tick;
  return tick-start<(phase==0?20u:phase==1?10u:5u);
 }
};
inline bool pin(unsigned who,unsigned tick,unsigned motion,unsigned state){
 static thread_local Pin records[8]{};
 static thread_local unsigned cursor=0;
 Pin *slot=nullptr;
 for(auto &r:records)if(r.id==who){slot=&r;break;}
 if(!slot)slot=&records[cursor++%8];
 unsigned phase=stage(who,tick);
 bool wait=slot->pending(who,tick,motion,phase,state);
 static auto fp=fopen("../../logs/skycount.tsv","w");
 if(fp){fprintf(fp,"%u %x %u %u %u %d\n",tick,who,motion,state,phase,wait);fflush(fp);}
 return wait;
}
}

inline bool isHMove(unsigned move,unsigned targetFlag){
 switch(move){
 case 9524:case 10007:case 10015:case 10083:case 10188:case 11032:case 11037:case 11047:case 17000:case 17027:case 17039:case 17041:case 17508:case 18020:case 18022:case 18025:case 18028:return true;
 case 10006:case 17025:case 17035:case 18024:case 18026:case 18029:case 18033:case 18509:return targetFlag>0 && targetFlag<0x80000000u;
 default:return false;
 }
}

#include <cmath>
#include <atomic>
namespace edge {
inline std::atomic<unsigned> tickSeen{~0u};
inline bool technique(unsigned move){
 switch(move){
 case 744:case 749:case 2950:case 2952:case 2956:case 2957:case 2958:case 3537:case 3801:case 3802:case 3803:case 3900:case 3920:case 6000:case 6001:case 6002:case 6003:case 6004:case 6005:case 6006:case 6007:case 6008:case 6009:case 6012:case 6013:case 6500:case 6501:case 6502:case 6503:case 6504:case 6505:case 6506:case 6507:case 6508:case 6509:case 6600:case 6601:case 6602:case 6603:case 6604:case 6605:case 6606:case 6607:case 6609:case 6610:case 6800:case 6801:case 6802:case 6806:case 7004:case 7007:case 7008:case 13000:case 13002:case 13003:case 13004:case 13005:case 13006:case 13007:case 13008:case 13010:case 13011:case 13012:case 13014:case 13018:case 13021:case 13022:case 13023:case 13024:case 13025:case 13026:case 13028:case 13029:case 13030:case 13031:case 13032:case 13034:case 13035:case 13036:case 13037:case 13039:case 13040:case 13041:case 13042:case 13043:case 13044:case 13045:case 13400:case 13401:case 14000:case 14001:case 14002:case 14003:case 14004:case 14005:case 14006:case 14007:case 14008:case 14009:case 14010:case 14011:case 14013:case 14014:case 14015:case 14016:case 14017:case 14018:case 14019:case 14020:case 14028:case 16000:case 16001:case 16002:case 16003:case 16004:case 16005:case 16006:case 16007:case 16008:case 16009:case 16010:case 16011:case 16014:case 16501:case 16502:case 16503:case 16504:case 16505:case 16506:case 16507:case 16508:case 16509:case 16510:case 16513:case 16517:case 16518:case 16900:return true;
 default:return false;
 }
}
inline void track(unsigned tick,unsigned id,unsigned move,float x,float z,float fx,float fz){
 struct State {unsigned id,motion,tick;bool active;};
 static thread_local State slots[8]{};
 static thread_local unsigned next=0;
 State* slot=nullptr;
 for(auto &v:slots)if(v.id==id){slot=&v;break;}
 if(!slot)slot=&slots[next++%8];
 auto &s=*slot;
 bool fresh=s.id!=id||s.motion!=move||tick-s.tick>2;
 bool on=technique(move);
 if(fresh||on!=s.active){
  static auto fp=fopen("../../logs/strictedge.tsv","w");
  if(fp){fprintf(fp,"%u %x %u %.2f %.2f %.2f %.2f %d\n",tick,id,move,x,z,fx,fz,on);fflush(fp);}
 }
 s={id,move,tick,on};
 if(on)tickSeen.store(tick);
}
inline bool active(unsigned tick){auto last=tickSeen.load();return last!=~0u&&tick==last;}
}
