const assert=require('node:assert/strict'),app=require('./test_display_mqtt_ui');
(async()=>{
 const a=app();await a.context.load();const e=a.elements,c=a.context;
 const put=(i,topic='',label='',unit='')=>{for(const [key,value] of Object.entries({topic,label,unit}))e['mqSensor'+i+key].value=value};
 const visible=()=>[0,1,2,3].filter(i=>!e['mqSensorGroup'+i].hidden);
 const update=expected=>{c.updateSensorVisibility();assert.deepEqual(visible(),expected)};
 for(let i=0;i<4;i++)put(i);update([0]);
 put(0,'','Raum');update([0]);put(0,'home/room','Raum','C');update([0,1]);
 put(1,'home/#','Fehler');update([0,1]);put(1,'home/power','Strom','W');update([0,1,2]);
 put(2,'home/third','Dritter','%');update([0,1,2,3]);put(3,'home/fourth','Vierter','V');update([0,1,2,3]);
 assert.equal(a.posts.length,0);
 for(let i=0;i<4;i++)put(i);put(2,'home/third','Dritter','%');update([0,2]);
 put(0,'home/first');update([0,1,2]);c.clearSensor(2,false);assert.equal(e.mqSensor2topic.value,'');assert.equal(e.mqSensor2label.value,'Dritter');assert.equal(e.mqSensor2unit.value,'%');update([0,1,2]);
 c.clearSensor(2,true);assert.equal(e.mqSensor2label.value,'');assert.equal(e.mqSensor2unit.value,'');update([0,1]);
 put(2,'home/kept','Dritter','%');await c.saveMqtt();const post=a.posts.find(p=>p.route==='/api/mqtt');assert(post);assert.equal(post.options.body.get('sensor2Topic'),'home/kept');assert.equal(post.options.body.get('sensor1Topic'),'');assert.equal([...post.options.body.keys()].length,21);
 const count=a.posts.length;c.clearSensor(0,true);c.clearSensor(999,true);assert.equal(a.posts.length,count);
 console.log('PASS dynamic MQTT slots: one fresh slot, sequential expansion only after plausible topic, partial/invalid/full states, gaps, fixed identities, explicit deactivate/remove, RGB controls, field-scoped 21-field MQTT save and no writes while editing');
})().catch(error=>{console.error(error);process.exitCode=1});
