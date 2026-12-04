#include "setup_gesture.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
int main(){
 ResetGestureRecord r;assert(!resetGestureBoot(r,false,1,4096));
 assert(!resetGestureBoot(r,true,100,4096));assert(validGestureRecord(r)&&r.count==1);
 assert(!resetGestureBoot(r,true,200,4096));assert(r.count==2);
 assert(resetGestureBoot(r,true,300,4096));assert(!validGestureRecord(r));
 for(uint32_t initial:{0u,0xfffffff0u}){
  r={};assert(!resetGestureBoot(r,true,initial,4096));assert(!resetGestureBoot(r,true,initial+5000000,4096));
  assert(!resetGestureBoot(r,true,initial+10000000,4096));assert(r.count==1); // Total window, not per-reset sliding.
 }
 r={};resetGestureBoot(r,true,100,4096);r.checksum^=1;assert(!resetGestureBoot(r,true,200,4096)&&r.count==1);
 assert(!resetGestureBoot(r,true,300,0)&&!validGestureRecord(r));
 BootButtonGesture b;uint32_t now=0;assert(!b.poll(now,false,true));
 auto pulse=[&](uint32_t delay){now+=delay;b.poll(now,true,true);now+=35;bool result=b.poll(now,true,true);now+=1;b.poll(now,false,true);now+=35;b.poll(now,false,true);return result;};
 assert(!pulse(10));assert(!pulse(10));assert(pulse(10));
 b={};now=0xfffffff0;b.poll(now,false,true);assert(!pulse(10));assert(!pulse(10));assert(pulse(10));
 b={};now=0;b.poll(now,false,true);assert(!pulse(1));assert(!pulse(10001));assert(!pulse(1));
 b.poll(now,false,false);assert(!pulse(1));
 b={};now=0;b.poll(now,false,true);for(unsigned i=0;i<10;++i){b.poll(++now,true,true);b.poll(++now,false,true);}assert(!pulse(100));
 puts("PASS setup gesture state machines: exact count/total ten-second deadline, debounce/bounce, rollover, corruption, invalid clock and disabled state");
}
