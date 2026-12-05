// Actual updater JavaScript with local manifest fixtures. No network or device IO.
const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),assert=require('node:assert/strict');
const directory=process.argv[2],sources=process.argv.slice(3);
const base='https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/';
const beta='2.0.12-beta.2';
// Existing SemVer ordering is lexical for nonnumeric prerelease identifiers: dev > beta.
const cases=[['2.0.10','2.0.11',beta],['2.0.11-beta.3','2.0.11',beta],['2.0.11',null,beta],['2.0.12-beta.1',null,beta],['2.0.12-beta.2',null,null],['2.0.12-beta.3',null,null],['2.0.12',null,null],['2.0.13-beta.1',null,null]];
(async()=>{
 let count=0;
 for(const sourceFile of sources){
  const source=fs.readFileSync(sourceFile,'utf8').match(/<script>([\s\S]*?)<\/script>/)[1].replace(/chaosSessionStart\(\);\s*$/,'');
  for(const chip of ['esp8266','esp32'])for(const [installed,stableExpected,previewExpected] of cases)for(const preview of [false,true]){
   const suffix=chip==='esp32'?'-esp32':'',current={version:installed,platform:chip,flash:4194304,ledPin:chip==='esp32'?32:12};
   const elements={},calls=[];
   const document={getElementById:id=>elements[id]??={textContent:'',hidden:false,disabled:false,checked:false,addEventListener(){}}};
   document.getElementById('includePreview').checked=preview;
   const context={document,Uint8Array,Blob,URLSearchParams,FormData:class{},confirm:()=>false,fetch:async(url,options)=>{
    calls.push(url);assert.notEqual(url,'/update');
    if(url==='/api/status')return {ok:true,json:async()=>current};
    assert(url.startsWith(base));assert.equal(options.credentials,'omit');
    const name=url.slice(base.length);assert(name.endsWith('.json'),'No binary download during version checks');
    return {ok:true,status:200,json:async()=>JSON.parse(fs.readFileSync(path.join(directory,name)))};
   }};
   vm.createContext(context);vm.runInContext(require('./shared_error_script')(),context);vm.runInContext(source,context);
   await context.checkOnlineUpdates();
   const expected=preview?previewExpected:stableExpected;
   assert.equal(!elements.installOnline.hidden,!!expected,`${sourceFile}/${chip}/${installed}/${preview}`);
   if(expected)assert(elements.onlineMessage.textContent.includes(expected));
   assert.equal(calls.includes(base+'preview'+suffix+'.json'),preview);
   const manifest=JSON.parse(fs.readFileSync(path.join(directory,'preview'+suffix+'.json')));
   for(const pin of manifest.supported_led_gpio)context.validateUpdateManifest(manifest,{...current,ledPin:pin},true);
   for(const patch of [{board:chip==='esp32'?'d1_mini':'esp32dev'},{chip:chip==='esp32'?'esp8266':'esp32'},{binary:'chaosuhr-'+beta+'-esp32-factory.bin'},{bytes:4194304},{sha256:'bad'}])assert.throws(()=>context.validateUpdateManifest({...manifest,...patch},current,true));
   assert.throws(()=>context.validateUpdateManifest(manifest,current,false));
   count++;
  }
 }
 console.log(`PASS actual preview updater: ${count} cases, both boards, 8 installed versions, Preview on/off; all pins; wrong board/chip/factory/size/hash rejected; no network/device IO`);
})().catch(error=>{console.error(error);process.exitCode=1});
