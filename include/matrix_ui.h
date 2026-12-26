#pragma once
static const char MATRIX_JS[] PROGMEM=R"MATRIXJS(
const matrixFields={width:'mxWidth',height:'mxHeight',panelWidth:'mxPanelWidth',panelHeight:'mxPanelHeight',tileCorner:'mxTileCorner',tileVertical:'mxTileVertical',tileZigzag:'mxTileZigzag',alternateRotate:'mxAlternate',scale:'mxScale'};
let matrixBusy=false,matrixLoaded=false;
let matrixRotations='';
function matrixDraft(){
 const g={};for(const [key,id] of Object.entries(matrixFields)){const el=document.getElementById(id);if(el.type==='checkbox')g[key]=el.checked?1:0;else{if(!/^(0|[1-9][0-9]*)$/.test(el.value))return null;g[key]=Number(el.value)}}
 g.rotations=matrixRotations.slice(0,512);return g;
}
function validMatrixDraft(g){return !!g&&Object.keys(matrixFields).every(k=>Number.isInteger(g[k]))&&g.width>=8&&g.width<=32&&g.height>=8&&g.height<=32&&g.width*g.height<=512&&g.panelWidth>=1&&g.panelHeight>=1&&g.panelWidth<=g.width&&g.panelHeight<=g.height&&g.width%g.panelWidth===0&&g.height%g.panelHeight===0&&g.tileCorner>=0&&g.tileCorner<=3&&[g.tileVertical,g.tileZigzag,g.alternateRotate,g.scale].every(n=>n===0||n===1)}
function matrixRectIndex(x,y,w,h,corner,vertical,zigzag){if(corner&1)x=w-1-x;if(corner&2)y=h-1-y;if(!vertical){if(zigzag&&(y&1))x=w-1-x;return y*w+x}if(zigzag&&(x&1))y=h-1-y;return x*h+y}
function matrixPreviewIndex(x,y,g,wiring){
 const tile=matrixRectIndex(Math.floor(x/g.panelWidth),Math.floor(y/g.panelHeight),g.width/g.panelWidth,g.height/g.panelHeight,g.tileCorner,g.tileVertical,g.tileZigzag);
 let px=x%g.panelWidth,py=y%g.panelHeight,w=g.panelWidth,h=g.panelHeight;
 const turn=(Number((g.rotations||'')[tile]||0)+(g.alternateRotate&&(tile&1)?2:0))%4;
 if(turn===1){[px,py]=[py,w-1-px];[w,h]=[h,w]}else if(turn===2){px=w-1-px;py=h-1-py}else if(turn===3){[px,py]=[h-1-py,px];[w,h]=[h,w]}
 return tile*g.panelWidth*g.panelHeight+matrixRectIndex(px,py,w,h,wiring.corner,wiring.vertical,wiring.zigzag);
}
function selectMatrixModule(){document.getElementById('mxRotation').value=matrixRotations[Number(document.getElementById('mxModule').value)]||'0'}
function rotateMatrixModule(){const index=Number(document.getElementById('mxModule').value),turn=document.getElementById('mxRotation').value;if(!Number.isInteger(index)||index<0||index>=matrixRotations.length||! /^[0-3]$/.test(turn))return;matrixRotations=matrixRotations.slice(0,index)+turn+matrixRotations.slice(index+1);previewMatrix()}
function previewMatrix(){
 const g=matrixDraft(),hint=document.getElementById('matrixHint'),button=document.getElementById('saveMatrixButton');
 const valid=validMatrixDraft(g);button.disabled=matrixBusy||!matrixLoaded||!valid;
 const canvas=document.getElementById('matrixPreview');canvas.hidden=!valid;
 if(!valid){hint.textContent='Breite und Höhe jeweils 8–32, insgesamt höchstens 512 LEDs. Die Modulmaße müssen die Gesamtmaße ohne Rest teilen.';return}
 const count=g.width*g.height/(g.panelWidth*g.panelHeight),module=document.getElementById('mxModule');
 matrixRotations=matrixRotations.slice(0,count).padEnd(count,'0');g.rotations=matrixRotations;
 if(module.dataset.count!==`${count}:${g.panelWidth*g.panelHeight}`){const old=module.value;module.innerHTML=Array.from({length:count},(_,i)=>`<option value="${i}">Modul ${i+1} · LEDs ${i*g.panelWidth*g.panelHeight}–${(i+1)*g.panelWidth*g.panelHeight-1}</option>`).join('');module.value=/^[0-9]+$/.test(old)&&Number(old)<count?old:'0';module.dataset.count=`${count}:${g.panelWidth*g.panelHeight}`}selectMatrixModule();
 hint.textContent=`${g.width} × ${g.height} = ${g.width*g.height} LEDs · ${g.width/g.panelWidth} × ${g.height/g.panelHeight} Module. Vorschau der Eingaben; noch nicht gespeichert. Grün: erste LED, rot: letzte LED.`;
 canvas.width=g.width*16;canvas.height=g.height*16;const ctx=canvas.getContext('2d'),wire={corner:Number(document.getElementById('corner').value),vertical:Number(document.getElementById('vertical').value),zigzag:Number(document.getElementById('zigzag').value)};
 ctx.font='9px monospace';ctx.textAlign='center';ctx.textBaseline='middle';
 for(let y=0;y<g.height;y++)for(let x=0;x<g.width;x++){const index=matrixPreviewIndex(x,y,g,wire),tile=Math.floor(index/(g.panelWidth*g.panelHeight));ctx.fillStyle=index===0?'#168047':index===g.width*g.height-1?'#bd3448':tile%2?'#253f65':'#172b4c';ctx.fillRect(x*16,y*16,15,15);ctx.fillStyle='#fff';ctx.fillText(String(index),x*16+7,y*16+8)}
}
function matrixPreset(value){
 const presets={original:[20,15,20,15],horizontal:[32,16,16,16],strips:[32,16,32,8],portrait:[16,32,16,16]};const values=presets[value];if(!values)return;matrixRotations='';
 for(const [i,key] of ['width','height','panelWidth','panelHeight'].entries())document.getElementById(matrixFields[key]).value=String(values[i]);
 for(const key of ['tileCorner','tileVertical','tileZigzag','alternateRotate']){const el=document.getElementById(matrixFields[key]);if(el.type==='checkbox')el.checked=false;else el.value='0'}previewMatrix();
}
async function loadMatrix(){
 const message=document.getElementById('matrixMessage');
 try{const d=await readJson('/api/matrix');if(!validMatrixDraft(d.geometry))throw chaosFailure('HTTP_JSON');for(const [key,id] of Object.entries(matrixFields)){const el=document.getElementById(id);if(el.type==='checkbox')el.checked=!!d.geometry[key];else el.value=String(d.geometry[key])}
 matrixRotations=d.geometry.rotations||'';matrixLoaded=!!d.storageReady;document.getElementById('matrixActive').textContent=`Aktiv: ${d.geometry.width} × ${d.geometry.height} (${d.geometry.width*d.geometry.height} LEDs), Module ${d.geometry.panelWidth} × ${d.geometry.panelHeight}.`;
 message.textContent=!d.storageReady?'Datenspeicher vor dem Speichern bewusst einrichten.':/^FS-[0-9]{3}$/.test(d.configError||'')?chaosMessage(chaosFailure(d.configError),'Matrixkonfiguration konnte nicht geladen werden.'):'';previewMatrix();
 }catch(error){matrixLoaded=false;message.textContent=chaosMessage(error,'Matrixkonfiguration konnte nicht geladen werden.');document.getElementById('saveMatrixButton').disabled=true}
}
async function reconnectMatrix(message=document.getElementById('matrixMessage')){
 const deadline=Date.now()+60000;
 while(Date.now()<deadline){await new Promise(r=>setTimeout(r,1500));try{const options={cache:'no-store',credentials:'same-origin'};if(typeof AbortSignal!=='undefined'&&AbortSignal.timeout)options.signal=AbortSignal.timeout(3000);const r=await fetch('/api/session',options);if(r.ok||r.status===401){if(r.status===401)chaosCarryRestartLogin({requiresLogin:true});else try{chaosCarryRestartLogin(await r.json())}catch(_){}if(location.pathname==='/')location.reload();else location.replace('/#system');return}}catch(_){}}
 globalThis.chaosUpdateRebooting=false;matrixBusy=false;previewMatrix();message.textContent=chaosMessage(chaosFailure('HTTP_TIMEOUT'),'Neustart noch nicht erreichbar. Uhradresse erneut öffnen.');
}
async function saveMatrix(){
 if(matrixBusy||!matrixLoaded)return;const g=matrixDraft(),message=document.getElementById('matrixMessage');if(!validMatrixDraft(g)){previewMatrix();return}
 if(!confirm('Matrixgröße und Modulanordnung speichern? Bei Änderung startet die Uhr neu. Pixelverdrahtung separat mit „Matrixverdrahtung speichern“ übernehmen.'))return;
 matrixBusy=true;previewMatrix();let restarting=false;
 try{const {token}=await readJson('/api/session');const r=await chaosFetch('/api/matrix',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded','X-CSRF-Token':token},body:new URLSearchParams(g)});const result=await chaosJson(r);restarting=result.restarting===true;message.textContent=restarting?'Gespeichert. Die Uhr startet neu und die Seite verbindet sich wieder.':'Matrixkonfiguration bereits aktiv.';if(restarting){globalThis.chaosUpdateRebooting=true;reconnectMatrix()}}
 catch(error){message.textContent=chaosMessage(error,'Matrixkonfiguration konnte nicht gespeichert werden.')}
 finally{if(!restarting){matrixBusy=false;previewMatrix()}}
}
for(const id of [...Object.values(matrixFields),'corner','vertical','zigzag'])document.getElementById(id)?.addEventListener('change',previewMatrix);
if(document.getElementById('matrixPanel')?.hidden===false&&typeof chaosAdmin!=='undefined'&&chaosAdmin.active)loadMatrix();
)MATRIXJS";
