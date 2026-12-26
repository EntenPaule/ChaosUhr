"""Package the explicitly requested ESP32-only matrix prerelease; offline, no device/push."""
from pathlib import Path
import gzip,hashlib,importlib.util,io,json,re,subprocess,zipfile
from public_sources import collect_public_sources
from release_safety import ReleaseSafety
ROOT=Path(__file__).resolve().parents[1];VERSION='2.1.0-beta.2'
def sha(data):return hashlib.sha256(data).hexdigest()
def run(args):return subprocess.check_output(list(map(str,args)),text=True,stderr=subprocess.STDOUT)
def main():
 out=ROOT/'dist'/VERSION;assert not out.exists(),'Never replace distributed artifacts'
 assert '#define CHAOSUHR_VERSION "'+VERSION+'"' in (ROOT/'include/firmware_version.h').read_text()
 tests=(ROOT/'.pio/tests-2.1.0-beta.2.log').read_text();assert 'Traceback' not in tests and 'AssertionError' not in tests and sum(x.startswith('PASS') for x in tests.splitlines())==88
 assert all(marker in tests for marker in ['PASS matrix geometry: 5120','PASS matrix storage:','PASS actual matrix API:','PASS matrix GUI:','PASS credentials:'])
 browser=json.loads((ROOT/'.pio/browser-matrix.json').read_text());assert len(browser)==3 and all(x['ok'] for x in browser)
 assert 'PASS actual Firefox matrix:' in (ROOT/'.pio/browser-2.1.0-beta.2.log').read_text()
 log=(ROOT/'.pio/build-2.1.0-beta.2-esp32.log').read_text();assert log.count('[SUCCESS]')==1 and '[FAILED]' not in log and 'Processing d1_mini' not in log
 commit=run(['git','-C',ROOT,'rev-parse','HEAD']).strip();source=collect_public_sources(ROOT,'esp32dev_public')
 scanners=[ReleaseSafety(ROOT),ReleaseSafety(ROOT.parent.parent)]
 def check(data,label):
  for scanner in scanners:scanner.check(data,label)
 for name,data in source.items():
  check(data,name);assert data==subprocess.check_output(['git','-C',ROOT,'show',commit+':'+name]),'Uncommitted source '+name
 build=ROOT/'.pio/build/esp32dev_public';metadata=json.loads((ROOT/'.pio/matrix-metadata.json').read_text())['esp32dev_public'];assert Path(metadata['prog_path']).resolve()==(build/'firmware.elf').resolve()
 core=Path.home()/'.platformio';spec=importlib.util.spec_from_file_location('parts',core/'packages/framework-arduinoespressif32/tools/gen_esp32part.py');parts=importlib.util.module_from_spec(spec);spec.loader.exec_module(parts)
 raw=(build/'partitions.bin').read_bytes();table=parts.PartitionTable.from_binary(raw);table.verify();table.verify_size_fits(0x400000);assert raw==parts.PartitionTable.from_csv((ROOT/'partitions/esp32_4mb_ota.csv').read_text()).to_binary()
 assert (ROOT/'partitions/esp32_4mb_ota.csv').read_bytes()==subprocess.check_output(['git','-C',ROOT,'show','v2.0.12-beta.3:partitions/esp32_4mb_ota.csv'])
 assert [(p.offset,p.size) for p in table if p.type==0]==[(0x10000,0x1e0000),(0x1f0000,0x1e0000)]
 images=[(int(x['offset'],0),Path(x['path'])) for x in metadata['extra']['flash_images']];assert {p.name:offset for offset,p in images}=={'bootloader.bin':0x1000,'partitions.bin':0x8000,'boot_app0.bin':0xe000}
 app_offset=int(metadata['extra']['application_offset'],0);assert app_offset==0x10000;images.append((app_offset,build/'firmware.bin'));images.sort()
 tool=core/'packages/tool-esptool/esptool';factory=ROOT/'.pio/matrix-factory.bin';args=[tool,'--chip','esp32','merge-bin','--output',factory,'--flash-mode','dio','--flash-freq','40m','--flash-size','4MB','--pad-to-size','4MB'];expected=bytearray(b'\xff'*4194304);end=0;components=[]
 for offset,path in images:
  data=path.read_bytes();assert offset>=end;end=offset+len(data);expected[offset:end]=data;args.extend([hex(offset),path]);components.append(dict(name=path.name,offset=hex(offset),bytes=len(data),sha256=sha(data)))
 run(args);assert factory.read_bytes()==expected
 app=(build/'firmware.bin').read_bytes();assert VERSION.encode()+b'\0' in app and len(app)<=1966080 and (len(app)+4095)//4096*4096<=1966080
 for path in [build/'firmware.bin',build/'bootloader.bin']:assert '(valid)' in run([tool,'--chip','esp32','image-info',path])
 for encoded in re.findall(r'_GZ\[\] PROGMEM=\{([0-9,]+)\}',(ROOT/'include/esp32_web_assets.h').read_text()):assert app.count(bytes(map(int,encoded.split(','))))==1,'Stale/duplicated GUI in app'
 assert all('secrets.local.h' not in f.read_text(errors='replace') for f in build.rglob('*.d'))
 validator=ROOT/'.pio/matrix-validator';run(['g++','-std=c++17','-DESP32=1','-I',ROOT/'include',ROOT/'tests/validate_firmware_file.cpp','-o',validator,'-lcrypto'])
 wemos=ROOT.parent.parent/'dist/2.0.12-beta.3/release/chaosuhr-2.0.12-beta.3-esp8266.bin';assert sha(wemos.read_bytes())=='bd0060229bf403334c06153f5bb464a6600ad890aed78317fb4d42250678b4b6'
 validation=run([validator,build/'firmware.bin',wemos,factory]).strip()
 ram=re.findall(r'RAM:.*used (\d+) bytes from (\d+) bytes',log)[-1];flash=re.findall(r'Flash:.*used (\d+) bytes from (\d+) bytes',log)[-1]
 info=dict(version=VERSION,source_commit=commit,platform='esp32',board='esp32dev',flash_bytes=4194304,binary_bytes=len(app),ota_slot_bytes=1966080,ota_reserve_bytes=1966080-len(app),ota_sector_reserve_bytes=1966080-(len(app)+4095)//4096*4096,static_ram_bytes=int(ram[0]),static_ram_limit=int(ram[1]),linker_flash_bytes=int(flash[0]),max_matrix_pixels=512,virtual_width=20,virtual_height=15,matrix_record_bytes=148,factory_bytes=len(expected),factory_flash_offset='0x0',factory_components=components,partitions=[dict(name=p.name,offset=hex(p.offset),bytes=p.size) for p in table],host_pass_groups=88,browser=browser,validation=validation,hardware_tested=False,wemos_built=False)
 files={'chaosuhr-'+VERSION+'-esp32-ota.bin':app,'chaosuhr-'+VERSION+'-esp32-factory.bin':factory.read_bytes(),'BUILD_INFO_'+VERSION+'.json':(json.dumps(info,indent=2)+'\n').encode()}
 source_buffer=io.BytesIO()
 with zipfile.ZipFile(source_buffer,'w',zipfile.ZIP_DEFLATED) as z:
  for name,data in source.items():z.writestr(name,data)
 files['QUELLEN_'+VERSION+'.zip']=source_buffer.getvalue()
 for name in ['MATRIX_2_1_0_BETA_2.md','RELEASE_v2.1.0-beta.2.md']:files[name]=(ROOT/'docs'/name).read_bytes()
 for name in ['matrix-static-1200.png','matrix-static-390.png']:files[name]=(ROOT/'docs/previews'/VERSION/name).read_bytes()
 for name in ['LICENSE','THIRD_PARTY.md']:files[name]=(ROOT/name).read_bytes()
 # Packaged guide links resolve inside the package, not to source-only subdirectories.
 for name,data in list(files.items()):
  if name.endswith('.md'):files[name]=data.replace(('previews/'+VERSION+'/').encode(),b'')
 for name,data in files.items():check(data,name)
 files['SHA256SUMS.txt']=''.join(sha(data)+'  '+name+'\n' for name,data in sorted(files.items())).encode()
 out.mkdir()
 for name,data in files.items():(out/name).write_bytes(data)
 zip_path=out/('ChaosUhr_'+VERSION+'_ESP32_TEST.zip')
 with zipfile.ZipFile(zip_path,'w',zipfile.ZIP_DEFLATED) as z:
  for name,data in files.items():z.writestr(name,data)
 with zipfile.ZipFile(zip_path) as z:
  assert z.testzip() is None
  for name,data in files.items():assert z.read(name)==data
 (out/'SHA256SUMS_TESTPAKET.txt').write_text(sha(zip_path.read_bytes())+'  '+zip_path.name+'\n')
 release={n:d for n,d in files.items() if n.endswith('.bin')};release['SHA256SUMS.txt']=''.join(sha(d)+'  '+n+'\n' for n,d in sorted(release.items())).encode();(out/'release').mkdir()
 for name,data in release.items():(out/'release'/name).write_bytes(data)
 baseline=json.loads((ROOT/'.pio/publish-matrix/manifests-before.json').read_text());manifest=json.loads(baseline['preview-esp32.json']);name='chaosuhr-'+VERSION+'-esp32-ota.bin';manifest.update(version=VERSION,prerelease=True,binary=name,bytes=len(app),sha256=sha(app));assert manifest['board']=='esp32dev' and manifest['chip']=='esp32' and manifest['flash_bytes']==4194304
 (out/'preview').mkdir();(out/'preview/preview-esp32.json').write_text(json.dumps(manifest,indent=2)+'\n');(out/'preview'/name).write_bytes(app)
 print(json.dumps(info,indent=2));print('PACKAGED',out)
if __name__=='__main__':main()
