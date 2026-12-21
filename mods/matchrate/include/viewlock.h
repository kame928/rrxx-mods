#pragma once
#include <atomic>
#include <chrono>
#include <mutex>
namespace viewlock {
inline std::atomic<long long> seen{0};
inline long long ms(){return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();}
inline std::atomic<bool> restart{false};
inline void heartbeat(unsigned tick){
 static std::atomic<unsigned> previous{0};
 auto prior=previous.exchange(tick);
 if(tick<prior && tick<30)restart=true;
 seen.store(ms());
}
struct Frame{
 bool valid=false,first=false;
 float pose[16]{},proj[16]{};
 bool begin(long long now,long long last,bool paused,float* p){
  if(!last||(!(paused&&valid)&&now-last>20000)){valid=false;return false;}
  first=!valid;
  if(valid)for(int i=0;i<16;i++)p[i]=pose[i];
  else for(int i=0;i<16;i++)pose[i]=p[i];
  valid=true;return true;
 }
};
inline Frame frame;
inline std::mutex mutex;
}
