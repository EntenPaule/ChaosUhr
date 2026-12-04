#include "text_render.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <set>
#include <utility>
#include <string>
static std::set<std::pair<int,int>> legacy(const char* text){
 std::set<std::pair<int,int>> out;int x=0;
 for(;*text;++text,x+=4)for(int row=0;row<5;++row)for(int col=0;col<3;++col)if(fontRow(*text,row)&(1<<(2-col)))out.emplace(x+col,row);
 return out;
}
int main(){
 for(const char* text:{"-5.2","23.5","0.1","-0.1C","45.5%"}){
  assert(compactDecimalText(text));const auto* dot=strchr(text,'.');int index=static_cast<int>(dot-text),position=4*index;
  std::set<std::pair<int,int>> points;textPixels(text,0,0,true,[&](int x,int y){points.emplace(x,y);});
  assert(points.count({position,4}));assert(!points.count({position-1,4}));assert(!points.count({position+1,4}));
  assert(points.count({position-2,4})); // exactly one blank LED before decimal point
  assert(textPixelWidth(text,true)==static_cast<int>(strlen(text)*4-3+(strchr(text,'%')?2:0)));
 }
 for(const char* text:{"Montag 04.12.2026","192.168.4.1","Raum 2.3","1.2.3","-5","Wetter","12:34"}){
  assert(!compactDecimalText(text));std::set<std::pair<int,int>> points;
  textPixels(text,0,0,true,[&](int x,int y){points.emplace(x,y);});assert(points==legacy(text));
  assert(textPixelWidth(text,true)==static_cast<int>(strlen(text)*4-1));
 }
 for(const char* text:{".5","5.","","+","-.","1.2V2"})assert(!compactDecimalText(text));
 assert(!compactDecimalText(nullptr));assert(textPixelWidth(nullptr,true)==0);
 for(const char* text:{"-5.2","23.5","23.5C"}){
  const int width=textPixelWidth(text,true),start=(20-width)/2;assert(start>=0);
  textPixels(text,start,9,true,[&](int x,int y){assert(x>=0&&x<20&&y>=0&&y<15);});
 }
 const char* values[]={"0%","5%","45%","100%","45.5%"};const int widths[]={9,9,13,17,19};
 for(unsigned i=0;i<5;++i){
  const int width=textPixelWidth(values[i],true);assert(width==widths[i]);const int start=(20-width)/2;
  textPixels(values[i],start,9,true,[&](int x,int y){assert(x>=0&&x<20&&y>=0&&y<15);});
 }
 for(int row=0;row<5;++row)assert(textGlyphRow('%',row,false)&(1<<row));
 assert(textGlyphRow('%',0,false)==25&&textGlyphRow('%',1,false)==26);
 assert(textGlyphRow('%',3,false)==11&&textGlyphRow('%',4,false)==19);
 // Scrolling only clips the viewport: it never discards any visible pixels.
 for(const char* text:{"-100%","1234.5%"})for(int start=20;start>=-textPixelWidth(text,true);--start){
  std::set<std::pair<int,int>> full,clipped;
  textPixels(text,start,9,true,[&](int x,int y){if(x>=0&&x<20&&y>=0&&y<15)full.emplace(x,y);});
  textPixels(text,start,9,true,[&](int x,int y){if(x>=0&&x<20&&y>=0&&y<15)clipped.emplace(x,y);},20);
  assert(full==clipped);
 }
 // An ordinary/date render never gets numeric kerning.
 std::set<std::pair<int,int>> ordinary;textPixels("23.5",0,0,false,[&](int x,int y){ordinary.emplace(x,y);});assert(ordinary==legacy("23.5"));
 puts("PASS decimal/percent rendering: one-LED gap, matching widths/centering, negatives/units, exact legacy dates/IPs/labels and no clipping");
}
