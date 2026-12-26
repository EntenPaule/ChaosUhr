#pragma once
#include "display_logic.h"
// Physical ESP32 output only. Existing 20x15 rendering/animations stay unchanged.
static constexpr uint16_t MATRIX_MAX_PIXELS=512;
struct MatrixGeometry {
 uint8_t width=20,height=15,panelWidth=20,panelHeight=15;
 uint8_t tileCorner=0,tileVertical=0,tileZigzag=0,alternateRotate=0,scale=0;
 // Two bits per chain module, including the smallest legal 1x1 modules.
 uint8_t rotations[128]={};
 uint8_t rotation(uint16_t tile)const{return (rotations[tile/4]>>((tile%4)*2))&3;}
 void setRotation(uint16_t tile,uint8_t turn){const uint8_t shift=(tile%4)*2;rotations[tile/4]=(rotations[tile/4]&~(3u<<shift))|(turn<<shift);}
};
static_assert(sizeof(MatrixGeometry)==137,"Explicit small configuration, no EEPROM layout changes");
inline bool validMatrixGeometry(const MatrixGeometry& g){
 if(!(g.width>=8&&g.width<=32&&g.height>=8&&g.height<=32&&uint16_t(g.width)*g.height<=MATRIX_MAX_PIXELS&&
  g.panelWidth&&g.panelHeight&&g.panelWidth<=g.width&&g.panelHeight<=g.height&&
  !(g.width%g.panelWidth)&&!(g.height%g.panelHeight)&&g.tileCorner<=3&&g.tileVertical<=1&&g.tileZigzag<=1&&g.alternateRotate<=1&&g.scale<=1))return false;
 const uint16_t count=uint16_t(g.width/g.panelWidth)*(g.height/g.panelHeight);
 for(uint16_t i=count;i<MATRIX_MAX_PIXELS;++i)if(g.rotation(i))return false;
 return true;
}
inline uint16_t rectangleIndex(uint8_t x,uint8_t y,uint8_t width,uint8_t height,uint8_t corner,bool vertical,bool zigzag){
 if(corner&1)x=width-1-x;
 if(corner&2)y=height-1-y;
 if(!vertical){if(zigzag&&(y&1))x=width-1-x;return uint16_t(y)*width+x;}
 if(zigzag&&(x&1))y=height-1-y;
 return uint16_t(x)*height+y;
}
// Caller validates the configuration once, rather than doing division checks per LED.
inline uint16_t physicalMatrixIndex(uint8_t x,uint8_t y,const MatrixGeometry& g,const Settings& wiring){
 const uint16_t tile=rectangleIndex(x/g.panelWidth,y/g.panelHeight,g.width/g.panelWidth,g.height/g.panelHeight,g.tileCorner,g.tileVertical,g.tileZigzag);
 uint8_t px=x%g.panelWidth,py=y%g.panelHeight;
 // Inverse mapping: selected clockwise image rotation as viewed from the front.
 const uint8_t turn=(g.rotation(tile)+(g.alternateRotate&&(tile&1)?2:0))&3;
 uint8_t w=g.panelWidth,h=g.panelHeight;
 if(turn==1){const uint8_t old=px;px=py;py=w-1-old;const uint8_t swap=w;w=h;h=swap;}
 else if(turn==2){px=w-1-px;py=h-1-py;}
 else if(turn==3){const uint8_t old=px;px=h-1-py;py=old;const uint8_t swap=w;w=h;h=swap;}
 return tile*uint16_t(g.panelWidth)*g.panelHeight+rectangleIndex(px,py,w,h,wiring.corner,wiring.vertical,wiring.zigzag);
}
struct MatrixViewport {uint8_t x,y,width,height;};
inline MatrixViewport matrixViewport(const MatrixGeometry& g){
 uint8_t w=g.width,h=g.height;
 if(g.scale){
  if(uint16_t(w)*MATRIX_HEIGHT<=uint16_t(h)*MATRIX_WIDTH)h=uint16_t(w)*MATRIX_HEIGHT/MATRIX_WIDTH;
  else w=uint16_t(h)*MATRIX_WIDTH/MATRIX_HEIGHT;
 }
 return {uint8_t((g.width-w)/2),uint8_t((g.height-h)/2),w,h};
}
// Source pixels are in the old configured physical order. Recover logical x/y
// before remapping; default 20x15 is byte-identical for all wiring combinations.
template<class Pixel>void projectMatrix(const Pixel* source,Pixel* output,const MatrixGeometry& g,const Settings& wiring){
 const auto view=matrixViewport(g);
 for(uint8_t y=0;y<g.height;++y)for(uint8_t x=0;x<g.width;++x){
  Pixel color{};
  if(x>=view.x&&x<view.x+view.width&&y>=view.y&&y<view.y+view.height){
   const uint8_t sx=uint16_t(x-view.x)*MATRIX_WIDTH/view.width,sy=uint16_t(y-view.y)*MATRIX_HEIGHT/view.height;
   color=source[matrixIndex(sx,sy,wiring)];
  }
  output[physicalMatrixIndex(x,y,g,wiring)]=color;
 }
}
