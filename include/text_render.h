#pragma once
#include "pixel_font.h"
#include <stddef.h>
#include <stdint.h>

// Numeric display values may have one decimal point and an optional unit.
// Dates, IPs, labels and ordinary text retain their existing spacing.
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
inline uint8_t textGlyphWidth(char ch,bool decimal){return decimal && ch=='.'?1:FONT_WIDTH;}
inline uint8_t textGlyphRow(char ch,uint8_t row,bool decimal){return decimal && ch=='.'?(row==FONT_HEIGHT-1?1:0):fontRow(ch,row);}
inline int textPixelWidth(const char* text,bool numeric=false){
  if(!text || !*text)return 0;
  const bool decimal=numeric && compactDecimalText(text);int width=-1;
  for(;*text;++text)width+=textGlyphWidth(*text,decimal)+1;
  return width;
}
// Caller supplies its existing color through the callback. No heap or color state.
template<class Pixel>void textPixels(const char* text,int x,int y,bool numeric,Pixel pixel){
  if(!text)return;
  const bool decimal=numeric && compactDecimalText(text);
  for(;*text;++text){
    const uint8_t width=textGlyphWidth(*text,decimal);
    for(uint8_t row=0;row<FONT_HEIGHT;++row){
      const uint8_t bits=textGlyphRow(*text,row,decimal);
      for(uint8_t col=0;col<width;++col)if(bits&(1<<(width-1-col)))pixel(x+col,y+row);
    }
    x+=width+1;
  }
}
