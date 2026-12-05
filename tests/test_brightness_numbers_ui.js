const assert=require('node:assert/strict'),app=require('./test_display_mqtt_ui');
(async()=>{
 const a=app();await a.context.load();const e=a.elements,c=a.context;
 let validity='';e.brightnessNumber.setCustomValidity=message=>validity=message;e.brightnessNumber.value='';c.syncBrightnessInput('brightness','number');assert(validity);c.setBrightnessInputs();assert.equal(validity,'');
 assert.equal(Number(e.brightnessNumber.value),Number(e.brightness.value));assert.equal(Number(e.nightBrightnessNumber.value),Number(e.nightBrightness.value));
 for(const key of ['brightness','nightBrightness']){
  e[key].value='60';c.syncBrightnessInput(key,'slider');assert.equal(e[key+'Number'].value,'60');
  e[key+'Number'].value='17';c.syncBrightnessInput(key,'number');assert.equal(e[key].value,'17');
 }
 assert.equal(a.posts.length,0);
 const count=a.posts.length;
 for(const bad of ['','0','101','1.5','1e2','-1','NaN']){
  e.brightnessNumber.value=bad;c.syncBrightnessInput('brightness','number');assert.equal(e.brightness.value,'17');await c.saveBrightnessPolicy();assert.equal(a.posts.length,count);
 }
 e.brightnessNumber.value='100';c.syncBrightnessInput('brightness','number');await c.saveBrightnessPolicy();assert.equal(a.posts.length,count+2);assert.equal(a.posts[count].options.body.get('brightness'),'100');
 c.applyBrightnessPolicy({nightLedsOff:true,mqttBrightness:true,source:'Nachtabschaltung',percent:0,mqttValue:20});assert(e.nightBrightness.disabled&&e.nightBrightnessNumber.disabled);assert.equal(e.nightBrightnessNumber.value,'17');
 await c.refreshBrightnessStatus();assert.equal(e.brightnessNumber.value,'100');
 console.log('PASS numeric brightness GUI: loaded/importable values, two-way sync, no writes on input, invalid drafts block saves, saved values not overwritten by status, night-off disables both controls');
})().catch(error=>{console.error(error);process.exitCode=1});
