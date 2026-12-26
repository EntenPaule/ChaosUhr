#pragma once
// The updater shares INDEX_HTML and the central diagnostics/login shell.
static const char OTA_JS[] PROGMEM=R"OTAJS(

const UPDATE_BASE='https://raw.githubusercontent.com/EntenPaule/ChaosUhr/firmware-updates/';
let onlineCandidate=null,onlineBusy=false;
function updateVersion(text){
 const match=/^v?(0|[1-9][0-9]{0,2})\.(0|[1-9][0-9]{0,2})\.(0|[1-9][0-9]{0,2})(?:-([0-9A-Za-z]+(?:[.-][0-9A-Za-z]+)*))?$/.exec(text);
 return match?{numbers:match.slice(1,4).map(Number),pre:match[4]?.split('.')||[]}:null;
}
function compareUpdateVersions(a,b){
 const left=updateVersion(a),right=updateVersion(b);if(!left||!right)throw chaosFailure('OTA_MANIFEST');
 for(let i=0;i<3;i++)if(left.numbers[i]!==right.numbers[i])return left.numbers[i]>right.numbers[i]?1:-1;
 if(!left.pre.length||!right.pre.length)return left.pre.length===right.pre.length?0:left.pre.length?-1:1;
 for(let i=0;i<Math.max(left.pre.length,right.pre.length);i++){
  if(left.pre[i]===undefined)return -1;if(right.pre[i]===undefined)return 1;const x=left.pre[i],y=right.pre[i];if(x===y)continue;
  const xn=/^[0-9]+$/.test(x),yn=/^[0-9]+$/.test(y);if(xn&&yn)return Number(x)>Number(y)?1:-1;if(xn!==yn)return xn?-1:1;return x>y?1:-1;
 }return 0;
}
function validateUpdateManifest(manifest,current,allowPreview){
 if(!manifest||manifest.format!=='chaosuhr-update'||manifest.schema!==1||typeof manifest.version!=='string'||manifest.version.length>64||!updateVersion(manifest.version)||typeof manifest.prerelease!=='boolean'||(!allowPreview&&(manifest.prerelease||updateVersion(manifest.version).pre.length)))throw chaosFailure('OTA_MANIFEST');
 const esp32=current.platform==='esp32',board=esp32?'esp32dev':'d1_mini',maximum=esp32?1966080:1044464;
 if(!['esp8266','esp32'].includes(current.platform)||manifest.board!==board||manifest.chip!==current.platform||manifest.flash_bytes!==4194304||current.flash!==4194304)throw chaosFailure('OTA_TARGET');
 if(compareUpdateVersions(manifest.version,current.version)>0){
  const pinFits=manifest.configurable_led_pin===true?Array.isArray(manifest.supported_led_gpio)&&manifest.supported_led_gpio.length<=16&&manifest.supported_led_gpio.every(Number.isInteger)&&manifest.supported_led_gpio.includes(current.ledPin):manifest.led_gpio===current.ledPin;
  if(!pinFits)throw chaosFailure('OTA_TARGET');
 }
 if(manifest.binary!=='chaosuhr-'+manifest.version+'-'+(esp32?'esp32-ota':'esp8266')+'.bin'||!/^[0-9A-Za-z.-]+$/.test(manifest.binary)||!Number.isInteger(manifest.bytes)||manifest.bytes<4120||manifest.bytes>maximum||typeof manifest.sha256!=='string'||!/^[a-f0-9]{64}$/.test(manifest.sha256))throw chaosFailure('OTA_DOWNLOAD');
 return manifest;
}
async function localUpdateJson(path){const response=await chaosFetch(path,{credentials:'same-origin',cache:'no-store'});return chaosJson(response)}
function githubFetchOptions(){const options={credentials:'omit',referrerPolicy:'no-referrer',cache:'no-store'};if(typeof AbortSignal!=='undefined'&&AbortSignal.timeout)options.signal=AbortSignal.timeout(30000);return options}
async function checkOnlineUpdates(){
 if(onlineBusy)return;onlineBusy=true;onlineCandidate=null;
 const message=document.getElementById('onlineMessage'),button=document.getElementById('checkOnline');button.disabled=true;document.getElementById('installOnline').hidden=true;message.textContent='Prüfe GitHub …';
 try{
  const current=await localUpdateJson('/api/status'),preview=document.getElementById('includePreview').checked;
  const suffix=current.platform==='esp32'?'-esp32':'',channels=preview?['stable'+suffix+'.json','preview'+suffix+'.json']:['stable'+suffix+'.json'];
  const results=await Promise.allSettled(channels.map(async channel=>{const response=await chaosFetch(UPDATE_BASE+channel,githubFetchOptions());if(response.status===404)return null;if(!response.ok)throw chaosFailure('OTA_CHANNEL',response.status);const manifest=await chaosJson(response);return validateUpdateManifest(manifest,current,preview)}));
  const candidates=results.filter(result=>result.status==='fulfilled'&&result.value).map(result=>result.value).sort((a,b)=>compareUpdateVersions(b.version,a.version));
  if(!candidates.length){const error=results.find(result=>result.status==='rejected');if(error)throw error.reason;message.textContent='Im gewählten Updatekanal ist noch keine Version veröffentlicht. Das manuelle OTA bleibt verfügbar.';return;}
  const found=candidates[0];if(compareUpdateVersions(found.version,current.version)<=0){message.textContent='Installiert: '+current.version+'. Keine neuere passende Version gefunden.';return;}
  onlineCandidate=found;message.textContent='Verfügbar: '+found.version+(found.prerelease?' (Vorabversion)':'')+' · '+Math.round(found.bytes/1024)+' KiB. Vor der Installation Einstellungen sichern.';document.getElementById('installOnline').hidden=false;
 }catch(error){message.textContent=chaosMessage(error,'Updateprüfung fehlgeschlagen.')+' Manuelles OTA ist weiterhin möglich.'}
 finally{onlineBusy=false;button.disabled=false}
}

