#include "viewlock.h"
#include "photokeys.h"
#include "rrpad9.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <mutex>
#include <windows.h>
namespace rc {
inline DWORD WINAPI playTone(void* flag){
 if(!::Beep(flag?1040:520,90))::MessageBeep(MB_OK);
 return 0;
}
inline void feedback(bool on){
 static int high=1;
 if(!::QueueUserWorkItem(playTone,on?&high:nullptr,WT_EXECUTEDEFAULT))::MessageBeep(MB_OK);
}
inline void turn(float*a,float*b,float t){
 float c=std::cos(t),s=std::sin(t);
 for(int i=0;i<3;i++){float x=a[i];a[i]=c*x+s*b[i];b[i]=c*b[i]-s*x;}
}
inline void move(float*m,float dt,float speed,float right,float up,float forward,float yaw,float pitch){
 // Rotate around world Y, preserving elevation even after pitching.
 if(yaw!=0){
  const float t=yaw*dt*((m[10]*m[0]-m[8]*m[2])<0?-1.f:1.f);
  const float c=std::cos(t),sn=std::sin(t);
  for(int k=0;k<=8;k+=4){
   float x=m[k],z=m[k+2];m[k]=x*c+z*sn;m[k+2]=z*c-x*sn;
  }
 }
 if(pitch!=0)turn(m+8,m+4,pitch*dt);
 const float length=std::sqrt(m[0]*m[0]+m[2]*m[2]);
 const float lateral=length>.0001f?right/length:0.f;
 m[12]+=speed*dt*(m[0]*lateral+m[8]*forward);
 m[13]+=speed*dt*(up+m[9]*forward);
 m[14]+=speed*dt*(m[2]*lateral+m[10]*forward);
}
inline bool update(unsigned obj,float*m,float nearZ,float farZ){
 static std::mutex lock;
 std::lock_guard guard(lock);
 using Clock=std::chrono::steady_clock;
 auto now=Clock::now();
 static auto last=now;
 static bool enabled=false,prev=false,reset=false;
 static unsigned target=0;
 static float pose[16],speed=1;
 static auto* log=std::fopen("../../logs/camera9.tsv","w");
 static unsigned count=0;
 auto report=[&](const char* msg){
 if(log){std::fprintf(log,"%s %x near %.4g far %.4g pos %.4g %.4g %.4g dir %.3g %.3g %.3g\n",msg,obj,nearZ,farZ,m[12],m[13],m[14],m[8],m[9],m[10]);std::fflush(log);}
 };
 if(count++<10||count%300==0)report("view");
 DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 bool focus=pid==GetCurrentProcessId();
 static Clock::time_point until[256]{};
 auto key=[&](int k){
  if(!focus){until[k]={};return false;}
  auto bits=GetAsyncKeyState(k);
  if((bits&0x8001)!=0)until[k]=now+std::chrono::milliseconds(55);
  return now<until[k];
 };
 if(watchkeys::paused.load()){
  last=now;rrpad::current(false);
  for(auto& t:until)t={};
  if(enabled)for(int i=0;i<16;i++)m[i]=pose[i];
  return enabled;
 }
 static bool wasPhoto=false,automatic=false;
 bool photo=watchkeys::photo.load();
 bool enter=photo&&!wasPhoto,leave=!photo&&wasPhoto;
 wasPhoto=photo;
 if(enter)automatic=!enabled;
 if(leave&&automatic){enabled=false;automatic=false;rrpad::current(false);return false;}
 bool toggle=key(VK_F6),home=key(VK_F7);
 bool start=(enter&&!enabled)||(!photo&&toggle&&!prev),recap=home&&!reset;
 prev=toggle;reset=home;
 if(start&&enabled){enabled=false;rrpad::current(false);feedback(false);report("off");return false;}
 if(start||(recap&&enabled)){
  for(int i=0;i<16;i++)if(!std::isfinite(m[i]))return false;
  for(int i=0;i<16;i++)pose[i]=m[i];
  target=obj;enabled=true;last=now;
  speed=30.f;if(start)feedback(true);report(start?"on":"reset");
 }
 if(!enabled)return false;
 float dt=std::chrono::duration<float>(now-last).count();last=now;
 if(dt>0.05f)dt=0.05f;
 auto axis=[&](int a,int b){return float(key(a))-float(key(b));};
 static float fast=3.f,slow=.2f;
 static Clock::time_point nextRead{};
 if(now>=nextRead){
  nextRead=now+std::chrono::milliseconds(400);
  if(auto* f=std::fopen("C:/rrxx/camera-speed.txt","r")){
   float a,b;
   if(std::fscanf(f,"%f %f",&a,&b)==2 && a>=1.f && a<=10.f && b>=.05f && b<=1.f){
    fast=a;slow=b;
   }
   std::fclose(f);
  }
 }
 bool boost=key(VK_SHIFT),fine=key(VK_CONTROL);
 float mult=boost?fast:fine?slow:1.f;
 float rotation=(!boost&&fine)?.3f:1.25f;
 // The game has negative world Y above the ring.
 const auto pad=rrpad::current(focus);
 move(pose,dt,speed*mult,rrpad::combine(.5f*axis(VK_RIGHT,VK_LEFT),pad.x),
   rrpad::combine(.5f*axis(VK_DOWN,VK_UP),-pad.y),rrpad::combine(axis('I','K'),pad.forward),
   rrpad::combine(axis('H','F'),pad.yaw)*rotation,rrpad::combine(axis('T','G'),-pad.pitch)*rotation);
 for(int i=0;i<16;i++)m[i]=pose[i];
 static auto shown=now;
 if(now-shown>std::chrono::milliseconds(500)){report("pose");shown=now;}
 return true;
}
}

