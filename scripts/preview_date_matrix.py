"""Exact before/after date-scroll pixels, compiled from beta.1 and current renderer."""
from pathlib import Path
import hashlib,json,subprocess,tempfile
from xml.sax.saxutils import escape
ROOT=Path(__file__).resolve().parents[1]
BASE='v2.0.12-beta.1'
VALUES=['Samstag 05.12.2026','sa 05.12.2026','Dienstag 29.02.2028']
def run(args):return subprocess.check_output(list(map(str,args)))
def main():
 out=ROOT/'docs/previews/2.0.12-beta.2';out.mkdir(parents=True,exist_ok=True);data={}
 with tempfile.TemporaryDirectory() as folder:
  temp=Path(folder)
  for side in ['before','after']:
   inc=temp/side;inc.mkdir()
   for name in ['text_render.h','pixel_font.h']:(inc/name).write_bytes(run(['git','-C',ROOT,'show',BASE+':include/'+name]) if side=='before' else (ROOT/'include'/name).read_bytes())
   date=',true' if side=='after' else ''
   program='#include "text_render.h"\n#include <iostream>\nint main(int argc,char**argv){if(argc!=2)return 1;const int width=textPixelWidth(argv[1],false'+date+');std::cout<<width<<"\\n";for(int x=20;x>=-width-3;--x){bool led[15][20]={};textPixels(argv[1],x,9,false,[&](int px,int py){if(px>=0&&px<20&&py>=0&&py<15)led[py][px]=true;},20'+date+');for(auto& row:led){for(bool bit:row)std::cout<<(bit?\'#\':\'.\');std::cout<<"\\n";}}}'
   (inc/'main.cpp').write_text(program);run(['g++','-std=c++17','-I',inc,inc/'main.cpp','-o',inc/'render'])
   for value in VALUES:
    lines=run([inc/'render',value]).decode().splitlines();width=int(lines[0]);frames=[lines[i:i+15] for i in range(1,len(lines),15)];assert len(frames)==width+24
    data.setdefault(value,{})[side]={'width':width,'frames':frames}
 (out/'date.json').write_text(json.dumps({'baseline':BASE,'current_render_sha256':hashlib.sha256((ROOT/'include/text_render.h').read_bytes()).hexdigest(),'frames':data},indent=2)+'\n')
 from PIL import Image,ImageDraw,ImageFont
 w,h=850,920;im=Image.new('RGB',(w,h),'#0b1020');draw=ImageDraw.Draw(im);font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',16)
 svg=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}"><rect width="100%" height="100%" fill="#0b1020"/>']
 def text(x,y,value):
  draw.text((x,y),value,font=font,fill='#edf5ff');svg.append(f'<text x="{x}" y="{y+16}" font-family="sans-serif" font-size="16" fill="#edf5ff">{escape(value)}</text>')
 text(20,10,'Datumslaufschrift · 20 × 15 LEDs · exakte native Renderdaten');text(20,40,'Vorher: Beta.1');text(440,40,'Nachher: Beta.2')
 for n,value in enumerate(VALUES):
  offset=-(value.index(' ')+1)*4
  for side,left in [('before',20),('after',440)]:
   entry=data[value][side];text(left,80+n*270,value);text(left,105+n*270,'Gesamtbreite: '+str(entry['width'])+' Pixel')
   rows=entry['frames'][20-offset]
   for y,row in enumerate(rows):
    for x,bit in enumerate(row):
     px,py=left+x*18+8,140+n*270+y*14+7;color='#36d4ff' if bit=='#' else '#202d43';draw.ellipse((px-5,py-5,px+5,py+5),fill=color);svg.append(f'<circle cx="{px}" cy="{py}" r="5" fill="{color}"/>')
 text(20,895,'Gleiche Scrollposition; schematische Farbe, keine Hardwareaufnahme.')
 im.save(out/'date.png');(out/'date.svg').write_text('\n'.join(svg+['</svg>'])+'\n');print('PASS date preview: native pixels for every scroll position, three dates and width checks')
if __name__=='__main__':main()
