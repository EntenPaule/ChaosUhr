#include "color_storage.h"
#include "memory_animation_fs.h"
#include "weather_icons.h"
#include "brightness_control.h"
#include <cassert>
#include <cstdio>
int main(){
 MemoryAnimationFS fs;ColorStorage<MemoryAnimationFS,AnimationFile> storage(fs);auto colors=defaultDisplayColors();
 fs.put("/mqtt.bin","older MQTT settings");fs.put("/brightness-policy.bin","old policy");fs.put("/fixture.chaos","old animation");const auto originalFiles=fs.files.size();
 assert(storage.load(colors)&&!colors.overrides&&fs.files.size()==originalFiles&&fs.writeCalls==0);
 assert(storage.save(colors,colors)&&fs.writeCalls==0);
 for(uint32_t old:{0u,0xffffffu,0xffa000u})for(uint8_t i=0;i<COLOR_REGIONS;++i)assert(displayColor(colors,i,old)==old);
 for(unsigned channel=0;channel<3;++channel)for(unsigned value=0;value<256;++value){
  char text[8];const uint32_t rgb=value<<(8*channel);snprintf(text,sizeof text,"#%06lx",static_cast<unsigned long>(rgb&0xffffffu));
  auto next=colors;assert(applyDisplayColor(next,COLOR_CLOCK,text));assert(displayColor(next,COLOR_CLOCK,0)==rgb);
 }
 auto next=colors;assert(applyDisplayColor(next,COLOR_CLOCK,"#1234aF"));assert(storage.save(colors,next));auto saved=*fs.files.at(storage.path());
 for(const char* bad:{"#12345","#1234567","#-10000","#gg0000","255,0,0","AUTO","#123456\n",""}){auto n=colors;assert(!applyDisplayColor(n,0,bad));assert(!memcmp(&n,&colors,sizeof n));}
 const auto calls=fs.writeCalls;assert(storage.save(colors,colors)&&fs.writeCalls==calls);
 for(unsigned fault=0;fault<5;++fault){
  fs.writeFails=fault==0;fs.openWriteFails=fault==1;fs.renameFails=fault==2;fs.readFails=fault==3;fs.corruptRead=fault==4;
  next=colors;assert(applyDisplayColor(next,COLOR_CLOCK,"#ffffff"));assert(!storage.save(colors,next));assert(colors.rgb[0].value()==0x1234af&&*fs.files.at(storage.path())==saved);
  fs.writeFails=fs.openWriteFails=fs.renameFails=fs.readFails=fs.corruptRead=false;
 }
 for(unsigned byte=0;byte<saved.size();++byte){
  *fs.files.at(storage.path())=saved;(*fs.files.at(storage.path()))[byte]^=1;auto retained=colors;
  assert(!storage.load(retained)&&!memcmp(&retained,&colors,sizeof colors));assert(storage.errorCode()==ErrorCode::FS_COLORS_CORRUPT);
 }
 *fs.files.at(storage.path())=saved;auto restored=defaultDisplayColors();assert(storage.load(restored)&&!memcmp(&restored,&colors,sizeof colors));
 fs.put("/display-colors.pending","interrupted");assert(storage.load(restored));
 assert(applyDisplayColor(restored,COLOR_HUMIDITY,"#00ff00"));assert(sensorDisplayColor(restored,0,"%",0)==0x00ff00);assert(sensorDisplayColor(restored,0,"W",123)==123);
 assert(applyDisplayColor(restored,COLOR_TEMPERATURE,"#ff0000"));assert(sensorDisplayColor(restored,1,"°C",0)==0xff0000);
 assert(applyDisplayColor(restored,COLOR_SENSOR0,"#0000ff"));assert(sensorDisplayColor(restored,0,"%",0)==0x0000ff&&sensorDisplayColor(restored,0,"%",0,true)==0x0000ff);
 for(uint8_t kind=WEATHER_SUN;kind<=WEATHER_NIGHT;++kind){
  weatherIcon(static_cast<WeatherKind>(kind),100, [&](int,int,uint32_t rgb){assert(displayColor(colors,COLOR_WEATHER,rgb)==rgb);});
 }
 const auto decision=decideBrightness(true,{true,true},{true,100},100,30);assert(decision.scale==0&&decision.source==BrightnessSource::NightOff);
 fs.mountable=false;assert(!storage.save(colors,next)&&fs.formats==0);assert(fs.files.count("/mqtt.bin")&&fs.files.count("/brightness-policy.bin")&&fs.files.count("/fixture.chaos"));
 puts("PASS colors: full RGB channels, defaults preserve legacy weather/labels, sensor precedence, independent sidecar, no migration writes, roundtrip/faults/corruption/unchanged writes, night-off preserved");
}
