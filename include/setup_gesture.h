#pragma once
#include <stddef.h>
#include <stdint.h>

static constexpr uint32_t SETUP_GESTURE_WINDOW_MS=10000;
static constexpr uint32_t SETUP_GESTURE_DEBOUNCE_MS=35;
struct ResetGestureRecord {uint32_t magic=0,started=0,count=0,checksum=0;};
static_assert(sizeof(ResetGestureRecord)==16,"RTC-only gesture record");
inline uint32_t gestureChecksum(const ResetGestureRecord& r){
  uint32_t value=2166136261u;const auto* bytes=reinterpret_cast<const uint8_t*>(&r);
  for(size_t i=0;i<offsetof(ResetGestureRecord,checksum);++i)value=(value^bytes[i])*16777619u;
  return value;
}
inline bool validGestureRecord(const ResetGestureRecord& r){return r.magic==0x43544731 && r.count>0 && r.count<3 && r.checksum==gestureChecksum(r);}
inline bool validRtcCalibration(uint32_t calibration){return calibration>=4096 && calibration<=4096000;}
inline bool gestureExpired(const ResetGestureRecord& r,uint32_t ticks,uint32_t calibration){
  return !validRtcCalibration(calibration) || ((static_cast<uint64_t>(static_cast<uint32_t>(ticks-r.started))*calibration)>>12)>=SETUP_GESTURE_WINDOW_MS*1000ULL;
}
inline bool resetGestureBoot(ResetGestureRecord& r,bool external,uint32_t ticks,uint32_t calibration){
  if(!external || !validRtcCalibration(calibration)){r={};return false;}
  if(!validGestureRecord(r) || gestureExpired(r,ticks,calibration))r={0x43544731,ticks,0,0};
  if(++r.count==3){r={};return true;}
  r.checksum=gestureChecksum(r);return false;
}
// ESP32 uses the user-approved BOOT input, not ambiguous EN/power-on reasons.
class BootButtonGesture {
 public:
  bool poll(uint32_t now,bool pressed,bool enabled){
    if(!enabled){*this={};return false;}
    if(!initialized_){initialized_=true;raw_=stable_=pressed;changedAt_=now;released_=!pressed;return false;}
    if(count_ && static_cast<uint32_t>(now-started_)>=SETUP_GESTURE_WINDOW_MS)count_=0;
    if(pressed!=raw_){raw_=pressed;changedAt_=now;}
    if(raw_==stable_ || static_cast<uint32_t>(now-changedAt_)<SETUP_GESTURE_DEBOUNCE_MS)return false;
    stable_=raw_;
    if(!stable_){released_=true;return false;}
    if(!released_)return false;
    released_=false;
    if(!count_)started_=now;
    if(++count_==3){count_=0;return true;}
    return false;
  }
 private:
  uint32_t started_=0,changedAt_=0;uint8_t count_=0;
  bool initialized_=false,raw_=false,stable_=false,released_=false;
};
void initializeSetupGesture();
bool pollSetupGesture(bool enabled);
