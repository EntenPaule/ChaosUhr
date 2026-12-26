#pragma once
#include <cstdint>
inline uint64_t fakeRtcUs=1000000;
inline uint64_t esp_rtc_get_time_us(){return fakeRtcUs;}
