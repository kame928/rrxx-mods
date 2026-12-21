#pragma once
#include <windows.h>
#include <atomic>
#include <cstdio>
namespace watchkeys {
inline std::atomic<bool> paused{false},hidden{false};
inline std::atomic<bool> photo{false},request{false};
inline void poll(unsigned addr, unsigned &buttons,bool stop){
 static bool f8=false,f9=false;
 
 static auto fp=fopen("../../logs/watchkeys.tsv","w");
 DWORD pid=0; GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 bool focus=pid==GetCurrentProcessId();
 auto now=GetTickCount64();
 bool a=focus&&(GetAsyncKeyState(VK_F8)&0x8000);
 bool b=focus&&(GetAsyncKeyState(VK_F9)&0x8000);
 if(a&&!f8){
  static auto setHud=(void(*)(unsigned))GetProcAddress(GetModuleHandleW(L"rexgpu-xenos.dll"),"ToggleMatchHud");
  if(setHud){hidden=!hidden.load();setHud(hidden.load());}
 }
 static ULONGLONG deadline=0;
 if(b&&!f9 && !stop){request=true;deadline=now+250;}
 if(now>deadline)request=false;
 if(paused.exchange(stop)!=stop||(a&&!f8)||(b&&!f9)){
   if(fp){fprintf(fp,"%llu pause=%d F8=%d F9=%d hidden=%d buttons=%x\n",now,stop,a,b,int(hidden.load()),buttons);fflush(fp);}
 }
 if(photo.load())buttons&=~16u;
 f8=a;f9=b;
}
}
