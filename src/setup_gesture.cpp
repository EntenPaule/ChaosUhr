#include <Arduino.h>
#include "setup_gesture.h"
#include "chaos_errors.h"
#if defined(ESP8266)
#include <Esp.h>
#include "reset_diagnostics.h"
extern "C" {
#include <user_interface.h>
}
// User RTC bytes 192..207. eboot uses 0..127; diagnostics uses 128..191.
static constexpr uint32_t GESTURE_RTC_WORD=48;
static_assert(GESTURE_RTC_WORD*4>=40*4+sizeof(MqttResetTrace),"Do not overlap crash/OTA RTC storage");
static_assert(GESTURE_RTC_WORD*4+sizeof(ResetGestureRecord)<=512,"Stay in user RTC");
static ResetGestureRecord record;
static uint32_t calibration=0;
static bool requested=false,rtcDisabled=false;
static bool writeRecord(){
  if(ESP.rtcUserMemoryWrite(GESTURE_RTC_WORD,reinterpret_cast<uint32_t*>(&record),sizeof record))return true;
  rtcDisabled=true;recordError(ErrorCode::SYS_SETUP_GESTURE);return false;
}
void initializeSetupGesture(){
  requested=false;rtcDisabled=false;record={};
  if(!ESP.rtcUserMemoryRead(GESTURE_RTC_WORD,reinterpret_cast<uint32_t*>(&record),sizeof record)){
    rtcDisabled=true;recordError(ErrorCode::SYS_SETUP_GESTURE);return;
  }
  const auto* info=ESP.getResetInfoPtr();
  const bool external=info && info->reason==REASON_EXT_SYS_RST && !resetDiagnostics().crashValid;
  calibration=system_rtc_clock_cali_proc();
  if(!validRtcCalibration(calibration)){record={};writeRecord();rtcDisabled=true;recordError(ErrorCode::SYS_SETUP_GESTURE);return;}
  const bool fired=resetGestureBoot(record,external,system_get_rtc_time(),calibration);
  // Refuse the request unless the RTC transition (including counter clear) succeeded.
  if(writeRecord())requested=fired;
}
bool pollSetupGesture(bool enabled){
  if(!rtcDisabled && validGestureRecord(record) && (!enabled || gestureExpired(record,system_get_rtc_time(),calibration))){record={};writeRecord();}
  const bool result=requested && enabled && !rtcDisabled;requested=false;return result;
}
#elif defined(ESP32)
static BootButtonGesture button;
void initializeSetupGesture(){button={};pinMode(0,INPUT_PULLUP);}
bool pollSetupGesture(bool enabled){return button.poll(millis(),digitalRead(0)==LOW,enabled);}
#else
void initializeSetupGesture(){}
bool pollSetupGesture(bool){return false;}
#endif
