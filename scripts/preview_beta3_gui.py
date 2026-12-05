"""Real Firefox navigation/screenshots and OTA restart workflow against a loopback-only fake device.
No device, broker or GitHub traffic. Gzip bytes are the actual generated firmware assets.
"""
from pathlib import Path
from http.server import ThreadingHTTPServer,BaseHTTPRequestHandler
import gzip,json,re,shutil,subprocess,tempfile,threading,time
ROOT=Path(__file__).resolve().parents[1]
VERSION='2.0.12-beta.3'

def fixtures(temp):
 cpp=temp/'colors.cpp';exe=temp/'colors'
 cpp.write_text('#include "display_colors.h"\n#include <cstdio>\nint main(){auto c=defaultDisplayColors();for(unsigned i=0;i<COLOR_REGIONS;++i)printf("%s #%06lx\\n",colorKey(i),(unsigned long)c.rgb[i].value());}')
 subprocess.run(['g++','-std=c++17','-I',str(ROOT/'include'),str(cpp),'-o',str(exe)],check=True)
 defaults=dict(line.split() for line in subprocess.check_output([str(exe)],text=True).splitlines())
 status=dict(version='2.0.12-beta.2',platform='esp8266',ip='192.0.2.1',rssi=-55,heap=29000,flash=4194304,ota=297920,timeValid=True,mode=0,effect=1,brightness=25,speed=50,duration=15,nightOn=1,nightFrom=23,nightUntil=6,nightBrightness=6,corner=0,vertical=0,zigzag=1,autoEffects=3,autoUploads=0,autoOrder=0,ledPin=12,weekdayStyle=0,secondsBar=1,showClock=1,showAnimations=1,showWeather=1,showSensors=1,mqttAvailable=True,animationUploads=True,ledPins=[dict(gpio=12,label='D6 / GPIO12')])
 sensors=[dict(topic='haus/wohnzimmer/temperatur',label='Wohnzimmer',unit='C'),dict(topic='',label='',unit=''),dict(topic='haus/schlafzimmer/feuchte',label='Schlafzimmer',unit='%'),dict(topic='',label='',unit='')]
 colors={key:'auto' for key in defaults};colors.update(sensor0='#bd93f9',humidity='#50fa7b')
 routes={'/api/session':dict(authenticated=True,token='0'*32,remainingSeconds=1800),'/api/status':status,'/api/effects':[dict(id=1,name='Matrix',legacy=False),dict(id=2,name='Regen',legacy=False)],'/api/animations':dict(ready=True,uploads=[],used=2048,total=1048576),'/api/brightness':dict(nightLedsOff=False,mqttBrightness=True,source='MQTT',percent=40,mqttValue=40,connected=True,mqttActive=True,topic='chaosuhr/vorschau/brightness/set',configError=''),'/api/colors':dict(storageReady=True,colors=colors,defaults=defaults,configError=''),'/api/mqtt':dict(enabled=True,host='broker.example.test',port=1883,user='',base='chaosuhr/vorschau',discovery=False,discoveryPrefix='homeassistant',staleSeconds=1800,storageReady=True,connected=True,weatherTopic='haus/wetter',temperatureTopic='haus/aussen/temperatur',sensors=sensors)}
 status.update(version=VERSION,bootId='0000000000000001',uptime=10000)
 return routes

