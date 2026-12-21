#define RR_UNIT
#include "moveset.h"
#include <cassert>
int main(){
 using namespace repertoire;
 unsigned char rows[]={6,1,45,0,0,34,6,2,20,0,0,34,6,3,0,0,0,34,7,1,35,0,0,34};
 auto selectMove=[&](unsigned actor,unsigned tick){return pick(actor,tick,0x601,4,0,rows,true);};
 assert(selectMove(1,1)==0x601);
 observe(1,2,10021,0);
 assert(selectMove(1,20)==0x602);
 observe(1,21,10022,1);
 assert(!get(1,21).moves[0x602].uses);
 assert(selectMove(1,40)==0x602);
 assert(selectMove(2,40)==0x601);
 observe(1,41,10025,0);
 assert(get(1,41).moves[0x602].uses==1);
 assert(pick(1,45,0x5a01,4,0,rows,true)==0x5a01);
 assert(selectMove(1,0)==0x601&&!get(1,0).moves[0x601].uses);
}

