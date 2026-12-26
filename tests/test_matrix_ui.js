const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),assert=require('node:assert/strict');
const source=fs.readFileSync(path.join(__dirname,'../include/matrix_ui.h'),'utf8').match(/R"MATRIXJS\(([\s\S]*?)\)MATRIXJS"/)[1];
const elements={},posts=[];let failure=false;
const defaultGeometry={width:20,height:15,panelWidth:20,panelHeight:15,tileCorner:0,tileVertical:0,tileZigzag:0,alternateRotate:0,scale:0};
function node(){return {type:'number',value:'0',hidden:true,disabled:false,textContent:'',dataset:{},addEventListener(){},getContext:()=>({fillRect(){},fillText(){}})}}
const document={getElementById:id=>elements[id]??=node()};for(const id of ['mxTileZigzag','mxAlternate'])document.getElementById(id).type='checkbox';
const context={document,URLSearchParams,confirm:()=>true,readJson:async(url)=>url==='/api/session'?{token:'fixture-matrix-token'}:{storageReady:true,geometry:defaultGeometry},fetch:async(url,options)=>{posts.push({url,options});return {ok:!failure,status:failure?507:200,json:async()=>failure?{code:'FS-007',message:'Umbenennen fehlgeschlagen',details:'Fixture rename failure',action:'Erneut versuchen'}:{ok:true,restarting:false}}}};
vm.createContext(context);vm.runInContext(require('./shared_error_script')(),context);vm.runInContext(source,context);
(async()=>{
 await context.loadMatrix();assert.equal(elements.saveMatrixButton.disabled,false);assert.match(elements.matrixActive.textContent,/20 × 15/);context.matrixPreset('horizontal');assert.match(elements.matrixHint.textContent,/32 × 16 = 512/);assert.match(elements.matrixActive.textContent,/20 × 15/,'Preview must not pretend to be active');assert.equal(posts.length,0);
 elements.mxModule.value='1';context.selectMatrixModule();elements.mxRotation.value='1';context.rotateMatrixModule();assert.equal(context.matrixDraft().rotations,'01');
 const g=context.matrixDraft();assert(context.validMatrixDraft(g));const seen=new Set();for(let y=0;y<16;y++)for(let x=0;x<32;x++)seen.add(context.matrixPreviewIndex(x,y,g,{corner:0,vertical:0,zigzag:1}));assert.equal(seen.size,512);assert.equal(context.matrixPreviewIndex(16,0,g,{corner:0,vertical:0,zigzag:1}),511);
 elements.mxHeight.value='32';context.previewMatrix();assert(elements.saveMatrixButton.disabled);assert.equal(posts.length,0);context.matrixPreset('strips');assert.equal(elements.mxPanelWidth.value,'32');assert.equal(elements.mxPanelHeight.value,'8');
 await context.saveMatrix();assert.equal(posts.length,1);assert.equal(posts[0].url,'/api/matrix');assert.equal(posts[0].options.headers['X-CSRF-Token'],'fixture-matrix-token');assert.equal(posts[0].options.body.get('width'),'32');assert.equal([...posts[0].options.body].length,10);
 failure=true;await context.saveMatrix();assert.match(elements.matrixMessage.textContent,/nicht gespeichert/);assert.match(elements.browserDiagnostics.textContent,/FS-007/);assert(!elements.matrixMessage.textContent.includes('FS-007'));assert.equal(elements.saveMatrixButton.disabled,false);
 context.matrixPreset('portrait');assert.equal(elements.mxWidth.value,'16');assert.equal(elements.mxHeight.value,'32');assert(context.validMatrixDraft(context.matrixDraft()));
 for(const [turn,index] of [[0,256],[1,496],[2,511],[3,271]]){elements.mxModule.value='1';elements.mxRotation.value=String(turn);context.rotateMatrixModule();const draft=context.matrixDraft();assert.equal(context.matrixPreviewIndex(0,16,draft,{corner:0,vertical:0,zigzag:0}),index)}
 console.log('PASS matrix GUI: presets/strict bounds/tile preview, no input writes, saved vs draft state, explicit CSRF save and concise failures with central diagnostics');
})().catch(error=>{console.error(error);process.exitCode=1});
