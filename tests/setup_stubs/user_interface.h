#pragma once
#include <stdint.h>
#define REASON_EXT_SYS_RST 6
uint32_t system_rtc_clock_cali_proc(void);
uint32_t system_get_rtc_time(void);
