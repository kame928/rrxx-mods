#pragma once
#include <chrono>
#include <mutex>
#include <cmath>
namespace rrpad {
using clock=std::chrono::steady_clock;
struct Input {float x=0,y=0,yaw=0,pitch=0,forward=0;};
struct Shared{
 std::mutex lock;
 Input last{};
 clock::time_point sampled{},activeUntil{};
};
inline Shared state;
inline void stick(int x,int y,float& a,float& b){
 // Suppress vertical leakage up to 26.6 degrees from horizontal.
 if(std::abs(y)*2<=std::abs(x))y=0;
 float r=std::sqrt(float(x)*x+float(y)*y);
 constexpr float zone=6553.f;
 if(r<=zone){a=b=0;return;}
 float scale=(r>=32767.f?1.f:(r-zone)/(32767.f-zone))/r;
 a=x*scale;b=y*scale;
}
inline bool sample(unsigned buttons,int lx,int ly,int rx,int ry){
 std::lock_guard guard(state.lock);
 auto now=clock::now();
 if(now>=state.activeUntil){state.last={};return false;}
 stick(lx,ly,state.last.x,state.last.y);
 stick(rx,ry,state.last.yaw,state.last.pitch);
 state.last.forward=float(buttons&1)-float((buttons>>1)&1);
 state.sampled=now;
 return true;
}
inline Input current(bool active){
 std::lock_guard guard(state.lock);
 auto now=clock::now();
 if(!active){state.activeUntil={};state.last={};return {};}
 state.activeUntil=now+std::chrono::milliseconds(180);
 if(now-state.sampled>std::chrono::milliseconds(120))return {};
 return state.last;
}
inline float combine(float a,float b){float v=a+b;return v>1?1:v< -1?-1:v;}
}
