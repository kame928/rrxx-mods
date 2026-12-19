
#pragma once
#include <cstdio>
inline thread_local bool rr_floor=false;
inline bool rr_hit_on(){
 static const bool enabled=[](){
 auto* file=std::fopen("C:/rrxx/rrxx_data/extraido/pac/misc.pac","rb");
 if(!file)return false;
 std::fseek(file,15591130,SEEK_SET);int c=std::fgetc(file);std::fclose(file);return c=='1';
 }();
 return enabled;
}
inline bool rr_strike(unsigned id){return (id>=4000&&id<=4029)||(id>=4500&&id<=4522)||(id>=5000&&id<=5044);}
inline float rr_min_gain(float prev,float next,float cap){
 if(cap>0 && prev>=0 && prev<cap && next<prev+cap*0.02f)return prev+cap*0.02f;
 return next;
}
