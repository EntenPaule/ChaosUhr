const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict'),path=require('node:path');
const source=require('./ota_script')(fs.readFileSync(path.join(__dirname,'../include/ota_ui.h'),'utf8'));
function fixture(){
 let now=1000,phase='old',posts=0,replaced=null;const storage=new Map(),elements={},timers=[];
 const node=id=>elements[id]??={hidden:false,textContent:'',disabled:false,removeAttribute(k){delete this[k]},addEventListener(){}};
 const context={Date:{now:()=>now},document:{getElementById:node},Uint8Array,Blob,FormData:class{append(){}},sessionStorage:{getItem:k=>storage.get(k)||null,setItem:(k,v)=>storage.set(k,v),removeItem:k=>storage.delete(k)},setTimeout(fn){timers.push(fn);return timers.length},clearTimeout(){},location:{replace:p=>{replaced=p}},showSection(){},chaosSessionLost(){context.lost=true},fetch:async(url,options={})=>{
  if(options.method==='POST'){posts++;return {ok:true}}
  if(phase==='offline')throw Error('offline');
  if(url==='/api/session')return {ok:phase!=='login',status:phase==='login'?401:200,json:async()=>({token:'fixture-no-persist'})};
  return {ok:true,json:async()=>({bootId:phase==='old'?'0000000000000001':'0000000000000002',version:phase==='mismatch'?'2.0.10':'2.0.12-beta.3'})};
 }};vm.createContext(context);vm.runInContext(require('./shared_error_script')(),context);vm.runInContext(source,context);context.chaosSessionLost=()=>{context.lost=true;vm.runInContext('chaosAdmin.active=false',context)};vm.runInContext('chaosAdmin.active=true',context);
 return {context,elements,storage,get posts(){return posts},get replaced(){return replaced},phase:p=>phase=p,advance:ms=>now+=ms};
}
(async()=>{
 const a=fixture();await a.context.transferUpdate({name:'fixture.bin'},{bootId:'0000000000000001'},'2.0.12-beta.3','a'.repeat(64));assert.equal(a.posts,1);
 assert(![...a.storage.values()].join().includes('fixture-no-persist'));await a.context.pollUpdate();assert.equal(a.replaced,null,'Same boot must not finish');
 a.phase('offline');await a.context.pollUpdate();assert.equal(a.posts,1);a.phase('login');await a.context.pollUpdate();assert(a.context.lost);assert.match(a.elements.updateNotice.textContent,/erneut anmelden/);assert.equal(a.replaced,null);a.elements.adminPassword={value:'draft-login'};await a.context.pollUpdate();assert.equal(a.elements.adminPassword.value,'draft-login','Retry polling must not clear a password being entered');
 a.phase('new');await a.context.pollUpdate();assert.equal(a.replaced,'/');assert(!a.storage.has('chaosuhrPendingUpdate'));assert.equal(a.posts,1);
 const b=fixture();await b.context.transferUpdate({name:'f.bin'},{bootId:'0000000000000001'},'2.0.12-beta.3');b.phase('mismatch');await b.context.pollUpdate();assert.equal(b.replaced,null);assert.equal(b.elements.retryUpdate.hidden,false);assert.match(b.elements.browserDiagnostics.textContent,/OTA-023/);
 const c=fixture();await c.context.transferUpdate({name:'f.bin'},{bootId:'0000000000000001'});c.advance(120001);await c.context.pollUpdate();assert.match(c.elements.browserDiagnostics.textContent,/OTA-022/);assert.equal(c.posts,1);c.context.resumeUpdateCheck(true);c.phase('new');await c.context.pollUpdate();assert.equal(c.replaced,'/');assert.equal(c.posts,1);
 const d=fixture();let canceled=false;let chunks=[new Uint8Array([233,1]),new Uint8Array([2,3])];const response={body:{getReader:()=>({read:async()=>chunks.length?{value:chunks.shift(),done:false}:{done:true},cancel:async()=>{canceled=true},releaseLock(){}})}};
 const bytes=await d.context.downloadUpdate(response,{bytes:4});assert.equal(bytes.length,4);assert.equal(d.elements.updateProgress.value,4);assert.equal(d.elements.updateProgress.max,4);
 chunks=[new Uint8Array(5)];await assert.rejects(d.context.downloadUpdate(response,{bytes:4}));assert(canceled);
 chunks=[new Uint8Array([233])];await assert.rejects(d.context.downloadUpdate(response,{bytes:4}));
 // Actual XMLHttpRequest branch: no fabricated percentage; exact multipart progress.
 let xhr;d.context.XMLHttpRequest=class{constructor(){xhr=this;this.upload={}}open(method,url){assert.equal(method,'POST');assert.equal(url,'/update')}setRequestHeader(k,v){assert.equal(k,'X-CSRF-Token');assert.equal(v,'fixture')}send(){this.upload.onprogress({lengthComputable:true,loaded:200,total:400});assert.equal(d.elements.updateProgress.value,200);assert.equal(d.elements.updateProgress.max,400);this.upload.onload();assert.equal(d.elements.updateProgress.value,undefined);this.status=200;this.responseText='{"ok":true}';this.onload()}};
 assert((await d.context.uploadUpdate({}, {'X-CSRF-Token':'fixture'})).ok);assert(xhr.withCredentials);
 console.log('PASS update workflow: real stream and XHR byte progress, overflow/truncation, bounded restart polling, relogin, exact version/new boot, mismatch/timeout/retry, manual same-version and one POST only; no persisted tokens');
})().catch(error=>{console.error(error);process.exitCode=1});
