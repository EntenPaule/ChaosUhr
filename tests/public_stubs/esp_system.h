#pragma once
enum esp_reset_reason_t {ESP_RST_POWERON, ESP_RST_SW, ESP_RST_PANIC, ESP_RST_WDT};
inline esp_reset_reason_t fakeResetReason=ESP_RST_POWERON;
inline esp_reset_reason_t esp_reset_reason(){return fakeResetReason;}
