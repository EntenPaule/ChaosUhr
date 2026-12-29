(async()=>{
const wait=async(fn,label,ms=20000)=>{const end=Date.now()+ms;while(Date.now()<end){if(fn())return;await new Promise(r=>setTimeout(r,80))}throw Error('Browser condition timed out: '+label)};
const check=(x,msg)=>{if(!x)throw Error(msg)};
const report=async(ok,details)=>fetch('/__done',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ok,details,width:innerWidth})});
try{
 await wait(()=>typeof matrixPreset==='function'&&typeof showSection==='function','load page scripts');const config=await(await fetch('/__config')).json();
 if(config.scenario==='restart'&&config.phase==='rebooted'&&!config.authenticated){await wait(()=>!document.getElementById('loginPanel').hidden&&!document.getElementById('adminLoginButton').disabled,'login form after restart');check(document.getElementById('adminMessage').textContent.includes('Bitte erneut anmelden'),'Password fallback notice');document.getElementById('adminPassword').value='fixture-only-admin-password';document.getElementById('adminLogin').dispatchEvent(new Event('submit',{bubbles:true,cancelable:true}))}
 await wait(()=>!document.getElementById('matrixPanel').hidden&&!document.getElementById('saveMatrixButton').disabled,config.scenario+' '+config.phase+' matrix access');showSection('system','matrixPanel');
 const footer=document.querySelector('footer.project-credit'),link=footer?.querySelector('a');
 check(footer?.textContent.includes('Made by EntenPaule')&&link?.href==='https://github.com/EntenPaule/ChaosUhr','Project credit and GitHub URL');
 check(link.target==='_blank'&&link.relList.contains('noopener')&&link.relList.contains('noreferrer'),'Private external link');
 const visibleCredit=()=>{const rect=link.getBoundingClientRect();return rect.width>0&&rect.left>=0&&rect.right<=innerWidth};
 check(visibleCredit(),'Project link layout');
 if(config.scenario==='restart'||config.scenario==='resume'){
  if(config.phase==='rebooted'){check(document.getElementById('matrixActive').textContent.includes('32 × 16'),'New geometry active after relogin');check(matrixDraft().rotations==='01','Rotation restored after reboot');check(location.hash==='#system','Automatic system page');if(config.scenario==='resume'){check(document.getElementById('adminMessage').textContent.includes('weiterhin angemeldet'),'Restored session notice');check(document.cookie==='','Session cookie is HttpOnly')}await report(true,'Matrix save, simulated reboot, automatic reconnect and restored 32x16 configuration');return}
  matrixPreset('horizontal');document.getElementById('mxModule').value='1';document.getElementById('mxRotation').value='1';rotateMatrixModule();await saveMatrix();await new Promise(()=>{});return;
 }
 matrixPreset('horizontal');const canvas=document.getElementById('matrixPreview');check(canvas.width===512&&canvas.height===256,'Canvas matches 32x16, 512 LEDs');check(document.getElementById('matrixActive').textContent.includes('20 × 15'),'Draft does not pretend to be active');
 document.getElementById('mxModule').value='1';document.getElementById('mxRotation').value='1';rotateMatrixModule();check(matrixDraft().rotations==='01','Independent second module 90 degrees');
 const g=matrixDraft(),indices=new Set();for(let y=0;y<16;y++)for(let x=0;x<32;x++)indices.add(matrixPreviewIndex(x,y,g,{corner:0,vertical:0,zigzag:1}));check(indices.size===512,'Every index once');
 showSection('display');showSection('system','matrixPanel');check(document.getElementById('mxWidth').value==='32','Unsaved geometry survives navigation');
 document.getElementById('mxHeight').value='32';previewMatrix();check(document.getElementById('saveMatrixButton').disabled,'1024 LEDs rejected');matrixPreset('strips');check(document.getElementById('mxPanelWidth').value==='32'&&document.getElementById('mxPanelHeight').value==='8','32x8 module preset');matrixPreset('portrait');check(canvas.width===256&&canvas.height===512,'Portrait mapping');matrixPreset('horizontal');
 document.getElementById('mxModule').value='1';document.getElementById('mxRotation').value='1';rotateMatrixModule();
 setTheme(config.theme);check(visibleCredit(),'Project link after navigation/theme');check(document.documentElement.scrollWidth<=innerWidth,'No horizontal overflow');await report(true,'Native 512-LED canvas, module presets/strict size, saved vs draft, navigation and responsive layout');
}catch(error){await report(false,error.message)}
})();
