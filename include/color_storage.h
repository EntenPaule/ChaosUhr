#pragma once
#include "display_colors.h"
#include "chaos_errors.h"
// Sidecar v1, no EEPROM/MqttConfig/backup-format changes. Older firmware ignores it.
template<class FS,class File>class ColorStorage {
 public:
 explicit ColorStorage(FS& fs):fs_(fs){}
 bool load(DisplayColors& colors){
  error_=ErrorCode::None;
  if(!fs_.begin())return fail(ErrorCode::FS_MOUNT);
  if(!fs_.exists(path())){colors=defaultDisplayColors();return true;}
  uint8_t bytes[44];if(!read(path(),bytes)){repair_=true;return fail(ErrorCode::FS_COLORS_CORRUPT);}
  DisplayColors next=defaultDisplayColors();next.overrides=bytes[6]|uint16_t(bytes[7])<<8;
  for(unsigned i=0;i<COLOR_REGIONS;++i)next.rgb[i]={bytes[8+i*3],bytes[9+i*3],bytes[10+i*3]};
  colors=next;repair_=false;return true;
 }
 bool save(DisplayColors& colors,const DisplayColors& next){
  error_=ErrorCode::None;if(!fs_.begin())return fail(ErrorCode::FS_MOUNT);
  if(next.overrides&~((1u<<COLOR_REGIONS)-1))return fail(ErrorCode::CFG_VALUE);
  if(!repair_&&!memcmp(&colors,&next,sizeof next))return true;
  uint8_t bytes[44]={'C','U','C','P',1,0,uint8_t(next.overrides),uint8_t(next.overrides>>8)};
  for(unsigned i=0;i<COLOR_REGIONS;++i){bytes[8+i*3]=next.rgb[i].r;bytes[9+i*3]=next.rgb[i].g;bytes[10+i*3]=next.rgb[i].b;}
  const uint32_t crc=checksum(bytes);for(unsigned i=0;i<4;++i)bytes[40+i]=uint8_t(crc>>(i*8));
  File file=fs_.open(temp(),"w");if(!file)return fail(ErrorCode::FS_OPEN_WRITE);
  const bool written=file.write(bytes,sizeof bytes)==sizeof bytes;file.flush();file.close();
  if(!written){cleanup();return fail(ErrorCode::FS_WRITE);}
  uint8_t checked[44];if(!read(temp(),checked)||memcmp(bytes,checked,sizeof bytes)){cleanup();return fail(ErrorCode::FS_VERIFY_READ);}
  if(!fs_.rename(temp(),path())){cleanup();return fail(ErrorCode::FS_RENAME);}
  colors=next;repair_=false;return true;
 }
 ErrorCode errorCode()const{return error_;}
 static const char* path(){return "/display-colors.bin";}
 private:
 FS& fs_;bool repair_=false;ErrorCode error_=ErrorCode::None;
 static const char* temp(){return "/display-colors.pending";}
 static uint32_t checksum(const uint8_t* bytes){uint32_t value=2166136261u;for(unsigned i=0;i<40;++i)value=(value^bytes[i])*16777619u;return value;}
 bool read(const char* name,uint8_t* bytes){
  File file=fs_.open(name,"r");if(!file)return false;
  const bool ok=file.size()==44&&file.read(bytes,44)==44;file.close();if(!ok)return false;
  const uint16_t mask=bytes[6]|uint16_t(bytes[7])<<8;
  if(memcmp(bytes,"CUCP",4)||bytes[4]!=1||bytes[5]||bytes[38]||bytes[39]||(mask&~((1u<<COLOR_REGIONS)-1)))return false;
  const uint32_t crc=checksum(bytes);for(unsigned i=0;i<4;++i)if(bytes[40+i]!=uint8_t(crc>>(i*8)))return false;
  return true;
 }
 void cleanup(){if(fs_.exists(temp())&&!fs_.remove(temp()))recordError(ErrorCode::FS_REMOVE);}
 bool fail(ErrorCode error){error_=error;return false;}
};
