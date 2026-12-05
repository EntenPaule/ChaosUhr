/* Executed by real Firefox on localhost only. APIs emulate a device, never hardware. */
(async()=>{
const wait=async(fn,ms=20000)=>{const end=Date.now()+ms;while(Date.now()<end){if(fn())return;await new Promise(r=>setTimeout(r,80))}throw Error('Browser condition timed out')};
const check=(condition,label)=>{if(!condition)throw Error(label)};
const report=async(ok,details)=>fetch('/__done',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ok,details,width:innerWidth,theme:document.documentElement.dataset.theme})});
try{
 await wait(()=>typeof showSection==='function'&&typeof resumeUpdateCheck==='function');
 const config=await (await fetch('/__config')).json();
 if(config.phase==='rebooted'&&!sessionStorage.getItem('chaosuhrPendingUpdate')){
  await wait(()=>!document.getElementById('updateNotice').hidden);check(location.pathname==='/','Fresh root after update');check(!document.getElementById('page-overview').hidden,'Overview after update');
  check(document.getElementById('updateNotice').textContent.includes('2.0.12-beta.3'),'Verified final version');await report(true,'OTA restart, invalidated session, login, exact version and automatic root/overview');return;
 }
 await wait(()=>!document.getElementById('protectedContent').hidden&&document.getElementById('status').textContent.includes('Firmware'));
 if(config.scenario==='static'){
  check(document.querySelectorAll('article[id="backupPanel"]').length===1,'Unique backup ID');
  const ids=[...document.querySelectorAll('[id]')].map(e=>e.id);check(new Set(ids).size===ids.length,'No duplicate DOM IDs');
  document.getElementById('mqHost').value='draft.example.test';document.getElementById('brightness').value='37';
  for(const name of ['display','mqtt','weather','network','system','overview']){
   if(innerWidth<900){document.getElementById('navToggle').click();check(document.getElementById('navToggle').getAttribute('aria-expanded')==='true','Hamburger opens')}
   document.querySelector('[data-gui-target="'+name+'"]').click();
   check(document.querySelectorAll('[data-gui-page]:not([hidden])').length===1,'Only selected page');check(!document.getElementById('page-'+name).hidden,'Selected page visible');check(document.getElementById('navToggle').getAttribute('aria-expanded')==='false','Menu closes on select');
  }
  check(document.getElementById('mqHost').value==='draft.example.test'&&document.getElementById('brightness').value==='37','Drafts preserved');
  showSection('display');setTheme(config.theme);document.getElementById('displayPanel').querySelector('details').open=false;document.getElementById('brightnessPanel').querySelector('details').open=true;document.getElementById('colorPanel').querySelector('details').open=true;
  check(document.documentElement.scrollWidth<=innerWidth,'No horizontal overflow');check(getComputedStyle(document.getElementById('navSidebar')).position==='fixed','Fixed sidebar');
  if(innerWidth>=900)check(document.getElementById('navSidebar').getBoundingClientRect().left===0,'Desktop permanent navigation');
  check(document.querySelectorAll('#navToggle span').length===3,'Three bar hamburger');
  check([...document.querySelectorAll('script[src],link[href]')].every(e=>(e.href||'').startsWith('data:')||new URL(e.src||e.href).origin===location.origin),'Local assets only');
  await report(true,'Native DOM desktop/mobile navigation, unique IDs, drafts, hamburger, one page, light/dark, local assets, no overflow');return;
 }
 // Genuine browser fetch streaming and XMLHttpRequest multipart upload to the loopback mock server.
 if(config.scenario==='online'){
  showSection('system','otaPanel');document.getElementById('includePreview').checked=true;await checkOnlineUpdates();check(!document.getElementById('installOnline').hidden,'Preview offered');await installOnlineUpdate();
 }else{
  const bytes=new Uint8Array(6000);bytes[0]=233;const transfer=new DataTransfer();transfer.items.add(new File([bytes],'fixture-esp8266.bin',{type:'application/octet-stream'}));document.getElementById('firmware').files=transfer.files;
  document.getElementById('otaForm').dispatchEvent(new Event('submit',{bubbles:true,cancelable:true}));
 }
 await wait(()=>document.getElementById('updateNotice').textContent.startsWith('Die Uhr ist wieder erreichbar.'),25000);
 check(!document.getElementById('loginPanel').hidden,'New boot requires admin login');document.getElementById('adminPassword').value='fixture-only-admin-password';document.getElementById('adminLogin').dispatchEvent(new Event('submit',{bubbles:true,cancelable:true}));
 // The module now verifies boot/version and performs a real location.replace('/').
 await new Promise(()=>{});
}catch(error){await report(false,String(error.message))}
})();
