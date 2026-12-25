#include "matrix_geometry.h"
#include <array>
#include <vector>
#include <cassert>
#include <cstdio>
int main(){
 auto wiring=defaultSettings();MatrixGeometry original;assert(validMatrixGeometry(original));
 std::array<uint32_t,300> source;for(unsigned i=0;i<source.size();++i)source[i]=i+1;
 std::array<uint32_t,514> output;size_t checked=0;
 for(uint8_t corner=0;corner<4;++corner)for(uint8_t vertical=0;vertical<2;++vertical)for(uint8_t zigzag=0;zigzag<2;++zigzag){
  wiring.corner=corner;wiring.vertical=vertical;wiring.zigzag=zigzag;output.fill(0xdeadbeef);
  projectMatrix(source.data(),output.data()+1,original,wiring);for(unsigned i=0;i<300;++i)assert(source[i]==output[i+1]);assert(output[0]==0xdeadbeef&&output[301]==0xdeadbeef);
 }
 for(auto g:std::vector<MatrixGeometry>{{32,16,16,16},{32,16,32,8},{16,32,16,16},{24,16,8,8},{16,16,16,16}}){
  for(uint8_t corner=0;corner<4;++corner)for(uint8_t vertical=0;vertical<2;++vertical)for(uint8_t zigzag=0;zigzag<2;++zigzag)
  for(uint8_t tc=0;tc<4;++tc)for(uint8_t tv=0;tv<2;++tv)for(uint8_t tz=0;tz<2;++tz)for(uint8_t rotate=0;rotate<2;++rotate)for(uint8_t scale=0;scale<2;++scale){
   wiring.corner=corner;wiring.vertical=vertical;wiring.zigzag=zigzag;g.tileCorner=tc;g.tileVertical=tv;g.tileZigzag=tz;g.alternateRotate=rotate;g.scale=scale;assert(validMatrixGeometry(g));
   std::vector<bool> used(g.width*g.height);for(uint8_t y=0;y<g.height;++y)for(uint8_t x=0;x<g.width;++x){const auto i=physicalMatrixIndex(x,y,g,wiring);assert(i<used.size()&&!used[i]);used[i]=true;}
   output.fill(0xdeadbeef);projectMatrix(source.data(),output.data()+1,g,wiring);assert(output[0]==0xdeadbeef&&output[1+used.size()]==0xdeadbeef);
   for(size_t i=0;i<used.size();++i)assert(output[i+1]<=300);
   ++checked;
  }
 }
 // Verify actual module boundaries, rather than only testing uniqueness.
 MatrixGeometry two{32,16,16,16};wiring.corner=0;wiring.vertical=0;wiring.zigzag=1;
 assert(physicalMatrixIndex(0,0,two,wiring)==0&&physicalMatrixIndex(16,0,two,wiring)==256);
 assert(physicalMatrixIndex(15,1,two,wiring)==16&&physicalMatrixIndex(31,1,two,wiring)==272);
 const auto fit=matrixViewport(MatrixGeometry{32,16,16,16,0,0,0,0,1});assert(fit.x==5&&fit.y==0&&fit.width==21&&fit.height==16);
 for(auto bad:std::vector<MatrixGeometry>{{32,32,16,16},{0,16,16,16},{33,8,33,8},{32,16,0,16},{32,16,15,16},{32,16,16,16,4},{32,16,16,16,0,2},{32,16,16,16,0,0,0,0,2}})assert(!validMatrixGeometry(bad));
 printf("PASS matrix geometry: %zu layouts/projections, tiled 16x16 and 32x8/portrait, every wiring/order/rotation/scale, no gaps/overlap/OOB and byte-identical old 20x15\n",checked);
}
