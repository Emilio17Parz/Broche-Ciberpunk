// Simulates DOM and ESP32 API; uses a real Canvas renderer. Not a browser integration test.
const fs = require('node:fs'), vm=require('node:vm'), assert=require('node:assert/strict');
const {createCanvas}=require('@napi-rs/canvas');
const html=fs.readFileSync(require('node:path').join(__dirname,'../docs/index.html'),'utf8');
const js=html.split('<script>')[1].split('</script>')[0];
const elements=new Map(); let pendingFrames=[],requests=[],downloads=[],statusReady=true,failApply=false;
class El {constructor(){this.value='';this.style={};this.children=[];this.listeners={};this.disabled=false;this.attrs={};this.classList={toggle:(c,v)=>{this.selected=v}};}
 append(...kids){this.children.push(...kids)} addEventListener(n,f){this.listeners[n]=f} setAttribute(n,v){this.attrs[n]=v} click(){return this.onclick?.()} }
const realCanvas=createCanvas(240,135);
const document={getElementById(id){if(!elements.has(id)){const e=new El();if(id==='screen')e.getContext=(...a)=>realCanvas.getContext(...a);elements.set(id,e);}return elements.get(id)},createElement(){return new El()},createTextNode(s){return s}};
const base={v:1,scene:'stars',text:'HOLA',fg:'#fff0a5',bg:'#141331',speed:5,brightness:40,size:2,motion:'scroll',rotate:0};
const context={console,document,performance:{now:()=>100},location:{hostname:'192.168.4.1'},AbortSignal,Blob,JSON,URL:{createObjectURL:(v)=>{downloads.push(v);return 'test:'},revokeObjectURL(){}},setTimeout(){},setInterval(){},requestAnimationFrame(cb){pendingFrames.push(cb)},fetch:async (url,opts)=>{requests.push({url,opts});return url==='/api/status'?{ok:true,json:async()=>({token:'test-token',displayReady:statusReady,config:base})}:{ok:!failApply,json:async()=>failApply?{error:'No confirmado'}:{ok:true}}}};
vm.createContext(context);vm.runInContext(js,context);
const el=(id)=>document.getElementById(id);
const run=(s)=>vm.runInContext(s,context);
(async()=>{
 await new Promise(r=>setImmediate(r));
 assert.equal(el('apply').disabled,false);assert.equal(el('message').value,'HOLA');
 assert.equal(el('library').children.length,14);
 for(let i=0;i<14;i++){
   el('library').children[i].click();
   assert.equal(el('library').children.filter(x=>x.selected).length,1);
   pendingFrames.shift()(1000+i*123);
   assert.equal(realCanvas.getContext('2d').getImageData(0,0,1,1).data[3],255);
 }
 el('message').value='¡Hola corazón!';el('message').listeners.input();el('message').listeners.change();
 assert.equal(el('message').value,'?Hola corazon!');
 el('speed').value='8';el('speed').listeners.input();assert.equal(run('cfg.speed'),8);
 el('size').value='3';el('size').listeners.input();
 el('pause').click();assert.equal(el('pause').textContent,'Continuar');el('pause').click();
 el('export').click();const exported=JSON.parse(await downloads[0].text());assert.equal(exported.scene,'text');assert.equal(exported.speed,8);assert.equal(exported.size,3);
 el('file').files=[{size:250,text:async()=>JSON.stringify(base)}];await el('file').onchange();assert.equal(el('message').value,'HOLA');
 el('file').files=[{size:250,text:async()=>JSON.stringify({...base,speed:99})}];await el('file').onchange();assert.match(el('feedback').textContent,/no válida/);
 el('message').value='REGALO';el('message').listeners.input();await el('apply').click();
 assert.equal(JSON.parse(requests.at(-1).opts.body).text,'REGALO');assert.equal(requests.at(-1).opts.headers['X-Clip-Token'],'test-token');assert.match(el('feedback').textContent,/confirmada/);
 failApply=true;await el('apply').click();assert.match(el('feedback').textContent,/No se pudo confirmar/);
 statusReady=false;await el('reconnect').click();assert.equal(el('apply').disabled,true);
 assert.throws(()=>run('normalize({...defaults,scene:"invalid"})'));
 assert.throws(()=>run('normalize({...defaults,fg:"oops"})'));
 assert.throws(()=>run('normalize({...defaults,rotate:4})'));
 assert.equal(run('normalize({...defaults,text:"a".repeat(100)}).text.length'),40);
 console.log('PASS: 14 canvas scenes, validation, text, sliders, pause, import/export, simulated device connection, POST token, error/offline handling.');
})().catch(e=>{console.error(e);process.exit(1)})