def main():
 assets=(ROOT/'include/esp32_web_assets.h').read_text()
 def packed(name):return bytes(map(int,re.search(name+r'_GZ\[\] PROGMEM=\{([0-9,]+)\}',assets)[1].split(',')))
 out=ROOT/'docs/previews'/VERSION;out.mkdir(parents=True,exist_ok=True)
 results=[]
 with tempfile.TemporaryDirectory(prefix='chaosuhr-browser-') as folder:
  temp=Path(folder);routes=fixtures(temp)
  for scenario,width,height,theme in [('static',1200,1200,'dark'),('static',1200,1200,'light'),('static',390,1300,'dark'),('static',390,1300,'light'),('online',1100,1000,'dark'),('manual',390,1000,'light')]:
   done=threading.Event();state=dict(phase='old',authenticated=True,posts=0,result=None)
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
     if path=='/__config':return self.reply(200,dict(scenario=scenario,theme=theme,phase=state['phase']))
     if path=='/__test.js':return self.reply(200,(ROOT/'tests/browser_beta3_driver.js').read_bytes(),'application/javascript')
     if path=='/errors.js':return self.reply(200,packed('ERROR_JS'),'application/javascript',{'Content-Encoding':'gzip'})
     if path=='/ota.js':return self.reply(200,packed('OTA_JS'),'application/javascript',{'Content-Encoding':'gzip'})
     if path in ['/','/update']:
      # Only testing intercept: redirect public-channel requests to local fixtures; no remote I/O.
      inject="<script>const realFetch=fetch;globalThis.fetch=(u,o)=>realFetch(typeof u==='string'&&u.startsWith('https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/')?'/__channel/'+u.split('/').pop():u,o);globalThis.confirm=()=>true;</script>"
      page=gzip.decompress(packed('INDEX_HTML')).decode().replace('<head>','<head>'+inject,1).replace('</body>','<img hidden src="/__hold"><script src="/__test.js"></script></body>')
      return self.reply(200,gzip.compress(page.encode(),mtime=0),'text/html',{'Content-Encoding':'gzip'})
     if path.startswith('/__channel/'):
      if path.endswith('.json'):
       version='2.0.11' if 'stable' in path else VERSION
       return self.reply(200,dict(format='chaosuhr-update',schema=1,version=version,prerelease=version==VERSION,board='d1_mini',chip='esp8266',flash_bytes=4194304,led_gpio=12,binary='chaosuhr-'+version+'-esp8266.bin',bytes=6000,sha256='a'*64))
      data=bytes([233])+b'0'*5999;self.send_response(200);self.send_header('Content-Length',str(len(data)));self.end_headers()
      for start in range(0,len(data),1000):self.wfile.write(data[start:start+1000]);self.wfile.flush();time.sleep(.03)
      return
     if state['phase']=='restarting' and path.startswith('/api/'):
      if time.monotonic()<state['ready']:return self.reply(503,dict(code='SYS-001'))
      state['phase']='rebooted';state['authenticated']=False
     if path=='/api/login':return self.reply(200,dict(token='1'*32))
     if path.startswith('/api/') and not state['authenticated']:return self.reply(401,dict(code='AUTH-021'))
     data=routes.get(path)
     if path=='/api/status':data={**data,'version':VERSION if state['phase']=='rebooted' else '2.0.12-beta.2','bootId':'0000000000000002' if state['phase']=='rebooted' else '0000000000000001'}
     return self.reply(200 if data is not None else 404,data or dict(code='HTTP-015'))
    def do_POST(self):
     body=self.rfile.read(int(self.headers.get('Content-Length',0)))
     if self.path=='/__done':
      state['result']=json.loads(body);done.set();return self.reply(200,{})
     if self.path=='/api/login':
      state['authenticated']=True;return self.reply(200,routes['/api/session'],headers={'Set-Cookie':'ChaosUhrSID=fixture; Path=/; HttpOnly; SameSite=Strict'})
     if self.path=='/api/session/activity':return self.reply(200,routes['/api/session'])
     if self.path=='/update':
      state['posts']+=1
      if self.headers.get('X-CSRF-Token')!='0'*32 or b'name="firmware"' not in body:return self.reply(403,dict(code='AUTH-003'))
      if scenario=='online' and self.headers.get('X-Firmware-SHA256')!='a'*64:return self.reply(400,dict(code='OTA-003'))
      state['phase']='restarting';state['ready']=time.monotonic()+2;return self.reply(200,dict(ok=True,restarting=True))
     return self.reply(403,dict(code='AUTH-010'))
   server=ThreadingHTTPServer(('127.0.0.1',0),Handler);threading.Thread(target=server.serve_forever,daemon=True).start()
   name=('desktop' if width>=900 else 'mobile')+'-'+theme if scenario=='static' else 'ota-'+scenario
   profile=temp/name;profile.mkdir();(profile/'user.js').write_text('user_pref("browser.shell.checkDefaultBrowser",false);\nuser_pref("network.captive-portal-service.enabled",false);\nuser_pref("network.connectivity-service.enabled",false);\nuser_pref("datareporting.healthreport.uploadEnabled",false);\nuser_pref("toolkit.telemetry.enabled",false);\nuser_pref("app.update.enabled",false);\n')
   try:
    command=[shutil.which('firefox'),'--width',str(width),'--height',str(height),'--headless','--no-remote','--profile',str(profile),'--window-size',str(width)+','+str(height)]
    url='http://127.0.0.1:'+str(server.server_port)+'/'
    if scenario=='static':subprocess.run(command+['--screenshot',str(out/('gui-'+name+'.png')),url],check=True,capture_output=True,timeout=55)
    else:
     process=subprocess.Popen(command+[url],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
     try:assert done.wait(45),dict(phase=state['phase'],posts=state['posts'],reason='No browser completion')
     finally:
      process.terminate()
      try:process.wait(timeout=5)
      except subprocess.TimeoutExpired:process.kill();process.wait()
    assert state['result'] and state['result']['ok'],state['result']
    assert state['posts']==(0 if scenario=='static' else 1),state
    results.append(dict(scenario=scenario,name=name,posts=state['posts'],**state['result']))
   finally:done.set();server.shutdown();server.server_close()
  (ROOT/'.pio/browser-beta3-results.json').write_text(json.dumps(results,indent=2)+'\n')
 print('PASS actual Firefox: four desktop/mobile light/dark screenshots, DOM navigation/drafts; online/manual OTA with native streaming/XHR, reboot, relogin, version verification and automatic fresh overview (loopback mocks only)')
if __name__=='__main__':main()
