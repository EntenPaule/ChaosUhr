#pragma once
#include <stdint.h>
#include <string.h>
enum ColorRegion:uint8_t {COLOR_CLOCK,COLOR_DATE,COLOR_SECONDS,COLOR_WEATHER,COLOR_TEMPERATURE,COLOR_HUMIDITY,COLOR_SENSOR0,COLOR_SENSOR1,COLOR_SENSOR2,COLOR_SENSOR3,COLOR_REGIONS};
struct DisplayRgb {uint8_t r,g,b;uint32_t value()const{return (uint32_t(r)<<16)|(uint32_t(g)<<8)|b;}};
struct DisplayColors {DisplayRgb rgb[COLOR_REGIONS];uint16_t overrides=0;};
static_assert(sizeof(DisplayColors)==32,"Bounded color state, outside EEPROM and MQTT layouts");
inline const char* colorKey(uint8_t region){
 static const char* const names[]={"clock","date","seconds","weather","temperature","humidity","sensor0","sensor1","sensor2","sensor3"};
 return region<COLOR_REGIONS?names[region]:"";
}
inline DisplayColors defaultDisplayColors(){
 return {{{0,180,240},{255,140,35},{0,0,32},{100,170,255},{255,170,50},{255,180,60},{255,180,60},{255,180,60},{255,180,60},{255,180,60}},0};
}
inline uint32_t displayColor(const DisplayColors& colors,uint8_t region,uint32_t legacy){
 return region<COLOR_REGIONS && (colors.overrides&(1u<<region))?colors.rgb[region].value():legacy;
}
inline uint32_t sensorDisplayColor(const DisplayColors& colors,uint8_t slot,const char* unit,uint32_t legacy,bool label=false){
 if(slot>=4)return legacy;
 const uint8_t own=COLOR_SENSOR0+slot;
 if(colors.overrides&(1u<<own))return colors.rgb[own].value();
 if(!label && unit){
  if(!strcmp(unit,"%"))return displayColor(colors,COLOR_HUMIDITY,legacy);
  if(!strcmp(unit,"C")||!strcmp(unit,"°C")||!strcmp(unit,"F")||!strcmp(unit,"°F"))return displayColor(colors,COLOR_TEMPERATURE,legacy);
 }
 return legacy;
}
inline int colorHex(char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:-1;}
inline bool applyDisplayColor(DisplayColors& colors,uint8_t region,const char* text){
 if(region>=COLOR_REGIONS||!text)return false;
 if(!strcmp(text,"auto")){colors.overrides&=~(1u<<region);return true;}
 if(strlen(text)!=7||text[0]!='#')return false;
 uint32_t value=0;for(unsigned i=1;i<7;++i){int digit=colorHex(text[i]);if(digit<0)return false;value=(value<<4)|digit;}
 colors.rgb[region]={uint8_t(value>>16),uint8_t(value>>8),uint8_t(value)};colors.overrides|=1u<<region;return true;
}
