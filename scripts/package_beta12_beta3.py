"""Offline beta.3 package from verified local builds. Never upload or publish."""
from pathlib import Path
import hashlib,importlib.util,json,re,subprocess,zipfile
from release_safety import ReleaseSafety
from public_sources import collect_public_sources
ROOT=Path(__file__).resolve().parents[1];VERSION='2.0.12-beta.3'
def sha(data):return hashlib.sha256(data).hexdigest()
def run(args):return subprocess.check_output(list(map(str,args)),text=True,stderr=subprocess.STDOUT)
def package_doc(name):
 text=(ROOT/'docs'/name).read_text()
 replacements={'previews/'+VERSION+'/gui-'+side+'-'+theme+'.png':'GUI_'+side.upper()+'_'+theme.upper()+'_'+VERSION+'.png' for side in ['desktop','mobile'] for theme in ['dark','light']}
 replacements.update({'ENTWICKLUNG_2_0_12_BETA_3.md':'ANLEITUNG_'+VERSION+'.md','ROADMAP_2_0_12.md':'ROADMAP_'+VERSION+'.md','RELEASE_v2.0.12-beta.3.md':'RELEASE_NOTES_'+VERSION+'.md','FREIGABEVORLAGE_2_0_12_BETA_3.md':'FREIGABE_'+VERSION+'.md'})
 for n in [1,2]:replacements['ENTWICKLUNG_2_0_12_BETA_'+str(n)+'.md']='https://github.com/EntenPaule/ChaosUhr/blob/v2.0.12-beta.'+str(n)+'/docs/ENTWICKLUNG_2_0_12_BETA_'+str(n)+'.md'
 for old,new in replacements.items():text=text.replace(old,new)
 return text.encode()
