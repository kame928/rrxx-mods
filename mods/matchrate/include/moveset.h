#pragma once
#include <array>
#include <mutex>
#include <cstdio>
namespace repertoire {
inline bool attack(unsigned c){
 unsigned g=c>>8;
 return (g>=3&&g<=8)||g==21||g==22;
}
struct History{
 unsigned owner=0,tick=0,motion=0,pending=0,start=0;
 struct Move {unsigned id=0,uses=0,attempts=0;};
 std::array<Move,23*256> moves{};
 std::array<unsigned,22000> used{};
 void observe(unsigned frame,unsigned id,unsigned role){
  if(id==motion)return;
  motion=id;
  if(id<4000||id>=used.size())return;
  if(id>=8500&&id<9000){pending=0;return;}
  if(role!=0){pending=0;return;}
  ++used[id];
  if(pending&&frame-start<=36){
   auto& m=moves[pending];m.id=id;++m.uses;
   record("start",frame,pending,id,m.uses);
  }
  pending=0;
 }
 static void logline(const char* kind,unsigned frame,unsigned who,unsigned a,unsigned b,unsigned c){
#ifndef RR_UNIT
  static auto fp=std::fopen("../../logs/moveset.tsv","w");
  if(fp){fprintf(fp,"%s %u %x %u %u %u\n",kind,frame,who,a,b,c);fflush(fp);}
#endif
 }
 void record(const char* kind,unsigned frame,unsigned a,unsigned b,unsigned c){logline(kind,frame,owner,a,b,c);}
 unsigned choose(unsigned frame,unsigned cmd,unsigned n,unsigned col,const unsigned char* rows){
  if(!attack(cmd)||!(cmd&255)||!n||n>64||col>2)return cmd;
  unsigned best=cmd,score=~0u;
  for(unsigned i=0;i<n;i++){
   auto r=rows+6*i;
   unsigned key=(r[0]<<8)|r[1],weight=r[2+col];
   if(r[0]!=(cmd>>8)||!r[1]||!weight||weight>100)continue;
   if(r[0]==6||r[0]==7){if(r[1]>4)continue;}
   else if(r[5]!=34)continue;
   if(pending==key&&frame-start<12)return key;
   auto& m=moves[key];
   unsigned uses=m.id?used[m.id]:m.uses;
   unsigned rank=(uses?1000000u:0u)+uses*1000u+(m.attempts%100)*4u+(key!=cmd?2u:0u);
   if(rank<score){score=rank;best=key;}
  }
  if(score==~0u)return cmd;
  ++moves[best].attempts;
  if(best!=cmd)record("swap",frame,cmd,best,moves[cmd].uses);
  return best;
 }
 void commit(unsigned frame,unsigned cmd){
  if(!owner)return;
  if(attack(cmd)&&(cmd&255)){pending=cmd;start=frame;}
  else if((cmd>>8)==90)pending=0;
 }
};
inline std::mutex mutex;
inline History slots[8];
inline History& get(unsigned who,unsigned tick){
 static unsigned next=0;
 History* p=nullptr;
 for(auto& s:slots)if(s.owner==who){p=&s;break;}
 if(!p)p=&slots[next++%8];
 if(p->owner!=who||tick<p->tick){*p=History{};p->owner=who;}
 p->tick=tick;return *p;
}
inline void observe(unsigned who,unsigned tick,unsigned move,unsigned role){
 std::lock_guard guard(mutex);get(who,tick).observe(tick,move,role);
}
inline unsigned pick(unsigned who,unsigned tick,unsigned cmd,unsigned n,unsigned col,const unsigned char* rows,bool detail){
 std::lock_guard guard(mutex);auto& h=get(who,tick);
 unsigned result=h.choose(tick,cmd,n,col,rows);
 if(detail)h.commit(tick,result);
 return result;
}
inline void commit(unsigned who,unsigned tick,unsigned cmd){
 std::lock_guard guard(mutex);get(who,tick).commit(tick,cmd);
}
}
