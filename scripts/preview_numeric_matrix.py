"""Generate exact before/after 20x15 numeric LED previews from compiled render code."""
from pathlib import Path
import argparse,hashlib,json,subprocess,tempfile
from xml.sax.saxutils import escape

VALUES=['-5.2','23.5','0%','5%','45%','100%','45.5%']
def run(args):return subprocess.check_output(list(map(str,args)))
def main():
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--output',type=Path,required=True);args=parser.parse_args()
 root=Path(__file__).resolve().parents[1];base='7c191dc08e2e8150c347f3540683d914a2403b71'
 oldfont=run(['git','-C',root,'show',base+':include/pixel_font.h']);oldmain=run(['git','-C',root,'show',base+':src/main.cpp']).decode()
 olddraw=oldmain[oldmain.index('static void drawGlyph('):oldmain.index('static void drawClock()')]
 common='''#include <iostream>
#include <cstring>
static constexpr int W=20,H=15;
struct CRGB{};static bool leds[H][W]={};
static void pixel(int x,int y,const CRGB&){if(x>=0&&x<W&&y>=0&&y<H)leds[y][x]=true;}
'''
 finish='''for(int y=0;y<H;++y){for(int x=0;x<W;++x)std::cout<<(leds[y][x]?'#':'.');std::cout<<'\\n';}return 0;}'''
 with tempfile.TemporaryDirectory() as temp:
  temp=Path(temp);(temp/'pixel_font.h').write_bytes(oldfont)
  (temp/'before.cpp').write_text('#include "pixel_font.h"\n'+common+olddraw+'\nint main(int argc,char**argv){if(argc!=2)return 1;int width=std::strlen(argv[1])*4-1;drawText(argv[1],(W-width)/2,5,CRGB{});'+finish)
  (temp/'after.cpp').write_text('#include "text_render.h"\n'+common+'\nint main(int argc,char**argv){if(argc!=2)return 1;int width=textPixelWidth(argv[1],true);textPixels(argv[1],(W-width)/2,5,true,[](int x,int y){pixel(x,y,CRGB{});});'+finish)
  for name in ['before','after']:run(['g++','-std=c++17','-I',root/'include',temp/(name+'.cpp'),'-o',temp/name])
  frames={value:{name:run([temp/name,value]).decode().splitlines() for name in ['before','after']} for value in VALUES}
 for sides in frames.values():
  for rows in sides.values():assert len(rows)==15 and all(len(row)==20 for row in rows)
 args.output.mkdir(parents=True,exist_ok=True)
 (args.output/'matrix.json').write_text(json.dumps({'baseline_commit':base,'baseline_font_sha256':hashlib.sha256(oldfont).hexdigest(),'current_render_sha256':hashlib.sha256((root/'include/text_render.h').read_bytes()).hexdigest(),'frames':frames},indent=2)+'\n')
 width,height=850,90+len(VALUES)*270
 svg=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">',f'<rect width="{width}" height="{height}" fill="#0b1020"/>','<g fill="#edf5ff" font-family="sans-serif">','<text x="25" y="28" font-size="20">ChaosUhr · 20 × 15 LEDs · exakte native Renderdaten</text>','<text x="25" y="58" font-size="16">Vorher: 2.0.11</text><text x="435" y="58" font-size="16">Nachher: 2.0.12-beta.1</text>']
 from PIL import Image,ImageDraw,ImageFont
 image=Image.new('RGB',(width,height),'#0b1020');draw=ImageDraw.Draw(image)
 font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',16)
 draw.text((25,10),'ChaosUhr · 20 × 15 LEDs · exakte native Renderdaten',font=font,fill='#edf5ff')
 draw.text((25,40),'Vorher: 2.0.11',font=font,fill='#edf5ff');draw.text((435,40),'Nachher: 2.0.12-beta.1',font=font,fill='#edf5ff')
 for index,value in enumerate(VALUES):
  y=80+index*270
  for side,x in [('before',25),('after',435)]:
   svg.append(f'<text x="{x}" y="{y+15}" font-size="16">{escape(value)}</text>');draw.text((x,y),value,font=font,fill='#edf5ff')
   for row,line in enumerate(frames[value][side]):
    for col,lit in enumerate(line):
     px,py=x+col*18+8,y+30+row*14+7;color='#36d4ff' if lit=='#' else '#202d43'
     svg.append(f'<circle cx="{px}" cy="{py}" r="5" fill="{color}"/>');draw.ellipse((px-5,py-5,px+5,py+5),fill=color)
 svg.append(f'<text x="25" y="{height-10}" font-size="12">Schematische Farbe; Pixelpositionen aus nativem Code, keine Hardwareaufnahme.</text>');draw.text((25,height-25),'Schematische Farbe; Pixelpositionen aus nativem Code, keine Hardwareaufnahme.',font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',12),fill='#abb9d0')
 svg+=['</g></svg>'];(args.output/'matrix.svg').write_text('\n'.join(svg)+'\n');image.save(args.output/'matrix.png')
 print('PASS matrix previews: compiled legacy/current code, seven values, exact 20x15 pixels in JSON/SVG/PNG')
if __name__=='__main__':main()
