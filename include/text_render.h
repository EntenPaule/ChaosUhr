#pragma once
#include "pixel_font.h"
#include <stddef.h>
#include <stdint.h>

// Numeric display values may have one decimal point and an optional unit.
// Date spacing is explicitly selected; IPs and ordinary text stay unchanged.
inline bool compactDecimalText(const char* text){
  if(!text)return false;
  if(*text=='-' || *text=='+')++text;
  bool digit=false;
  while(*text>='0' && *text<='9'){digit=true;++text;}
  if(!digit || *text++!='.' || *text<'0' || *text>'9')return false;
  while(*text>='0' && *text<='9')++text;
  for(;*text;++text)if(*text=='.' || (*text>='0' && *text<='9'))return false;
  return true;
}
inline uint8_t textGlyphWidth(char ch,bool decimal){return ch=='%'?5:decimal && ch=='.'?1:FONT_WIDTH;}
inline uint8_t textGlyphRow(char ch,uint8_t row,bool decimal){
  if(row>=FONT_HEIGHT)return 0;
  if(ch=='%'){
    static constexpr uint8_t rows[]={0b11001,0b11010,0b00100,0b01011,0b10011};
    return rows[row];
  }
  return decimal && ch=='.'?(row==FONT_HEIGHT-1?1:0):fontRow(ch,row);
}
inline bool compactDateDot(const char* start,const char* at){
  return *at=='.' && at>start && at[-1]>='0' && at[-1]<='9' && at[1]>='0' && at[1]<='9';
}
inline int textPixelWidth(const char* text,bool numeric=false,bool date=false){
  if(!text || !*text)return 0;
  const char* start=text;const bool decimal=numeric && compactDecimalText(text);int width=-1;
  for(;*text;++text)width+=textGlyphWidth(*text,decimal || (date && compactDateDot(start,text)))+1;
  return width;
}
// Caller supplies its existing color through the callback. No heap or color state.
template<class Pixel>void textPixels(const char* text,int x,int y,bool numeric,Pixel pixel,int viewportWidth=0,bool date=false){
  if(!text)return;
  const char* start=text;const bool decimal=numeric && compactDecimalText(text);
  for(;*text && (!viewportWidth || x<viewportWidth);++text){
    const bool compact=decimal || (date && compactDateDot(start,text));
    const uint8_t width=textGlyphWidth(*text,compact);
    if(viewportWidth && x+width<=0){x+=width+1;continue;}
    for(uint8_t row=0;row<FONT_HEIGHT;++row){
      const uint8_t bits=textGlyphRow(*text,row,compact);
      for(uint8_t col=0;col<width;++col)if(bits&(1<<(width-1-col)))pixel(x+col,y+row);
    }
    x+=width+1;
  }
}
