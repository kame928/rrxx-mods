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
 static auto* fp=std::fopen("../../logs/ai_grapple.tsv","w");
 if(fp){std::fprintf(fp,"%lld\t%s\t%x\t%u\t%u.%u\n",rr_elapsed(),fn,actor,roll,(cmd>>8)&255,cmd&255);std::fflush(fp);}
}
#pragma once
#pragma once
struct RRPicks {unsigned actor=0,group=0,key=0,step=0;long long time=-1000;unsigned used[16]{};};
inline unsigned rr_pick(unsigned actor,unsigned cmd,unsigned n,unsigned col,const unsigned char* rows,long long now,unsigned group,bool detail){
 if(!actor||col>2||!n||n>64||(group!=6&&group!=7))return cmd;
 static thread_local RRPicks picks[32]{};
 auto* h=&picks[0];
 for(auto& x:picks){
  if(x.actor==actor&&x.group==group){h=&x;break;}
  if(!x.actor||x.time<h->time)h=&x;
 }
 if(h->actor!=actor||h->group!=group)*h=RRPicks{actor,group};
 unsigned sub=cmd&255, selected=cmd, oldest=~0u,score=0;
 bool repeat=now-h->time<800;
 for(unsigned i=0;i<n;i++){
  auto p=rows+6*i;
  if(p[0]!=group||p[1]>4||(detail&&!p[1])||!p[2+col]||p[2+col]>100)continue;
  unsigned key=group*256+p[1],age=h->used[p[1]];
  if(repeat&&key==h->key)return key;
  unsigned w=p[2+col]+((i*13+actor+h->step*7)%17);
  if(age<oldest||(age==oldest&&w>score)){oldest=age;score=w;selected=key;}
 }
 if(selected!=cmd||((cmd>>8)==group&&sub<=4)){
  h->used[selected&255]=++h->step;h->time=now;h->key=selected;
 }
 return selected;
}
inline unsigned rr_grapple(unsigned actor,unsigned cmd,unsigned me,unsigned dist,unsigned enemy,unsigned roll,unsigned n,unsigned col,const unsigned char* rows,long long now){
 if(me!=0x103||(dist>>8)!=3||roll>=100)return cmd;
 unsigned foe=enemy>>8,group=cmd>>8;
 unsigned want=(foe==7||foe==27)?7:(foe==1||foe==8||foe==30)?6:0;
 if(!want)return cmd;
 if(group==want)return cmd;
 if(group!=1&&group!=3&&group!=4&&group!=5&&group!=52&&group!=53)return cmd;
 if((roll*37+actor%97)%100>=43)return cmd;
 return rr_pick(actor,cmd,n,col,rows,now,want,false);
}

struct RRHistory {
 unsigned actor=0, key=0;
 long long last=-1;
};
inline unsigned rr_variety(unsigned actor,unsigned selected,unsigned count,unsigned column,const unsigned char* rows,long long now){
 const unsigned group=selected>>8;
 if(!((group>=3 && group<=8)||group==21||group==22)||column>2||count<2||count>64||!(selected&255))return selected;
 if((group==6||group==7)&&(selected&255)<=4)return rr_pick(actor^0x40000000u,selected,count,column,rows,now,group,true);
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

#pragma once
inline unsigned rr_rebound(unsigned me,unsigned gap,unsigned foe,unsigned cmd,unsigned roll){
 if((me!=0x103 && me!=0x100)||foe!=0x202)return cmd;
 if(gap!=0x200 && (gap>>8)!=3)return cmd;
 if(cmd==0x30d || (cmd>=0x605 && cmd<=0x607))return cmd;
 if(cmd && (cmd>>8)!=1 && (cmd>>8)!=2 && (cmd>>8)!=52 && (cmd>>8)!=53)return cmd;
 if(gap==0x302 || roll%100<40)return 0x30d;
 return 0x605+(roll%100-40)/20;
}

inline void rr_state(unsigned owner,unsigned me,unsigned gap,unsigned foe,unsigned old,unsigned chosen){
 static auto* states=std::fopen("../../logs/ai_grapple_states.tsv","w");
 static std::atomic<unsigned> line{0};
 if(states && line.fetch_add(1)<16000){
 std::fprintf(states,"%lld\t%x\t%04x\t%04x\t%04x\t%04x\t%04x\n",rr_elapsed(),owner,me,gap,foe,old,chosen);std::fflush(states);}
}

#pragma once
struct RRStall {unsigned who=0,kind=0;long long start=0,last=0,until=0;unsigned ticks=0;};
inline unsigned rr_stall(unsigned who,unsigned me,unsigned gap,unsigned foe,unsigned cmd,long long now){
 static thread_local RRStall slots[16]{};
 RRStall* r=&slots[0];
 for(auto& s:slots){if(s.who==who){r=&s;break;}if(!s.who||s.last<r->last)r=&s;}
 if(!who)return cmd;
 if(r->who!=who)*r={who};
 unsigned kind=0;
 if((gap>>8)==3){
  if(me==0x100&&foe==0x800&&cmd==0)kind=1;
  if(me==0x103&&foe==0x700&&cmd==0x2902)kind=2;
 }
 if(!kind){
  if(cmd||foe!=0x700||me!=0x103||(gap>>8)!=3)r->kind=0;
  return cmd;
 }
 if(now<r->until)return cmd;
 if(kind!=r->kind||now-r->last>85){r->start=now;r->ticks=0;r->kind=kind;}
 if(now>r->last)++r->ticks;
 r->last=now;
 if(r->ticks<5||now-r->start<(kind==1?120:300))return cmd;
 r->kind=0;r->until=now+450;
 if(kind==1)return 0x600;
 return gap==0x302?0x101:0x700;
}
