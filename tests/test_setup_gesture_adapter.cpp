#include <Arduino.h>
#include "setup_gesture.h"
#include "reset_diagnostics.h"
#include "chaos_errors.h"
#include <array>
#include <cassert>
#include <cstring>
#include <cstdio>
uint32_t fakeNow=0;static uint32_t ticks=0;static int level=HIGH;
static bool readOk=true,writeOk=true;static unsigned writes=0,pinInitializations=0;
static std::array<uint8_t,512> rtc{};static FakeResetInfo reason;
GestureESP ESP;
uint32_t millis(){return fakeNow;}
void pinMode(int pin,int mode){assert(pin==0&&mode==INPUT_PULLUP);++pinInitializations;}
int digitalRead(int pin){assert(pin==0);return level;}
bool GestureESP::rtcUserMemoryRead(uint32_t offset,uint32_t* data,size_t n){assert(offset==48&&n==16);if(!readOk)return false;memcpy(data,rtc.data()+offset*4,n);return true;}
bool GestureESP::rtcUserMemoryWrite(uint32_t offset,uint32_t* data,size_t n){assert(offset==48&&n==16);++writes;if(!writeOk)return false;memcpy(rtc.data()+offset*4,data,n);return true;}
FakeResetInfo* GestureESP::getResetInfoPtr(){return &reason;}
extern "C" uint32_t system_rtc_clock_cali_proc(void){return 4096;}
extern "C" uint32_t system_get_rtc_time(void){return ticks;}
int main(){
#if defined(ESP8266)
 rtc.fill(0xa5);reason.reason=0;initializeSetupGesture();assert(!pollSetupGesture(true));
 reason.reason=6;ticks=1000;initializeSetupGesture();assert(!pollSetupGesture(true));
 ticks=2000;initializeSetupGesture();assert(!pollSetupGesture(true));
 ticks=3000;initializeSetupGesture();assert(pollSetupGesture(true));assert(!pollSetupGesture(true));
 for(size_t i=0;i<192;++i){assert(rtc[i]==0xa5);}
 for(size_t i=208;i<rtc.size();++i){assert(rtc[i]==0xa5);}
 for(uint32_t nonExternal:{0u,1u,2u,3u,4u,5u,253u,254u}){
  reason.reason=6;ticks+=100;initializeSetupGesture();ticks+=100;initializeSetupGesture();
  reason.reason=nonExternal;initializeSetupGesture();assert(!pollSetupGesture(true));
  reason.reason=6;ticks+=100;initializeSetupGesture();assert(!pollSetupGesture(true));
 }
 reason.reason=0;initializeSetupGesture();reason.reason=6;ticks=1000;initializeSetupGesture();
 ticks=1000+10000000;pollSetupGesture(true);ticks+=100;initializeSetupGesture();assert(!pollSetupGesture(true));
 resetDiagnostics().crashValid=true;ticks+=100;initializeSetupGesture();assert(!pollSetupGesture(true));resetDiagnostics().crashValid=false;
 writeOk=false;ticks+=100;initializeSetupGesture();assert(!pollSetupGesture(true));assert(errorRegistry().last()==ErrorCode::SYS_SETUP_GESTURE);
 const auto failedWrites=writes;for(unsigned i=0;i<20;++i){ticks+=10000000;pollSetupGesture(true);}assert(writes==failedWrites);
 writeOk=true;readOk=false;initializeSetupGesture();assert(!pollSetupGesture(true));readOk=true;
 puts("PASS actual Wemos gesture adapter: three external resets, software/OTA/WDT/power/crash exclusion, RTC-only bounded writes, timeout and read/write failure closed");
#else
 initializeSetupGesture();assert(pinInitializations==1);level=HIGH;assert(!pollSetupGesture(true));
 auto press=[&](){level=LOW;fakeNow+=100;assert(!pollSetupGesture(true));fakeNow+=35;const bool trigger=pollSetupGesture(true);level=HIGH;fakeNow+=100;assert(!pollSetupGesture(true));fakeNow+=35;assert(!pollSetupGesture(true));return trigger;};
 assert(!press());assert(!press());assert(press());assert(writes==0);
 initializeSetupGesture();level=LOW;assert(!pollSetupGesture(true));fakeNow+=1000;assert(!pollSetupGesture(true));
 level=HIGH;fakeNow+=100;pollSetupGesture(true);fakeNow+=35;pollSetupGesture(true);assert(!press());
 initializeSetupGesture();level=HIGH;pollSetupGesture(true);assert(!press());assert(!press());initializeSetupGesture();pollSetupGesture(true);assert(!press());
 assert(!pollSetupGesture(false));assert(writes==0);
 puts("PASS actual ESP32 gesture adapter: GPIO0 pullup/debounce, three BOOT presses, held-at-start ignored, reboot clears sequence, no RTC/Flash writes");
#endif
}
