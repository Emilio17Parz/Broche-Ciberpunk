const fs=require('node:fs'),assert=require('node:assert/strict');
const read=p=>fs.readFileSync(p,'utf8').replaceAll('\r\n','\n');
const web=read('docs/index.html'),pico=read('firmware/pico/pico.ino'),c3=read('firmware/esp32/esp32.ino');
const config=read('firmware/common/config.h'),net=read('firmware/pico/net.h');
for(const chip of ['pico','esp32'])assert.equal(config,read('firmware/'+chip+'/config.h'));
assert.equal(web,read('CyberClip-Studio-editor.html'));
const gz=read('firmware/pico/web_page.h').match(/WEB_PAGE_GZ\[\] = \{([\d,]+)\}/)[1].split(',').map(Number);
assert.equal(require('node:zlib').gunzipSync(Buffer.from(gz)).toString('utf8'),web);
assert.equal(web,read('firmware/esp32/web_page.h').split('R"CYBERCLIP(')[1].split(')CYBERCLIP"')[0]);
new Function(web.slice(web.indexOf('<script>')+8,web.indexOf('</script>'))); // editor script must parse
// Nested mix() must stay parseable by rgb(), or twice-mixed colours render black in the preview.
const mixJs=new Function(web.match(/function rgb[^\n]*/)[0]+web.match(/function mix[^\n]*/)[0]+';return mix')();
assert.equal(mixJs(mixJs('#ff0000','#0000ff',128),'#000000',255),'#80007f');
// Baked sprite slots are shared by all scenes; a scene change must drop them.
assert.match(pico,/if\(s!=baked\)\{baked=s;resetBakes\(\);\}/);
const scenes=[...web.matchAll(/^\{id:'(\w+)'/gm)].map(m=>m[1]);
assert.equal(new Set(scenes).size,17);
assert.deepEqual(scenes.sort(),JSON.parse('['+config.match(/clipScenes\[\]=\{([^}]+)\}/)[1]+']').sort());
let max=0;
for(const scene of scenes){
  assert.ok(pico.includes('s=="'+scene+'"'),scene);
  assert.ok(web.includes("case '"+scene+"'")||scene==='text',scene);
  for(const ch of ['"','\\','~']){
    const cfg={v:1,scene,text:ch.repeat(40),fg:'#ff00ff',bg:'#112233',motion:'scroll',speed:10,brightness:100,size:3,rotate:1,border:1,bold:1,eco:1,layout:'both',font:'serif'};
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
// Pico drives the C3 factory ESP-AT firmware (LilyGO esp_at_port.py wiring); the C3 flash is not written.
assert.match(net,/at.setTX\(8\);at.setRX\(9\);at.setCTS\(10\);at.setRTS\(11\)/);
assert.match(net,/at.begin\(115200\)/);
assert.ok(net.indexOf('AT+SYSSTORE=0')<net.indexOf('AT+CWMODE=2'));
assert.match(net,/header\(head,"x-clip-token"\)!=token/);
assert.ok(net.indexOf('pendingState=1')<net.indexOf('json(l,200,R"({"ok":true})")'));
assert.match(pico,/memcmp\(&_EEPROM_start,&st,sizeof st\)/);
assert.match(pico,/void setup1\(\)\{while\(!Net::bootDone\)/);
assert.match(c3,/picoUart.begin\(ClipBoard::baud,SERIAL_8N1,ClipBoard::c3Rx,ClipBoard::c3Tx\)/);
assert.match(c3,/id->valuedouble==waitingID/);
assert.ok(c3.indexOf('if(!sendConfig(desired))')<c3.indexOf('prefs.putString("config"'));
assert.match(c3,/prefs.getString\("config",""\)!=encoded/);
assert.match(c3,/parseConfig\(raw,current\)/);
console.log('PASS static contract, '+scenes.length+' scenes, synchronized assets, longest sampled UART packet including LF',max);
