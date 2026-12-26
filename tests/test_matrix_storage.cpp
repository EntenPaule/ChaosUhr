#include "matrix_storage.h"
#include "memory_animation_fs.h"
#include <cassert>
#include <cstdio>
int main(){
 MemoryAnimationFS fs;MatrixStorage<MemoryAnimationFS,AnimationFile> storage(fs);MatrixGeometry current,next{32,16,16,16};
 fs.put("/mqtt.bin","preserve");fs.put("/fixture.chaos","preserve animation");assert(storage.load(current)&&fs.writeCalls==0&&fs.formats==0);assert(storage.save(current,current)&&fs.writeCalls==0);
 assert(storage.save(current,next));assert(current.width==20);const auto saved=*fs.files.at(storage.path());assert(saved.size()==148);MatrixGeometry restored;assert(storage.load(restored)&&!memcmp(&restored,&next,sizeof next));auto writes=fs.writeCalls;assert(storage.save(restored,next)&&fs.writeCalls==writes);
 for(unsigned fault=0;fault<5;++fault){
  fs.openWriteFails=fault==0;fs.writeFails=fault==1;fs.renameFails=fault==2;fs.readFails=fault==3;fs.corruptRead=fault==4;
  MatrixGeometry changed{16,32,16,16};assert(!storage.save(restored,changed));assert(*fs.files.at(storage.path())==saved&&restored.width==32);
  fs.openWriteFails=fs.writeFails=fs.renameFails=fs.readFails=fs.corruptRead=false;
 }
 for(unsigned byte=0;byte<saved.size();++byte){*fs.files.at(storage.path())=saved;(*fs.files.at(storage.path()))[byte]^=1;MatrixGeometry safe;assert(!storage.load(safe)&&safe.width==20&&storage.errorCode()==ErrorCode::FS_MATRIX_CORRUPT);}
 *fs.files.at(storage.path())=saved;assert(storage.load(restored));fs.put("/matrix-geometry.pending","torn write");assert(storage.load(restored)&&restored.width==32);
 // Exact legacy format: migration is read-only and retains alternating 180 degrees.
 std::vector<uint8_t> legacy={'C','U','M','G',1,32,16,16,16,0,0,0,1,0,0,0,0,0,0,0};
 uint32_t hash=2166136261u;for(unsigned i=0;i<16;++i)hash=(hash^legacy[i])*16777619u;for(unsigned i=0;i<4;++i)legacy[16+i]=uint8_t(hash>>(i*8));
 *fs.files.at(storage.path())=legacy;writes=fs.writeCalls;assert(storage.load(restored)&&restored.alternateRotate==1&&restored.rotation(1)==0&&fs.writeCalls==writes);assert(storage.save(restored,restored)&&fs.writeCalls==writes);
 next=restored;next.setRotation(1,1);assert(storage.save(restored,next));assert(storage.load(restored)&&restored.rotation(1)==1&&restored.alternateRotate==1);assert(fs.files.at(storage.path())->size()==148);
 fs.mountable=false;assert(!storage.save(restored,next)&&fs.formats==0);assert(fs.files.count("/mqtt.bin")&&fs.files.count("/fixture.chaos"));
 puts("PASS matrix storage: v1 read-only migration and v2 per-module rotation roundtrip, no boot/no-op writes, fault/corruption/interrupted-write preservation, no formatting or other-file deletion");
}
