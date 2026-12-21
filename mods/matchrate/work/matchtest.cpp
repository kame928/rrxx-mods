#include "matchrate.h"
#include <cassert>
int main(){
 using namespace matchrate;
 Speed s;
 assert(s.percent()==100);
 unsigned expected[]={200,25,50,75,90,100,110,125,150,175};
 auto check=[&](unsigned k,unsigned n){
  assert(s.change(k)&&s.percent()==n);
  assert(!s.change(k)&&s.percent()==n);
  s.change(0);
  assert(s.interval(600)==60000/n);
 };
 for(int pad=0;pad<2;++pad)for(int i=0;i<10;++i){
  int key=(pad?VK_NUMPAD0:'0')+i;
  assert(!bindings([&](int k){return k==key;}));
  check(bindings([&](int k){return k==key||k==VK_F5;}),expected[i]);
 }
 assert(!bindings([](int k){return k==VK_F5||k==VK_F2||k==VK_F3||k==VK_F4;}));
 check(2,100);
 for(int n=95;n>=25;n-=5)check(1,n);
 check(1,25);
 for(int n=30;n<=200;n+=5)check(4,n);
 check(4,200);
 check(2,100);
}
