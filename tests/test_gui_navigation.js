const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),assert=require('node:assert/strict');
const html=fs.readFileSync(path.join(__dirname,'../src/main.cpp'),'utf8'),source=html.match(/<script>([\s\S]*?)<\/script>/)[1].replace(/chaosSessionStart\(load\);\s*$/,'');
const elements={},listeners={},storage=new Map(),pages=['overview','display','mqtt','weather','network','system'];let requests=0;
function node(){const classes=new Set();return {value:'',checked:false,hidden:false,textContent:'',dataset:{},attrs:{},events:{},classList:{toggle:(key,on)=>on?classes.add(key):classes.delete(key),contains:key=>classes.has(key)},setAttribute(key,value){this.attrs[key]=value},removeAttribute(key){delete this.attrs[key]},addEventListener(key,fn){this.events[key]=fn},querySelector(){return null},scrollIntoView(){}}}
const panes=pages.map(key=>{const n=node();n.dataset.guiPage=key;return n}),buttons=pages.map(key=>{const n=node();n.dataset.guiTarget=key;return n});
const document={getElementById:id=>elements[id]??=node(),documentElement:{dataset:{}},querySelectorAll:query=>query==='[data-gui-page]'?panes:query==='[data-gui-target]'?buttons:[],addEventListener:(key,fn)=>listeners[key]=fn};
const context={document,localStorage:{getItem:key=>storage.get(key),setItem:(key,value)=>storage.set(key,value)},history:{replaceState(){}},location:{pathname:'/',hash:''},fetch:async()=>{requests++;throw Error('Navigation must not fetch')}};
vm.createContext(context);vm.runInContext(require('./shared_error_script')(),context);vm.runInContext(source,context);
assert.equal(panes.filter(p=>!p.hidden).length,1);assert(!panes[0].hidden);
elements.mqHost=document.getElementById('mqHost');elements.mqHost.value='unsaved.example.test';elements.brightness=document.getElementById('brightness');elements.brightness.value='37';
context.setNavigation(true);assert(elements.navSidebar.classList.contains('open'));assert.equal(elements.navToggle.attrs['aria-expanded'],'true');
buttons[2].events.click();assert(!panes[2].hidden);assert(elements.navBackdrop.hidden&&!elements.navSidebar.classList.contains('open'));
for(const key of pages){context.showSection(key);assert.equal(panes.filter(p=>!p.hidden).length,1)}
assert.equal(elements.mqHost.value,'unsaved.example.test');assert.equal(elements.brightness.value,'37');assert.equal(requests,0);
context.setNavigation(true);listeners.keydown({key:'Escape'});assert(elements.navBackdrop.hidden);
context.toggleTheme();assert.equal(document.documentElement.dataset.theme,'light');context.toggleTheme();assert.equal(document.documentElement.dataset.theme,'dark');assert.deepEqual([...storage.keys()],['chaosuhrTheme']);
const prior=panes.findIndex(p=>!p.hidden);context.showSection('__proto__');assert.equal(panes.findIndex(p=>!p.hidden),prior);
console.log('PASS GUI navigation: six sections, one visible, hamburger closes after selection/Escape, themes, no requests or lost drafts and no credential persistence');
