#pragma once
#include <stddef.h>
#include <stdint.h>
#define PROGMEM
#define PSTR(x) x
#define pgm_read_byte(p) (*reinterpret_cast<const unsigned char*>(p))
static constexpr int INPUT_PULLUP=2,LOW=0,HIGH=1;
extern uint32_t fakeNow;
uint32_t millis();
void pinMode(int,int);
int digitalRead(int);
struct FakeResetInfo {uint32_t reason=0;};
struct GestureESP {
 bool rtcUserMemoryRead(uint32_t,uint32_t*,size_t);
 bool rtcUserMemoryWrite(uint32_t,uint32_t*,size_t);
 FakeResetInfo* getResetInfoPtr();
};
extern GestureESP ESP;
