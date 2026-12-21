#include <cstdio>
#include <windows.h>
namespace matchrate {
constexpr unsigned presets[10]={200,25,50,75,90,100,110,125,150,175};
constexpr unsigned digit(unsigned n){return 8u<<n;}
struct Speed {
 unsigned rate=100,held=0;
 unsigned percent() const {return rate;}
 bool change(unsigned keys){
   unsigned edge=keys & ~held;
   held=keys;
   if(edge&2)rate=100;
   else if(edge&~7u){
     for(unsigned n=0;n<10;++n)if(edge&digit(n)){rate=presets[n];break;}
   }else if((edge&1)&&rate>25)rate-=5;
   else if((edge&4)&&rate<200)rate+=5;
   return edge!=0;
 }
 unsigned long long interval(unsigned long long base) const{
   auto n=base*100/percent();
   return n?n:1;
 }
};
template<class Down> inline unsigned bindings(Down down){
 unsigned keys=0;
 if(down(VK_NEXT))keys|=1;
 if(down(VK_END))keys|=2;
 if(down(VK_PRIOR))keys|=4;
 if(down(VK_F5)){
   for(unsigned n=0;n<10;++n)
     if(down('0'+n)||down(VK_NUMPAD0+n))keys|=digit(n);
 }
 return keys;
}
inline unsigned poll(){
 DWORD pid=0;
 GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 if(pid!=GetCurrentProcessId())return 0;
 return bindings([](int key){return (GetAsyncKeyState(key)&0x8000)!=0;});
}
}
