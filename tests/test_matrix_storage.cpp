#include "matrix_storage.h"
#include "memory_animation_fs.h"
#include <cassert>
#include <cstdio>
int main(){
 MemoryAnimationFS fs;MatrixStorage<MemoryAnimationFS,AnimationFile> storage(fs);MatrixGeometry current,next{32,16,16,16};
 fs.put("/mqtt.bin","preserve");fs.put("/fixture.chaos","preserve animation");assert(storage.load(current)&&fs.writeCalls==0&&fs.formats==0);assert(storage.save(current,current)&&fs.writeCalls==0);
 assert(storage.save(current,next));assert(current.width==20);const auto saved=*fs.files.at(storage.path());assert(saved.size()==20);MatrixGeometry restored;assert(storage.load(restored)&&!memcmp(&restored,&next,sizeof next));auto writes=fs.writeCalls;assert(storage.save(restored,next)&&fs.writeCalls==writes);
 for(unsigned fault=0;fault<5;++fault){
  fs.openWriteFails=fault==0;fs.writeFails=fault==1;fs.renameFails=fault==2;fs.readFails=fault==3;fs.corruptRead=fault==4;
  MatrixGeometry changed{16,32,16,16};assert(!storage.save(restored,changed));assert(*fs.files.at(storage.path())==saved&&restored.width==32);
  fs.openWriteFails=fs.writeFails=fs.renameFails=fs.readFails=fs.corruptRead=false;
 }
 for(unsigned byte=0;byte<saved.size();++byte){*fs.files.at(storage.path())=saved;(*fs.files.at(storage.path()))[byte]^=1;MatrixGeometry safe;assert(!storage.load(safe)&&safe.width==20&&storage.errorCode()==ErrorCode::FS_MATRIX_CORRUPT);}
 *fs.files.at(storage.path())=saved;assert(storage.load(restored));fs.put("/matrix-geometry.pending","torn write");assert(storage.load(restored)&&restored.width==32);
 fs.mountable=false;assert(!storage.save(restored,next)&&fs.formats==0);assert(fs.files.count("/mqtt.bin")&&fs.files.count("/fixture.chaos"));
 puts("PASS matrix storage: 20-byte roundtrip, no boot/no-op writes, fault/corruption/interrupted-write preservation, no formatting or other-file deletion");
}
