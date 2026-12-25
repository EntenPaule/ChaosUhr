#pragma once
#include "matrix_geometry.h"
#include "chaos_errors.h"
// Independent versioned 20-byte LittleFS record; no EEPROM/NVS changes.
template<class FS,class File>class MatrixStorage {
 public:
 explicit MatrixStorage(FS& fs):fs_(fs){}
 bool load(MatrixGeometry& current){
  error_=ErrorCode::None;if(!fs_.begin())return fail(ErrorCode::FS_MOUNT);
  if(!fs_.exists(path())){current=MatrixGeometry{};return true;}
  uint8_t bytes[20];if(!read(path(),bytes)){repair_=true;return fail(ErrorCode::FS_MATRIX_CORRUPT);}
  decode(bytes,current);repair_=false;return true;
 }
 bool save(const MatrixGeometry& current,const MatrixGeometry& next){
  error_=ErrorCode::None;if(!validMatrixGeometry(next))return fail(ErrorCode::CFG_RANGE);
  if(!fs_.begin())return fail(ErrorCode::FS_MOUNT);
  if(!repair_&&!memcmp(&current,&next,sizeof next))return true;
  uint8_t bytes[20]={'C','U','M','G',1};encode(next,bytes);const uint32_t crc=checksum(bytes);
  for(uint8_t i=0;i<4;++i)bytes[16+i]=uint8_t(crc>>(i*8));
  File file=fs_.open(temp(),"w");if(!file)return fail(ErrorCode::FS_OPEN_WRITE);
  const bool written=file.write(bytes,sizeof bytes)==sizeof bytes;file.flush();file.close();
  if(!written){cleanup();return fail(ErrorCode::FS_WRITE);}
  uint8_t checked[20];if(!read(temp(),checked)||memcmp(bytes,checked,sizeof bytes)){cleanup();return fail(ErrorCode::FS_VERIFY_READ);}
  if(!fs_.rename(temp(),path())){cleanup();return fail(ErrorCode::FS_RENAME);}
  repair_=false;return true;
 }
 ErrorCode errorCode()const{return error_;}
 static const char* path(){return "/matrix-geometry.bin";}
 private:
 FS& fs_;bool repair_=false;ErrorCode error_=ErrorCode::None;
 static const char* temp(){return "/matrix-geometry.pending";}
 static uint32_t checksum(const uint8_t* bytes){uint32_t crc=2166136261u;for(uint8_t i=0;i<16;++i)crc=(crc^bytes[i])*16777619u;return crc;}
 static void encode(const MatrixGeometry& g,uint8_t* b){b[5]=g.width;b[6]=g.height;b[7]=g.panelWidth;b[8]=g.panelHeight;b[9]=g.tileCorner;b[10]=g.tileVertical;b[11]=g.tileZigzag;b[12]=g.alternateRotate;b[13]=g.scale;}
 static void decode(const uint8_t* b,MatrixGeometry& g){g.width=b[5];g.height=b[6];g.panelWidth=b[7];g.panelHeight=b[8];g.tileCorner=b[9];g.tileVertical=b[10];g.tileZigzag=b[11];g.alternateRotate=b[12];g.scale=b[13];}
 bool read(const char* name,uint8_t* b){
  File file=fs_.open(name,"r");if(!file)return false;const bool ok=file.size()==20&&file.read(b,20)==20;file.close();
  if(!ok||memcmp(b,"CUMG",4)||b[4]!=1||b[14]||b[15])return false;
  const uint32_t crc=checksum(b);for(uint8_t i=0;i<4;++i)if(b[16+i]!=uint8_t(crc>>(i*8)))return false;
  MatrixGeometry g;decode(b,g);return validMatrixGeometry(g);
 }
 void cleanup(){if(fs_.exists(temp())&&!fs_.remove(temp()))recordError(ErrorCode::FS_REMOVE);}
 bool fail(ErrorCode e){error_=e;return false;}
};
