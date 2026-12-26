#pragma once
#include <cstddef>
#include <cstring>
#include <vector>
#include "esp_wifi.h"
using nvs_handle_t=unsigned;
using esp_err_t=int;
enum nvs_open_mode_t {NVS_READONLY,NVS_READWRITE};
inline constexpr esp_err_t ESP_ERR_NVS_NOT_FOUND=1;
inline std::vector<unsigned char> fakeNvsRestart;
inline bool fakeNvsEraseFails=false,fakeNvsWriteFails=false;
inline esp_err_t nvs_open(const char*,nvs_open_mode_t mode,nvs_handle_t* handle){
  if(mode==NVS_READONLY && fakeNvsRestart.empty())return ESP_ERR_NVS_NOT_FOUND;
  *handle=1;
  return ESP_OK;
}
inline esp_err_t nvs_set_blob(nvs_handle_t,const char*,const void* input,size_t size){
  if(fakeNvsWriteFails)return ESP_FAIL;
  const auto* first=static_cast<const unsigned char*>(input);
  fakeNvsRestart.assign(first,first+size);
  return ESP_OK;
}
inline esp_err_t nvs_get_blob(nvs_handle_t,const char*,void* output,size_t* size){
  if(fakeNvsRestart.empty())return ESP_ERR_NVS_NOT_FOUND;
  if(*size<fakeNvsRestart.size())return ESP_FAIL;
  *size=fakeNvsRestart.size();
  memcpy(output,fakeNvsRestart.data(),*size);
  return ESP_OK;
}
inline esp_err_t nvs_erase_key(nvs_handle_t,const char*){
  if(fakeNvsEraseFails)return ESP_FAIL;
  fakeNvsRestart.clear();
  return ESP_OK;
}
inline esp_err_t nvs_commit(nvs_handle_t){return ESP_OK;}
inline void nvs_close(nvs_handle_t){}
