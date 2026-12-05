#include "settings.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
int main(){
 const auto original=defaultSettings();
 for(const char* key:{"brightness","nightBrightness"}){
  for(const char* invalid:{"","0","101","-1","1.5","1e2","NaN","Infinity"," 20","20 ","+20"}){auto value=original;assert(!applySetting(value,key,invalid)&&!memcmp(&value,&original,sizeof value));}
  for(const char* valid:{"1","50","100"}){auto value=original;assert(applySetting(value,key,valid));sealSettings(value);assert(validSettings(value));}
 }
 puts("PASS brightness numbers: unchanged server-side 1..100 bounds, strict integer parser, invalid values leave existing settings unchanged");
}