namespace rc {
inline void inverse(const float* a,float* b){
 for(int i=0;i<3;i++){
  for(int j=0;j<3;j++)b[i*4+j]=a[j*4+i];
  b[4*i+3]=0;
  b[12+i]=-(a[12]*a[i*4]+a[13]*a[i*4+1]+a[14]*a[i*4+2]);
 }
 b[15]=1;
}
struct SavedView{unsigned id=0;float basePose[16]{},lastPose[16]{},original[16]{},out[16]{},zoom[2]{},written[2]{};};
inline SavedView saved[32]{};
template<class Read,class Write>
inline void apply(unsigned obj,Read read,Write write){
 float v[16],p[16];
 for(int i=0;i<16;i++)v[i]=read(240+4*i);
 static thread_local unsigned cnt=0;
 if(cnt++<16||cnt%400==0){
  static auto* f=std::fopen("../../logs/cam_bind9.tsv","a");
  if(f){std::fprintf(f,"%x %.3g %.3g %.3g %.3g %.3g %.3g %.3g\n",obj,read(176),read(220),read(236),v[12],v[13],v[14],v[15]);std::fflush(f);}
 }
 if(std::fabs(read(236))>.01f||std::fabs(read(220))<.1f||std::fabs(v[15]-1)>.01f)return;
 std::lock_guard guardRing(viewlock::mutex);
 auto& s=rc::saved[(obj>>5)%32];
 bool same=s.id==obj;
 for(int i=0;i<16;i++)if(v[i]!=s.out[i])same=false;
 if(same)for(int i=0;i<16;i++)v[i]=s.original[i];
 if(std::fabs(v[12])+std::fabs(v[13])+std::fabs(v[14])<.001f)return;
 inverse(v,p);
 if(std::fabs(p[13])>1500.f && std::fabs(p[9])>.99f)return;

 if(std::fabs(p[13])>300.f||std::fabs(p[12])>400.f||std::fabs(p[14])>400.f)return;
 bool active=update(obj,p,read(368),read(372));
 using TileFn=void(*)(unsigned);
 static auto floorFn=(TileFn)GetProcAddress(GetModuleHandleW(L"rexgpu-xenos.dll"),"SetUnderSkyFloor");
 if(floorFn)floorFn(active && p[13]>-11.8f);

 auto& lock=viewlock::frame;
 bool reset=viewlock::restart.exchange(false);
 if(!active||reset)lock.valid=false;
 for(int k=0;k<2;k++){
  unsigned off=k?196:176;
  float current=read(off);
  if(s.id==obj&&current==s.written[k])current=s.zoom[k];
  if(active){
   if(!lock.valid)lock.proj[k]=current;
   s.zoom[k]=current;s.written[k]=lock.proj[k];
   write(off,lock.proj[k]);
  }else if(s.id==obj)write(off,current);
 }
 lock.valid=active;
 bool ours=s.id==obj;
 for(int i=0;i<16;++i)if(read(96+i*4)!=s.lastPose[i])ours=false;
 if(active||ours){
  for(int i=0;i<16;++i){
   if(!ours)s.basePose[i]=read(96+i*4);
   s.lastPose[i]=active?p[i]:s.basePose[i];
   write(96+i*4,s.lastPose[i]);
  }
 }
 if(!active&&!same){s.id=0;return;}
 s.id=active?obj:0;
 for(int i=0;i<16;i++)s.original[i]=v[i];
 if(active)inverse(p,v);
 for(int i=0;i<16;i++){
  s.out[i]=v[i];write(240+i*4,v[i]);write(416+i*4,p[i]);
 }
}
}
