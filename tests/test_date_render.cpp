#include "text_render.h"
#include "clock_text.h"
#include <cassert>
#include <cstring>
#include <set>
#include <utility>
#include <cstdio>
int main(){
 for(const char* text:{"Samstag 05.12.2026","sa 05.12.2026","Montag 01.01.2027"}){
  const int width=textPixelWidth(text,false,true);
  assert(width==static_cast<int>(strlen(text)*4-5));
  int x=0;
  for(const char* at=text;*at;++at){
   const bool dot=compactDateDot(text,at);
   if(dot){
    std::set<std::pair<int,int>> points;
    textPixels(text,0,0,false,[&](int px,int py){points.emplace(px,py);},0,true);
    assert(points.count({x,4})&&!points.count({x-1,4})&&points.count({x-2,4}));
   }
   x+=textGlyphWidth(*at,dot)+1;
  }
  assert(dateScrollPixels(0,width)==20);
  assert(dateScrollPixels((width+24)*DATE_SCROLL_MS,width)==20);
  assert(dateScrollPixels((width+23)*DATE_SCROLL_MS,width)==-width-3);
  for(int start=20;start>=-width;--start){
   std::set<std::pair<int,int>> full,clipped;
   textPixels(text,start,9,false,[&](int px,int py){if(px>=0&&px<20)full.emplace(px,py);},0,true);
   textPixels(text,start,9,false,[&](int px,int py){if(px>=0&&px<20)clipped.emplace(px,py);},20,true);
   assert(full==clipped);
  }
 }
 for(const char* text:{"192.168.4.1","Raum 2.3","Warte auf Zeit"})assert(textPixelWidth(text)==static_cast<int>(strlen(text)*4-1));
 assert(dateScrollPixels(125,0)==20);
 puts("PASS date rendering: explicit date kerning, one blank LED, shared widths/full scroll cycle, all visible pixels, unchanged IP/ordinary text");
}
