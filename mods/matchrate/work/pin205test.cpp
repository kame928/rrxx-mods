#include "strictedge.h"
#include <cassert>
int main(){
 unsigned waits[]={20,10,5};
 for(unsigned p=0;p<3;++p){
  rrsubmission::Pin pin{};
  for(unsigned i=0;i<40;++i)
   assert(pin.pending(1,100+i,10079,p,2)==(i<waits[p]));
  assert(!pin.pending(1,140,10079,p,1));
 }
}