def main():
 out=ROOT/'dist'/VERSION
 assert not out.exists(),'Never overwrite distributed prerelease artifacts'
 assert '#define CHAOSUHR_VERSION "'+VERSION+'"' in (ROOT/'include/firmware_version.h').read_text()
 commit=run(['git','-C',ROOT,'rev-parse','HEAD']).strip()
 source=collect_public_sources(ROOT,'d1_mini_public')
 workspace=ROOT.parent.parent if ROOT.parent.name=='.pio' else ROOT
 scanners=[ReleaseSafety(ROOT),ReleaseSafety(workspace)]
 def check(data,label):
  for safety in scanners:safety.check(data,label)
 for name,data in source.items():
  check(data,name)
  assert subprocess.check_output(['git','-C',str(ROOT),'show',commit+':'+name])==data,'Uncommitted public source: '+name
 tests=(ROOT/'.pio/tests-beta3-release-candidate.log').read_text()
 assert 'Traceback' not in tests and 'PASS credentials:' in tests and 'PASS MQTT brightness:' in tests
 assert 'PASS actual brightness HTTP API:' in tests and 'PASS brightness GUI:' in tests
 assert 'PASS central diagnostics:' in tests and 'PASS session GUI:' in tests
 assert 'PASS settings sections:' in tests
 assert 'PASS actual Wemos gesture adapter:' in tests and 'PASS actual ESP32 gesture adapter:' in tests
 assert 'PASS decimal/percent rendering:' in tests
 for marker in ['PASS date rendering:','PASS actual color API:','PASS colors:','PASS color GUI:','PASS numeric brightness GUI:','PASS brightness numbers:','PASS dynamic MQTT slots:']:assert marker in tests
 assert sum(line.startswith('PASS') for line in tests.splitlines())==84
 assert 'PASS GUI navigation:' in tests and 'PASS update workflow:' in tests
 browser=json.loads((ROOT/'.pio/browser-beta3-results.json').read_text());assert len(browser)==6 and all(item['ok'] for item in browser)
 log=(ROOT/'.pio/build-beta3-release-candidate.log').read_text()
 assert '[FAILED]' not in log and 'd1_mini_public' in log and 'esp32dev_public' in log and log.count('[SUCCESS]')==2
 build=ROOT/'.pio/build/esp32dev_public';core=Path.home()/'.platformio'
 metadata=json.loads((ROOT/'.pio/metadata-beta3-esp32.json').read_text())['esp32dev_public']
 assert Path(metadata['prog_path']).resolve()==(build/'firmware.elf').resolve()
 spec=importlib.util.spec_from_file_location('partitions',core/'packages/framework-arduinoespressif32/tools/gen_esp32part.py')
 mod=importlib.util.module_from_spec(spec);spec.loader.exec_module(mod)
 raw=(build/'partitions.bin').read_bytes();table=mod.PartitionTable.from_binary(raw);table.verify();table.verify_size_fits(0x400000)
 assert raw==mod.PartitionTable.from_csv((ROOT/'partitions/esp32_4mb_ota.csv').read_text()).to_binary()
 baseline=subprocess.check_output(['git','-C',str(ROOT),'show','v2.0.12-beta.1:partitions/esp32_4mb_ota.csv'])
 assert baseline==(ROOT/'partitions/esp32_4mb_ota.csv').read_bytes()
 slots=[p for p in table if p.type==0];assert [(p.offset,p.size) for p in slots]==[(0x10000,0x1e0000),(0x1f0000,0x1e0000)]
 components=[(int(x['offset'],0),Path(x['path'])) for x in metadata['extra']['flash_images']]
 assert {p.name:offset for offset,p in components}=={'bootloader.bin':0x1000,'partitions.bin':0x8000,'boot_app0.bin':0xe000}
 assert int(metadata['extra']['application_offset'],0)==0x10000
 components.append((0x10000,build/'firmware.bin'));components.sort()
 esptool=core/'packages/tool-esptool/esptool'
 for p in [build/'bootloader.bin',build/'firmware.bin']:assert '(valid)' in run([esptool,'--chip','esp32','image-info',p])
 temporary=ROOT/'.pio/beta3-factory-verified.bin'
 args=[esptool,'--chip','esp32','merge-bin','--output',temporary,'--flash-mode','dio','--flash-freq','40m','--flash-size','4MB','--pad-to-size','4MB']
 expected=bytearray(b'\xff'*0x400000);end=0;details=[]
 for offset,path in components:
  data=path.read_bytes();assert offset>=end;end=offset+len(data);expected[offset:end]=data;args.extend([hex(offset),path]);details.append(dict(file=path.name,offset=hex(offset),bytes=len(data),sha256=sha(data)))
 run(args);factory=temporary.read_bytes();assert factory==expected
 apps={chip:(ROOT/'.pio/build'/env/'firmware.bin').read_bytes() for chip,env in [('esp8266','d1_mini_public'),('esp32','esp32dev_public')]}
 assets=(ROOT/'include/esp32_web_assets.h').read_text()
 for numbers in re.findall(r'_GZ\[\] PROGMEM=\{([0-9,]+)\}',assets):
  for chip in apps:assert apps[chip].count(bytes(map(int,numbers.split(','))))==1,'Stale/duplicated shared gzip resource in '+chip
 resources={};validations={}
 for chip,env,limit in [('esp8266','d1_mini_public',1044464),('esp32','esp32dev_public',1966080)]:
  data=apps[chip];assert VERSION.encode() in data and len(data)<=limit
  assert (len(data)+4095)//4096*4096<=limit if chip=='esp32' else True
  deps=list((ROOT/'.pio/build'/env).rglob('*.d'));assert deps and all('secrets.local.h' not in p.read_text(errors='replace') for p in deps)
  target=ROOT/'.pio'/('validator-beta3-'+chip)
  flags=['-DESP32=1'] if chip=='esp32' else []
  run(['g++','-std=c++17',*flags,'-I',ROOT/'include',ROOT/'tests/validate_firmware_file.cpp','-o',target,'-lcrypto'])
  other='esp32' if chip=='esp8266' else 'd1_mini'
  other_env='esp32dev_public' if chip=='esp8266' else 'd1_mini_public'
  validations[chip]=run([target,ROOT/'.pio/build'/env/'firmware.bin',ROOT/'.pio/build'/other_env/'firmware.bin',temporary]).strip()
  section=log.split('Processing '+env,1)[1].split('Processing ',1)[0]
  ram=re.findall(r'RAM:.*used (\d+) bytes from (\d+) bytes',section)[-1]
  flash=re.findall(r'Flash:.*used (\d+) bytes from (\d+) bytes',section)[-1]
  resources[chip]=dict(binary_bytes=len(data),ota_limit_bytes=limit,ota_reserve_bytes=limit-len(data),static_ram_bytes=int(ram[0]),static_ram_limit=int(ram[1]),static_ram_remaining_bytes=int(ram[1])-int(ram[0]),linker_flash_bytes=int(flash[0]),hardware_tested=False)
  debug=ROOT/'.pio/debug'/VERSION/env;assert not debug.exists();debug.mkdir(parents=True)
  for name in ['firmware.bin','firmware.elf']: (debug/name).write_bytes((ROOT/'.pio/build'/env/name).read_bytes())
 info=dict(version=VERSION,source_commit=commit,internal_only=True,host_pass_groups=sum(line.startswith('PASS') for line in tests.splitlines()),platforms=resources,esp32_sector_reserve_bytes=1966080-((len(apps['esp32'])+4095)//4096*4096),esp32_factory_components=details,esp32_factory_flash_offset='0x0',partitions=[dict(name=p.name,offset=hex(p.offset),bytes=p.size) for p in table],validation=validations,limitations=['Hardware tests pending on both boards; browser HTTP fixture is not a device test','Backup4 requires new importer; imports 1/2/3 preserve colors','First update from old firmware still uses its old UI; boot/version confirmation requires compatible target','Existing ESP32 USB provisioning/persistence and both real OTA slots still require hardware confirmation'])
 info['color_storage']={'file':'/display-colors.bin','bytes':44,'format':1,'ram_bytes':32,'backup_export_format':4,'backup_import_formats':[1,2,3,4],'legacy_backup_preserves_colors':True,'colors_in_standard_backup':True,'legacy_firmware_ignores_file':True}
 info['block_resources']={name:json.loads((ROOT/'.pio'/('resources-beta3-'+name+'.json')).read_text()) for name in ['backup','gui','ota','release-candidate']}
 info['baseline']=json.loads((ROOT.parent.parent/'dist/2.0.12-beta.2/BUILD_INFO_2.0.12-beta.2.json').read_text())['platforms']
 info['browser_checks']=browser
 files={f'ChaosUhr_{VERSION}_Wemos_OTA.bin':apps['esp8266'],f'ChaosUhr_{VERSION}_ESP32_OTA.bin':apps['esp32'],f'ChaosUhr_{VERSION}_ESP32_Factory.bin':factory,f'ANLEITUNG_{VERSION}.md':package_doc('ENTWICKLUNG_2_0_12_BETA_3.md'),f'BUILD_INFO_{VERSION}.json':(json.dumps(info,indent=2)+'\n').encode()}
 import io
 source_buffer=io.BytesIO()
 with zipfile.ZipFile(source_buffer,'w',zipfile.ZIP_DEFLATED) as archive:
  for name,data in source.items():archive.writestr(name,data)
 with zipfile.ZipFile(io.BytesIO(source_buffer.getvalue())) as archive:
  assert archive.testzip() is None and len(archive.namelist())==len(source)
  for name,data in source.items():assert archive.read(name)==data
 files[f'QUELLEN_{VERSION}.zip']=source_buffer.getvalue()
 files[f'ROADMAP_{VERSION}.md']=package_doc('ROADMAP_2_0_12.md')
 for side in ['desktop','mobile']:
  for theme in ['dark','light']:files['GUI_'+side.upper()+'_'+theme.upper()+'_'+VERSION+'.png']=(ROOT/'docs/previews'/VERSION/('gui-'+side+'-'+theme+'.png')).read_bytes()
 files['RELEASE_NOTES_'+VERSION+'.md']=package_doc('RELEASE_v2.0.12-beta.3.md')
 files['FREIGABE_'+VERSION+'.md']=package_doc('FREIGABEVORLAGE_2_0_12_BETA_3.md')
 for name in ['LICENSE','THIRD_PARTY.md']:files[name]=(ROOT/name).read_bytes()
 for name,data in files.items():check(data,name)
 for name,data in files.items():
  if name.endswith('.md'):
   for link in re.findall(r'\]\(([^)]+)\)',data.decode()):
    if not link.startswith(('https:','#','mailto:')):assert link.split('#')[0] in files,'Missing package document target: '+link
 files['SHA256SUMS.txt']=''.join(sha(data)+'  '+name+'\n' for name,data in sorted(files.items())).encode()
 out.mkdir()
 for name,data in files.items():(out/name).write_bytes(data)
 with zipfile.ZipFile(out/f'ChaosUhr_{VERSION}_TEST.zip','w',zipfile.ZIP_DEFLATED) as archive:
  for name,data in files.items():archive.writestr(name,data)
 with zipfile.ZipFile(out/f'ChaosUhr_{VERSION}_TEST.zip') as archive:
  assert archive.testzip() is None
  for name,data in files.items():assert archive.read(name)==data
 release={f'chaosuhr-{VERSION}-esp8266.bin':apps['esp8266'],f'chaosuhr-{VERSION}-esp32-ota.bin':apps['esp32'],f'chaosuhr-{VERSION}-esp32-factory.bin':factory}
 release['SHA256SUMS.txt']=''.join(sha(data)+'  '+name+'\n' for name,data in sorted(release.items())).encode()
 (out/'release').mkdir();(out/'preview').mkdir()
 for name,data in release.items():(out/'release'/name).write_bytes(data)
 pin_source=(ROOT/'include/display_options.h').read_text()
 arrays=re.search(r'if\(esp32\)\{for\(uint8_t p:\{([0-9,]+)\}.*?else\{for\(uint8_t p:\{([0-9,]+)\}',pin_source,re.S)
 defaults=re.search(r'value.ledPin=esp32\?(\d+):(\d+)',pin_source);assert arrays and defaults
 for chip,board,index,name in [('esp8266','d1_mini',2,'preview.json'),('esp32','esp32dev',1,'preview-esp32.json')]:
  binary=f'chaosuhr-{VERSION}-'+('esp32-ota' if chip=='esp32' else 'esp8266')+'.bin';data=release[binary]
  document=dict(format='chaosuhr-update',schema=1,version=VERSION,prerelease=True,board=board,chip=chip,flash_bytes=4194304,led_gpio=int(defaults[index]),binary=binary,bytes=len(data),sha256=sha(data),configurable_led_pin=True,supported_led_gpio=list(map(int,arrays[index].split(','))))
  (out/'preview'/name).write_text(json.dumps(document,indent=2)+'\n');(out/'preview'/binary).write_bytes(data)
 (out/'SHA256SUMS_TESTPAKET.txt').write_text(sha((out/f'ChaosUhr_{VERSION}_TEST.zip').read_bytes())+'  '+f'ChaosUhr_{VERSION}_TEST.zip'+'\n')
 print(json.dumps(info,indent=2));print(out)
if __name__=='__main__':main()
