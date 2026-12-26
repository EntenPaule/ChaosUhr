"""Real Firefox against loopback-only matrix fixtures. No device or external traffic."""
from pathlib import Path
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
import gzip,importlib.util,json,re,subprocess,tempfile,threading,time,shutil
ROOT=Path(__file__).resolve().parents[1]
VERSION='2.1.0-beta.2'
def main():
 spec=importlib.util.spec_from_file_location('fixtures',ROOT/'scripts/preview_beta3_gui.py');fixtures=importlib.util.module_from_spec(spec);spec.loader.exec_module(fixtures)
 assets=(ROOT/'include/esp32_web_assets.h').read_text()
 def packed(name):return bytes(map(int,re.search(name+r'_GZ\[\] PROGMEM=\{([0-9,]+)\}',assets)[1].split(',')))
 out=ROOT/'docs/previews'/VERSION;out.mkdir(parents=True,exist_ok=True);results=[]
 with tempfile.TemporaryDirectory(prefix='chaosuhr-matrix-browser-') as folder:
  temp=Path(folder);routes=fixtures.fixtures(temp);routes['/api/status'].update(platform='esp32',version=VERSION,ledPin=32,matrixConfigurable=True,matrixWidth=20,matrixHeight=15,ledPins=[dict(gpio=32,label='GPIO32')])
  default=dict(width=20,height=15,panelWidth=20,panelHeight=15,tileCorner=0,tileVertical=0,tileZigzag=0,alternateRotate=0,scale=0,rotations='0')
  for scenario,width,height,theme in [('static',1200,1350,'dark'),('static',390,1550,'light'),('restart',1000,900,'dark')]:
   done=threading.Event();state=dict(phase='old',authenticated=True,posts=0,result=None,geometry=default.copy())
   class Handler(BaseHTTPRequestHandler):
    def log_message(self,*args):pass
    def reply(self,code,body,kind='application/json',headers=None):
     data=body if isinstance(body,bytes) else json.dumps(body).encode();self.send_response(code);self.send_header('Content-Type',kind);self.send_header('Content-Length',str(len(data)));self.send_header('Cache-Control','no-store')
     for k,v in (headers or {}).items():self.send_header(k,v)
     self.end_headers()
     try:self.wfile.write(data)
     except (BrokenPipeError,ConnectionResetError):pass
    def do_GET(self):
     path=self.path.split('?')[0]
     if path=='/__hold':done.wait(40);return self.reply(200,b'x','image/png')
     if path=='/__config':return self.reply(200,dict(scenario=scenario,theme=theme,phase=state['phase'],authenticated=state['authenticated']))
     if path=='/__test.js':return self.reply(200,(ROOT/'tests/browser_matrix_driver.js').read_bytes(),'application/javascript')
     for route,name in [('/errors.js','ERROR_JS'),('/ota.js','OTA_JS'),('/matrix.js','MATRIX_JS')]:
      if path==route:return self.reply(200,packed(name),'application/javascript',{'Content-Encoding':'gzip'})
     if path=='/':
      page=gzip.decompress(packed('INDEX_HTML')).decode().replace('<head>','<head><script>globalThis.confirm=()=>true;</script>',1).replace('</body>','<img hidden src="/__hold"><script src="/__test.js"></script></body>')
      return self.reply(200,gzip.compress(page.encode(),mtime=0),'text/html',{'Content-Encoding':'gzip'})
     if state['phase']=='restarting' and path.startswith('/api/'):
      if time.monotonic()<state['ready']:return self.reply(503,dict(code='SYS-001'))
      state['phase']='rebooted';state['authenticated']=False
     if path=='/api/login':return self.reply(200,dict(token='1'*32))
     if path.startswith('/api/') and not state['authenticated']:return self.reply(401,dict(code='AUTH-021'))
     if path=='/api/matrix':return self.reply(200,dict(storageReady=True,maxPixels=512,geometry=state['geometry'],configError=''))
     data=routes.get(path)
     if path=='/api/status':data={**data,'matrixWidth':state['geometry']['width'],'matrixHeight':state['geometry']['height']}
     return self.reply(200 if data is not None else 404,data or dict(code='HTTP-015'))
    def do_POST(self):
     body=self.rfile.read(int(self.headers.get('Content-Length',0)))
     if self.path=='/__done':state['result']=json.loads(body);done.set();return self.reply(200,{})
     if self.path=='/api/login':state['authenticated']=True;return self.reply(200,routes['/api/session'])
     if self.path=='/api/session/activity':return self.reply(200,routes['/api/session'])
     if self.path=='/api/matrix':
      from urllib.parse import parse_qs
      if self.headers.get('X-CSRF-Token')!='0'*32:return self.reply(403,dict(code='AUTH-003'))
      fields=parse_qs(body.decode());assert len(fields)==10;state['geometry']={k:(v[0] if k=='rotations' else int(v[0])) for k,v in fields.items()};state['posts']+=1;state['phase']='restarting';state['ready']=time.monotonic()+2;return self.reply(200,dict(ok=True,restarting=True))
     return self.reply(403,dict(code='AUTH-010'))
   server=ThreadingHTTPServer(('127.0.0.1',0),Handler);threading.Thread(target=server.serve_forever,daemon=True).start();name=scenario+'-'+str(width);profile=temp/name;profile.mkdir()
   (profile/'user.js').write_text('user_pref("network.captive-portal-service.enabled",false);\nuser_pref("network.connectivity-service.enabled",false);\nuser_pref("datareporting.healthreport.uploadEnabled",false);\nuser_pref("toolkit.telemetry.enabled",false);\n')
   command=[shutil.which('firefox'),'--headless','--no-remote','--profile',str(profile),'--width',str(width),'--height',str(height)];url='http://127.0.0.1:'+str(server.server_port)+'/'
   try:
    if scenario=='static':subprocess.run(command+['--window-size',str(width)+','+str(height),'--screenshot',str(out/('matrix-'+name+'.png')),url],check=True,capture_output=True,timeout=55)
    else:
     process=subprocess.Popen(command+[url],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
     try:assert done.wait(45),'No browser completion'
     finally:process.terminate();process.wait(timeout=5)
    assert state['result'] and state['result']['ok'],state['result'];assert state['posts']==(1 if scenario=='restart' else 0);results.append(dict(scenario=scenario,posts=state['posts'],**state['result']))
   finally:done.set();server.shutdown();server.server_close()
  (ROOT/'.pio/browser-matrix.json').write_text(json.dumps(results,indent=2)+'\n')
 print('PASS actual Firefox matrix: desktop/mobile native LED canvas/presets/navigation/strict sizes; save/reboot/relogin and restored geometry; loopback mocks only')
if __name__=='__main__':main()
