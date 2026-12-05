"""Firefox screenshots of the actual compressed GUI with entirely mocked HTTP.
Temporary clean offline profiles; never contact a device or external service.
"""
from pathlib import Path
import gzip,json,re,shutil,subprocess,tempfile
ROOT=Path(__file__).resolve().parents[1]

def main():
 out=ROOT/'docs/previews/2.0.12-beta.2';out.mkdir(parents=True,exist_ok=True)
 assets=(ROOT/'include/esp32_web_assets.h').read_text()
 def asset(name):
  match=re.search(name+r'_GZ\[\] PROGMEM=\{([0-9,]+)\}',assets);assert match
  return gzip.decompress(bytes(map(int,match[1].split(',')))).decode()
 with tempfile.TemporaryDirectory(prefix='chaosuhr-gui-') as folder:
  temp=Path(folder)
  cpp=temp/'colors.cpp';exe=temp/'colors'
  cpp.write_text('#include "display_colors.h"\n#include <cstdio>\nint main(){auto c=defaultDisplayColors();for(unsigned i=0;i<COLOR_REGIONS;++i)printf("%s #%06lx\\n",colorKey(i),(unsigned long)c.rgb[i].value());}')
  subprocess.run(['g++','-std=c++17','-I',str(ROOT/'include'),str(cpp),'-o',str(exe)],check=True)
  defaults=dict(line.split() for line in subprocess.check_output([str(exe)],text=True).splitlines())
  status=dict(version='2.0.12-beta.2',platform='esp8266',ip='192.0.2.1',rssi=-55,heap=29000,flash=4194304,ota=297920,timeValid=True,mode=0,effect=1,brightness=25,speed=50,duration=15,nightOn=1,nightFrom=23,nightUntil=6,nightBrightness=6,corner=0,vertical=0,zigzag=1,autoEffects=3,autoUploads=0,autoOrder=0,ledPin=12,weekdayStyle=0,secondsBar=1,showClock=1,showAnimations=1,showWeather=1,showSensors=1,mqttAvailable=True,animationUploads=True,ledPins=[dict(gpio=12,label='D6 / GPIO12')])
  sensors=[dict(topic='haus/wohnzimmer/temperatur',label='Wohnzimmer',unit='C'),dict(topic='',label='',unit=''),dict(topic='haus/schlafzimmer/feuchte',label='Schlafzimmer',unit='%'),dict(topic='',label='',unit='')]
  colors={key:'auto' for key in defaults};colors.update(sensor0='#bd93f9',humidity='#50fa7b')
  routes={'/api/session':dict(authenticated=True,token='0'*32,remainingSeconds=1800),'/api/status':status,'/api/effects':[dict(id=1,name='Matrix',legacy=False),dict(id=2,name='Regen',legacy=False)],'/api/animations':dict(ready=True,uploads=[],used=2048,total=1048576),'/api/brightness':dict(nightLedsOff=False,mqttBrightness=True,source='MQTT',percent=40,mqttValue=40,connected=True,mqttActive=True,topic='chaosuhr/vorschau/brightness/set',configError=''),'/api/colors':dict(storageReady=True,colors=colors,defaults=defaults,configError=''),'/api/mqtt':dict(enabled=True,host='broker.example.test',port=1883,user='',base='chaosuhr/vorschau',discovery=False,discoveryPrefix='homeassistant',staleSeconds=1800,storageReady=True,connected=True,weatherTopic='haus/wetter',temperatureTopic='haus/aussen/temperatur',sensors=sensors)}
  mocked='<script>const fixtures='+json.dumps(routes,ensure_ascii=False)+';globalThis.fetch=async (url,options={})=>{const status=options.method===\'POST\'?403:fixtures[url]?200:404,body=status===403?{code:\'AUTH-010\'}:fixtures[url]||{code:\'HTTP-015\'};return {ok:status===200,status,json:async()=>body,text:async()=>JSON.stringify(body),headers:{get:()=>\'application/json\'}}};</script>'
  html=asset('INDEX_HTML').replace('<head>','<head>'+mocked,1)
  html=html.replace('<body>','<body><p style=\"color:#50fa7b\">GUI-VORSCHAU · simulierte Daten · kein Gerät · HTTP vollständig lokal nachgebildet</p>',1)
  html=re.sub(r'src="/errors.js\?v=[^"]+"','src="errors.js"',html)
  html=html.replace('chaosSessionStart(load);',"chaosSessionStart(async()=>{await load();for(const box of document.querySelectorAll('article'))if(!['brightnessPanel','colorPanel','mqttPanel'].includes(box.id))box.hidden=true;const ok=getComputedStyle(document.getElementById('initializeAnimations')).display==='none'&&document.getElementById('mqSensorGroup3').hidden&&!document.getElementById('mqSensorGroup2').hidden&&document.getElementById('mqttBrightness').checked&&!document.getElementById('saveBrightnessButton').disabled&&document.getElementById('brightnessNumber').value==='25'&&document.documentElement.scrollWidth<=innerWidth;dump(ok?'PASS GUI preview initialized\\n':'FAIL GUI preview initialization\\n')});")
  (temp/'index.html').write_text(html);(temp/'errors.js').write_text(asset('ERROR_JS'))
  firefox=shutil.which('firefox');assert firefox,'Firefox required for actual screenshots'
  for name,width,height in [('desktop',1100,4600),('mobile',390,6800)]:
   profile=temp/('profile-'+name);profile.mkdir()
   (profile/'user.js').write_text('user_pref("browser.dom.window.dump.enabled",true);\nuser_pref("browser.offline",true);\nuser_pref("network.captive-portal-service.enabled",false);\nuser_pref("network.connectivity-service.enabled",false);\nuser_pref("datareporting.healthreport.uploadEnabled",false);\nuser_pref("toolkit.telemetry.enabled",false);\nuser_pref("app.update.enabled",false);\n')
   target=out/('gui-'+name+'.png')
   result=subprocess.run([firefox,'--headless','--no-remote','--profile',str(profile),'--screenshot',str(target),'--window-size',str(width)+','+str(height),(temp/'index.html').as_uri()],check=True,timeout=60,capture_output=True,text=True)
   assert 'PASS GUI preview initialized' in result.stdout,'Browser preview failed initialization or layout check'
   assert target.exists() and target.stat().st_size>10000,'Screenshot missing/empty'
 print('PASS actual Firefox desktop/mobile screenshots: compiled GUI, native default colors, simulated data, offline clean profiles and mocked HTTP only')
if __name__=='__main__':main()
