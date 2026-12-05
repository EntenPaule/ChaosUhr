const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),assert=require('node:assert/strict');
const html=fs.readFileSync(path.join(__dirname,'../src/main.cpp'),'utf8'),script=html.match(/<script>([\s\S]*?)<\/script>/)[1].replace(/chaosSessionStart\(load\);\s*$/,'');
function fixture(){
 const nodes={},posts=[];let fail=false;
 class Element{
  constructor(){this.children=[];this.value='';this.checked=false;this.disabled=false;this.hidden=false;this.textContent='';}
  set id(v){this._id=v;nodes[v]=this}get id(){return this._id}
  append(...items){this.children.push(...items)}replaceChildren(){this.children=[]}addEventListener(){}
 }
 for(const match of html.matchAll(/\bid="([^"]+)"/g)){const node=new Element();node.id=match[1]}
 const names=['clock','date','seconds','weather','temperature','humidity','sensor0','sensor1','sensor2','sensor3'];
 const saved=Object.fromEntries(names.map(k=>[k,'auto'])),defaults=Object.fromEntries(names.map(k=>[k,'#00b4f0']));
 const response=(status,data)=>({ok:status===200,status,json:async()=>data});
 const context={document:{getElementById:id=>nodes[id]||null,createElement:()=>new Element()},URLSearchParams,setTimeout:()=>0,confirm:()=>true,fetch:async(url,options={})=>{
  if(url==='/api/session')return response(200,{token:'synthetic-csrf'});
  if(url==='/api/colors'){
   if(options.method==='POST'){
    const values=Object.fromEntries(options.body);posts.push(values);assert.equal(options.headers['X-CSRF-Token'],'synthetic-csrf');
    if(fail)return response(507,{code:'FS-007'});Object.assign(saved,values);return response(200,{ok:true});
   }
   return response(200,{storageReady:true,colors:{...saved},defaults,configError:''});
  }
  if(url==='/api/mqtt')return response(200,{enabled:false,storageReady:true,sensors:[{topic:'house/room',label:'Zimmer',unit:'C'}]});
  throw Error('Unexpected mocked route');
 }};
 vm.createContext(context);vm.runInContext(require('./shared_error_script')(),context);vm.runInContext(script,context);
 return {context,nodes,posts,saved,setFail(){fail=true}};
}
(async()=>{
 const a=fixture();await a.context.loadColors();await a.context.loadMqtt();assert(!a.nodes.saveColors.disabled&&a.nodes['color-clock'].disabled);
 a.nodes['color-auto-clock'].checked=false;a.nodes['color-auto-clock'].onchange();a.nodes['color-clock'].value='#ff00ff';a.nodes['color-clock'].oninput();
 a.nodes['color-auto-sensor0'].checked=false;a.nodes['color-auto-sensor0'].onchange();a.nodes['color-sensor0'].value='#000000';a.nodes['color-sensor0'].oninput();
 assert.equal(a.saved.clock,'auto');assert.equal(a.posts.length,0);await a.context.loadMqtt();assert.equal(a.nodes['color-sensor0'].value,'#000000');
 await a.context.saveColors();assert.equal(a.posts.length,1);assert.equal(Object.keys(a.posts[0]).length,10);assert.equal(a.saved.clock,'#ff00ff');assert.equal(a.saved.sensor0,'#000000');
 a.nodes['color-auto-clock'].checked=true;a.nodes['color-auto-clock'].onchange();await a.context.saveColors();assert.equal(a.saved.clock,'auto');assert.equal(a.saved.sensor0,'#000000');
 a.nodes['color-auto-clock'].checked=false;a.nodes['color-auto-clock'].onchange();a.nodes['color-clock'].value='#1000000';a.nodes['color-clock'].oninput();await a.context.saveColors();assert.equal(a.posts.length,2);
 const b=fixture();await b.context.loadColors();b.nodes['color-auto-date'].checked=false;b.nodes['color-auto-date'].onchange();b.setFail();await b.context.saveColors();assert.equal(b.saved.date,'auto');assert(!/FS-\d/.test(b.nodes.colorMessage.textContent));
 console.log('PASS color GUI: native pickers/default toggle, all ten independent regions, sensor integration, drafts preserved on MQTT refresh, explicit-only writes, validation and short storage-failure feedback');
})().catch(error=>{console.error(error);process.exitCode=1});
