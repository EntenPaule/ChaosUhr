#pragma once
#include <stdint.h>
enum {REASON_SOFT_RESTART=4};
inline uint32_t testRtcTicks=0xffff0000u;
inline uint32_t testCalibration=4096;
inline uint32_t system_get_rtc_time(){return testRtcTicks;}
inline uint32_t system_rtc_clock_cali_proc(){return testCalibration;}