const UPDATE_PENDING='chaosuhrPendingUpdate',UPDATE_NOTICE='chaosuhrUpdateNotice';
let updateTimer=null,updatePolling=false;
function updateProgress(label,loaded=null,total=null){
 const progress=document.getElementById('updateProgress');if(!progress)return;
 progress.hidden=false;document.getElementById('updateStage').textContent=label+(Number.isFinite(loaded)&&total>0?' · '+loaded+' / '+total+' Byte':'');
 if(Number.isFinite(loaded)&&total>0){progress.max=total;progress.value=loaded}else progress.removeAttribute('value');
}
function updateControls(busy){for(const id of ['upload','checkOnline','installOnline']){const el=document.getElementById(id);if(el)el.disabled=busy}}
function updateStorage(key,value){try{if(value===null)sessionStorage.removeItem(key);else sessionStorage.setItem(key,JSON.stringify(value));return true}catch(_){return false}}
function pendingUpdate(){
 try{const raw=sessionStorage.getItem(UPDATE_PENDING);if(!raw||raw.length>512)return null;const p=JSON.parse(raw);
 if(p&&typeof p.before==='string'&&/^[a-f0-9]{16}$/.test(p.before)&&typeof p.deadline==='number'&&Number.isFinite(p.deadline)&&typeof p.started==='number'&&Number.isFinite(p.started)&&p.started<=Date.now()&&Date.now()-p.started<86400000&& (p.version===null||typeof p.version==='string'&&p.version.length<=64&&updateVersion(p.version)))return p;
 }catch(_){}return null;
}
async function downloadUpdate(response,candidate){
 const length=response.headers?.get('Content-Length');if(length&&Number(length)!==candidate.bytes)throw chaosFailure('OTA_DOWNLOAD');
 let bytes;
 if(response.body?.getReader){const reader=response.body.getReader();bytes=new Uint8Array(candidate.bytes);let offset=0;
  try{while(true){const {done,value}=await reader.read();if(done)break;if(!value||offset+value.length>bytes.length)throw chaosFailure('OTA_DOWNLOAD');bytes.set(value,offset);offset+=value.length;updateProgress('Download von GitHub',offset,bytes.length)}if(offset!==bytes.length)throw chaosFailure('OTA_DOWNLOAD')}
  catch(error){await reader.cancel().catch(()=>{});throw error}finally{reader.releaseLock?.()}
 }else{updateProgress('Download von GitHub – Größe noch nicht messbar');bytes=new Uint8Array(await response.arrayBuffer())}
 if(bytes.length!==candidate.bytes||bytes[0]!==233)throw chaosFailure('OTA_DOWNLOAD');updateProgress('Download abgeschlossen',bytes.length,bytes.length);return bytes;
}
function uploadUpdate(form,headers){
 updateProgress('Übertragung zur Uhr – anschließend prüft die Firmware das Image');
 if(typeof XMLHttpRequest==='undefined')return chaosFetch('/update',{method:'POST',credentials:'same-origin',headers,body:form});
 return new Promise((resolve,reject)=>{
 const xhr=new XMLHttpRequest();xhr.open('POST','/update');xhr.timeout=120000;xhr.withCredentials=true;
 for(const [name,value] of Object.entries(headers))xhr.setRequestHeader(name,value);
 xhr.upload.onprogress=event=>updateProgress('Übertragung zur Uhr (HTTP-Formular einschließlich Dateikopf)',event.lengthComputable?event.loaded:null,event.lengthComputable?event.total:null);
 xhr.upload.onload=()=>updateProgress('Übertragen. Die Uhr prüft und schließt das Image ab …');
 xhr.onerror=()=>reject(chaosFailure('HTTP_NETWORK'));xhr.ontimeout=()=>reject(chaosFailure('HTTP_TIMEOUT'));xhr.onabort=()=>reject(chaosFailure('OTA_ABORT'));
 xhr.onload=()=>resolve({ok:xhr.status>=200&&xhr.status<300,status:xhr.status,text:async()=>xhr.responseText,json:async()=>{try{return JSON.parse(xhr.responseText)}catch(_){throw chaosFailure('HTTP_JSON')}}});xhr.send(form);
 });
}
function showUpdateNotice(text){const el=document.getElementById('updateNotice');if(el){el.hidden=false;el.textContent=text}}
function failUpdateCheck(error){
 globalThis.chaosUpdateRebooting=false;onlineBusy=false;updatePolling=false;updateControls(false);
 const back=document.getElementById('updateReturn');if(back)back.hidden=false;
 showUpdateNotice(chaosMessage(error,'Update konnte nicht abschließend bestätigt werden. Details unter Diagnose.'));
 document.getElementById('retryUpdate').hidden=false;updateProgress('Prüfung unterbrochen. Du kannst die Erreichbarkeit erneut prüfen oder die Übersicht öffnen.');
}
async function pollUpdate(){
 if(updatePolling)return;const pending=pendingUpdate();if(!pending)return;
 if(Date.now()>pending.deadline){failUpdateCheck(chaosFailure('OTA_REBOOT_TIMEOUT'));return}
 updatePolling=true;
 try{
  const options={credentials:'same-origin',cache:'no-store'};if(typeof AbortSignal!=='undefined'&&AbortSignal.timeout)options.signal=AbortSignal.timeout(4000);
  const session=await fetch('/api/session',options);
  if(session.status===401){
   globalThis.chaosUpdateRebooting=false;
   if(typeof chaosAdmin!=='undefined'&&chaosAdmin.active)chaosSessionLost('AUTH_SESSION_INVALID',true);
   showUpdateNotice('Die Uhr ist wieder erreichbar. Bitte erneut anmelden, um die installierte Version zu prüfen.');
  }else if(session.ok){
   if(typeof chaosCarryRestartLogin==='function'&&typeof session.json==='function'){
    try{chaosCarryRestartLogin(await session.json())}catch(_){}
   }
   const response=await fetch('/api/status',options);if(response.ok){const current=await response.json();
    if(/^[a-f0-9]{16}$/.test(current.bootId||'')&&current.bootId!==pending.before){
     if(!updateVersion(current.version||'')||(pending.version&&current.version!==pending.version))throw chaosFailure('OTA_VERSION_MISMATCH');
     updateStorage(UPDATE_PENDING,null);updateStorage(UPDATE_NOTICE,{version:current.version});globalThis.chaosUpdateRebooting=false;
     // A real navigation loads the newly installed GUI, even if its layout changed.
     location.replace('/');return;
    }
   }
  }else if(session.status===404){failUpdateCheck(chaosFailure('OTA_VERSION_MISMATCH'));return}
 }catch(error){if(error?.chaosCode){failUpdateCheck(error);return} /* temporary reboot/network loss: GET only, bounded deadline */}
 finally{updatePolling=false}
 updateTimer=setTimeout(pollUpdate,2000);
}
function resumeUpdateCheck(retry=false){
 const pending=pendingUpdate();if(!pending){try{const notice=JSON.parse(sessionStorage.getItem(UPDATE_NOTICE)||'null');if(notice&&updateVersion(notice.version||'')){showUpdateNotice('Update erfolgreich. Installiert: '+notice.version+'.');showSection('overview');updateStorage(UPDATE_NOTICE,null)}}catch(_){}return}
 if(retry){pending.deadline=Date.now()+120000;updateStorage(UPDATE_PENDING,pending)}
 if(updateTimer)clearTimeout(updateTimer);globalThis.chaosUpdateRebooting=true;onlineBusy=true;updateControls(true);document.getElementById('retryUpdate').hidden=true;
 showUpdateNotice('Die Uhr startet neu. Die Anmeldung und Firmwareversion werden geprüft.');updateProgress('Warte auf Neustart und bestätigte Firmwareversion …');updateTimer=setTimeout(pollUpdate,1500);
}
async function transferUpdate(file,current,expectedVersion=null,sha=null){
 const {token}=await localUpdateJson('/api/session'),form=new FormData();form.append('firmware',file,file.name||'firmware.bin');
 const headers={'X-CSRF-Token':token};if(sha)headers['X-Firmware-SHA256']=sha;
 const marker={before:current.bootId,version:expectedVersion,started:Date.now(),deadline:Date.now()+120000};
 // Storage contains only a public boot marker/version, never credentials or tokens.
 if(!/^[a-f0-9]{16}$/.test(marker.before||'')||!updateStorage(UPDATE_PENDING,marker))throw chaosFailure('OTA_BROWSER_STATE');
 globalThis.chaosUpdateRebooting=true;
 let response;try{response=await uploadUpdate(form,headers)}catch(error){resumeUpdateCheck();throw error}
 try{await chaosCheck(response)}catch(error){updateStorage(UPDATE_PENDING,null);globalThis.chaosUpdateRebooting=false;throw error}
 marker.deadline=Date.now()+120000;updateStorage(UPDATE_PENDING,marker);onlineCandidate=null;resumeUpdateCheck();
}
async function installOnlineUpdate(){
 if(onlineBusy||!onlineCandidate)return;const candidate=onlineCandidate;
 if(!confirm('ChaosUhr '+candidate.version+' installieren? Die Uhr startet danach neu. Einstellungen vorher sichern.'))return;
 onlineBusy=true;updateControls(true);const message=document.getElementById('onlineMessage');
 try{const current=await localUpdateJson('/api/status');validateUpdateManifest(candidate,current,true);if(compareUpdateVersions(candidate.version,current.version)<=0)throw chaosFailure('OTA_NOT_NEWER');
  message.textContent='Lade und prüfe Firmware …';const response=await chaosFetch(UPDATE_BASE+candidate.binary,githubFetchOptions());if(!response.ok)throw chaosFailure('OTA_CHANNEL',response.status);
  const bytes=await downloadUpdate(response,candidate);const file=new Blob([bytes],{type:'application/octet-stream'});Object.defineProperty(file,'name',{value:candidate.binary});
  await transferUpdate(file,current,candidate.version,candidate.sha256);message.textContent='Firmware geprüft. Die Uhr startet neu.';
 }catch(error){message.textContent=chaosMessage(error,'Update abgebrochen.');if(!pendingUpdate()){onlineBusy=false;updateControls(false)}}
}
document.getElementById('otaForm').addEventListener('submit',async event=>{
 event.preventDefault();if(onlineBusy)return;onlineBusy=true;updateControls(true);const message=document.getElementById('message');
 try{const file=document.getElementById('firmware').files[0];if(!file||!file.size||file.size>1966080||!/^.+\.bin$/i.test(file.name))throw chaosFailure('OTA_SIZE');
 const current=await localUpdateJson('/api/status'),maximum=current.platform==='esp32'?1966080:1044464;if(!['esp32','esp8266'].includes(current.platform)||file.size>maximum)throw chaosFailure('OTA_TARGET');
 await transferUpdate(file,current);message.textContent='Firmware geprüft. Die Uhr startet neu.';
 }catch(error){message.textContent=chaosMessage(error,'Update abgebrochen.');if(!pendingUpdate()){onlineBusy=false;updateControls(false)}}
});
resumeUpdateCheck();

)OTAJS";
