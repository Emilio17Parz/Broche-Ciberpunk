const fs=require('node:fs'),assert=require('node:assert/strict');
const read=p=>fs.readFileSync(p,'utf8').replaceAll('\r\n','\n');
const web=read('docs/index.html'),pico=read('firmware/pico/pico.ino'),c3=read('firmware/esp32/esp32.ino');
const config=read('firmware/common/config.h');
for(const chip of ['pico','esp32'])assert.equal(config,read('firmware/'+chip+'/config.h'));
assert.equal(web,read('CyberClip-Studio-editor.html'));
assert.equal(web,read('firmware/esp32/web_page.h').split('R"CYBERCLIP(')[1].split(')CYBERCLIP"')[0]);
const scenes=[...web.matchAll(/^\{id:'(\w+)'/gm)].map(m=>m[1]);
assert.equal(new Set(scenes).size,14);
assert.deepEqual(scenes.sort(),JSON.parse('['+config.match(/clipScenes\[\]=\{([^}]+)\}/)[1]+']').sort());
let max=0;
for(const scene of scenes){
  assert.ok(pico.includes('s=="'+scene+'"'),scene);
  assert.ok(web.includes("case '"+scene+"'")||scene==='text',scene);
  for(const ch of ['"','\\','~']){
    const cfg={v:1,scene,text:ch.repeat(40),fg:'#ff00ff',bg:'#112233',motion:'scroll',speed:10,brightness:100,size:3,rotate:1,border:1,bold:1,eco:1};
    const encoded=JSON.stringify(cfg);
    assert.ok(Buffer.byteLength(encoded)<384);
    const frame=JSON.stringify({type:'config',id:4294967295,config:cfg})+'\n';
    max=Math.max(max,Buffer.byteLength(frame));
    assert.deepEqual(JSON.parse(frame).config,cfg);
  }
}
assert.ok(max<=768);
assert.match(config,/baud=38400/);
assert.match(config,/picoTx=8,picoRx=9,c3Tx=7,c3Rx=6/);
assert.match(pico,/Serial2.begin\(ClipBoard::baud\)/);
assert.match(c3,/picoUart.begin\(ClipBoard::baud,SERIAL_8N1,ClipBoard::c3Rx,ClipBoard::c3Tx\)/);
assert.match(c3,/id->valuedouble==waitingID/);
assert.ok(c3.indexOf('if(!sendConfig(desired))')<c3.indexOf('prefs.putString("config"'));
assert.match(c3,/prefs.getString\("config",""\)!=encoded/);
assert.match(c3,/parseConfig\(raw,current\)/);
console.log('PASS static contract, 14 scenes, synchronized assets, longest sampled UART packet including LF',max);
