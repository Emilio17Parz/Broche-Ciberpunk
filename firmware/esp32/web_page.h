#pragma once
#include <pgmspace.h>
static const char WEB_PAGE[] PROGMEM = R"CYBERCLIP(<!doctype html>
<html lang="es">
<head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="color-scheme" content="dark">
<title>CyberClip Studio</title>
<style>
:root{--bg:#111013;--panel:#1b191e;--line:#332f38;--muted:#a5a0ae;--pink:#ff73c9;--white:#f7f4f9;--accent:#b5a2ff}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--white);font:15px system-ui,-apple-system,BlinkMacSystemFont,sans-serif}button,input,select{font:inherit}button{cursor:pointer}header{max-width:1160px;margin:auto;padding:22px 24px;border-bottom:1px solid var(--line);display:flex;justify-content:space-between;align-items:center;gap:16px}header h1{font-size:23px;margin:0;letter-spacing:-.9px}.logo{color:var(--pink)}.brand small{color:var(--muted);display:block;font-size:12px;margin-top:3px}.status{display:flex;gap:7px;align-items:center;font-size:12px;color:var(--muted)}.dot{width:8px;height:8px;border-radius:50%;background:#a5a0ae}.dot.online{background:#54e4a1}.dot.offline{background:#ffb76c}main{max-width:1160px;padding:24px;margin:auto;display:grid;grid-template-columns: minmax(0,1.15fr) minmax(0,1fr);gap:20px}.panel{background:var(--panel);border:1px solid var(--line);border-radius:18px;padding:22px}.panel h2{font-size:18px;margin:0 0 15px}.preview{display:flex;flex-direction:column;gap:18px}.device{background:linear-gradient(145deg,#514952,#141317 45%,#27232b);padding:22px 18px;border:1px solid #6a606e;border-radius:24px;box-shadow:0 12px 25px #0006;max-width:480px;width:100%;margin:auto;position:relative}.device:after{content:"";display:block;position:absolute;width:10px;height:35px;border-radius:4px;background:#726c76;right:-7px;top:40%}canvas{display:block;width:100%;height:auto;aspect-ratio:240/135;image-rendering:pixelated;border-radius:8px;border:2px solid #000;box-shadow:0 0 8px #000;background:#000}.preview-meta{display:flex;justify-content:space-between;align-items:center;color:var(--muted);font-size:12px}.library{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:9px}.tile{min-height:76px;display:flex;flex-direction:column;align-items:flex-start;justify-content:space-between;border:1px solid var(--line);background:#25222a;color:var(--white);padding:12px;border-radius:12px;text-align:left;font-size:13px}.tile span{font-size:21px;line-height:1;color:var(--pink)}.tile:hover,.tile.selected{border-color:var(--pink);background:#372533}.tile.selected{box-shadow:0 0 0 1px var(--pink)}label{display:block;color:#c9c3d0;font-size:13px;margin:14px 0 6px}.fields{display:grid;grid-template-columns:1fr 1fr;gap:10px}input[type=text],select{width:100%;border:1px solid var(--line);border-radius:10px;padding:11px;background:#121115;color:var(--white)}input[type=color]{display:block;width:100%;height:42px;background:#121115;border:1px solid var(--line);padding:5px;border-radius:10px}input[type=range]{width:100%;accent-color:var(--pink)}.value{float:right;color:var(--white)}.actions{display:flex;flex-wrap:wrap;gap:9px;margin-top:20px}.btn{border:1px solid var(--line);color:var(--white);background:#27232b;border-radius:10px;padding:11px 15px;font-weight:650;font-size:13px}.primary{background:var(--pink);color:#231222;border-color:var(--pink);flex:1}.btn:disabled{opacity:.45;cursor:not-allowed}.hint{font-size:12px;color:var(--muted);line-height:1.55}.feedback{min-height:18px;margin:12px 0 0;color:var(--accent);font-size:13px}.note{margin:0 0 14px;line-height:1.5;color:var(--muted);font-size:13px}.bar{display:flex;align-items:center;justify-content:space-between;gap:12px}.mini{font-size:12px;padding:7px 10px}.separate{border-top:1px solid var(--line);margin-top:18px;padding-top:5px}footer{max-width:1160px;margin:auto;padding:0 24px 24px;color:var(--muted);font-size:12px}button:focus-visible,input:focus-visible,select:focus-visible{outline:2px solid var(--accent);outline-offset:2px}@media(max-width:760px){main{grid-template-columns:1fr;padding:14px;gap:12px}.panel{padding:16px}header{padding:16px 14px}footer{padding:0 14px 14px}.library{grid-template-columns:repeat(3,minmax(0,1fr))}}@media(max-width:365px){.library{grid-template-columns:repeat(2,minmax(0,1fr))}.fields{grid-template-columns:1fr}}
#art{display:block;width:100%;aspect-ratio:240/135;image-rendering:pixelated;touch-action:none;cursor:crosshair;border:1px solid var(--line)}
summary{cursor:pointer;padding:14px 0;color:var(--pink)}
.tile{overflow-wrap:anywhere}
</style>
</head>
<body>
<header><div class="brand"><h1><span class="logo">✦</span> CyberClip Studio</h1><small>Personaliza tu broche digital</small></div><div class="status"><span class="dot" id="dot"></span><span id="status">Modo editor</span></div></header>
<main>
<section class="panel preview"><div class="bar"><h2 style="margin:0">Vista previa</h2><button class="btn mini" id="pause">Pausar</button></div><div class="device"><canvas id="screen" width="240" height="135" aria-label="Vista previa aproximada de pantalla"></canvas></div><div class="preview-meta"><span id="presetName">Monster High · Gothic Pop</span><span>240 × 135 · TFT</span></div><div><h2>Biblioteca de animaciones</h2><div class="library" id="library"></div></div><p class="hint">La vista previa es una aproximación de la animación renderizada por el broche. No utiliza una transmisión de video.</p><details class="separate"><summary>Taller de píxeles · solo navegador</summary>
<p class="hint">Dibuja con el color principal. Importa PNG o GIF de hasta 512 KB y 480 × 270. Del GIF se utiliza el primer cuadro. Exporta el cuadro actual sin enviarlo a la placa.</p>
<canvas id="art" width="240" height="135" aria-label="Lienzo de dibujo local"></canvas>
<label for="artFile">Imagen local</label><input id="artFile" type="file" accept="image/png,image/gif">
<div class="actions"><button class="btn" id="cleanArt">Limpiar</button><button class="btn" id="saveArt">Guardar PNG</button></div><p class="hint" role="status" id="artStatus"></p></details></section>
<section class="panel"><h2>Personalización</h2><p class="note">Selecciona una animación y ajusta su apariencia. El broche conserva la última configuración guardada.</p><label for="message">Texto personalizado</label><input id="message" type="text" maxlength="40" autocomplete="off" placeholder="Escribe tu mensaje"><div class="fields"><div><label for="fg">Color principal</label><input id="fg" type="color"></div><div><label for="bg">Fondo</label><input id="bg" type="color"></div></div><label for="speed">Velocidad <span class="value" id="speedVal"></span></label><input id="speed" type="range" min="1" max="10"><label for="brightness">Brillo <span class="value" id="brightnessVal"></span></label><input id="brightness" type="range" min="5" max="100"><div class="fields"><div><label for="size">Tamaño de texto</label><select id="size"><option value="1">Pequeño</option><option value="2">Mediano</option><option value="3">Grande</option></select></div><div><label for="motion">Movimiento del texto</label><select id="motion"><option value="scroll">Desplazamiento</option><option value="fixed">Fijo</option><option value="blink">Parpadeo lento</option></select></div></div><div class="fields"><div><label for="layout">Composición</label><select id="layout"><option value="both">Animación + texto</option><option value="anim">Solo animación</option><option value="text">Solo texto</option></select></div><div><label for="font">Tipo de letra</label><select id="font"><option value="pixel">Pixel</option><option value="sans">Sans negrita</option><option value="serif">Serif negrita</option><option value="mono">Máquina de escribir</option><option value="retro">Retro mini</option></select></div></div><div class="fields"><div><label for="border">Marco</label><select id="border"><option value="0">Sin marco</option><option value="1">Línea fina</option></select></div><div><label for="bold">Grosor</label><select id="bold"><option value="0">Normal</option><option value="1">Gruesa</option></select></div></div><label for="eco">Consumo</label><select id="eco"><option value="0">Normal</option><option value="1">Ahorro · brillo máximo 20 % y menos cuadros</option></select><label for="rotate">Orientación</label><select id="rotate"><option value="0">Normal</option><option value="1">Invertida (180°)</option></select><div class="actions"><button class="btn primary" id="apply" disabled>Guardar en el broche</button><button class="btn" id="reset">Restablecer</button></div><p aria-live="polite" role="status" id="feedback" class="feedback"></p><div class="separate"><h2 style="margin:14px 0 4px">Mis configuraciones</h2><label for="profiles">Lista local · hasta 12 diseños</label>
<select id="profiles"><option>Lista vacía</option></select>
<div class="actions"><button class="btn" id="saveProfile">Añadir</button><button class="btn" id="restoreProfile">Cargar</button><button class="btn" id="removeProfile">Quitar</button><button class="btn" id="play">Reproducir aquí</button></div>
<p class="hint">Cada diseño se muestra 8 segundos en este navegador. Guarda el que elijas para enviarlo al broche.</p><p class="hint">Exporta la configuración del regalo o recupera un archivo guardado.</p><div class="actions" style="margin-top:10px"><button class="btn" id="export">Exportar JSON</button><button class="btn" id="import">Importar JSON</button><input type="file" id="file" accept=".json,application/json" hidden></div></div><div class="separate"><h2 style="margin:14px 0 4px">Conexión Wi-Fi</h2><p class="hint" id="help">Conéctate a la red del broche. Abre http://192.168.4.1 para controlarlo directamente. En GitHub Pages puedes editar y exportar sin placa.</p><div class="actions" style="margin-top:10px"><button class="btn" id="reconnect">Comprobar conexión</button><button class="btn" id="openLocal">Abrir panel del broche</button></div></div></section>
</main><footer>CyberClip Studio · Editor local · Sin cuenta ni servidor externo</footer>
<script>
'use strict';
const presets=[
{id:'gothic',layout:'both',name:'Monster High · Gothic Pop',icon:'♱',fg:'#ff6bbe',bg:'#200c29',text:'MONSTER HIGH'},
{id:'hearts',layout:'anim',name:'Corazones',icon:'♥',fg:'#ff5c9e',bg:'#210b18',text:'LOVE'},
{id:'stars',layout:'anim',name:'Estrellas',icon:'✦',fg:'#fff0a5',bg:'#141331',text:'STARGIRL'},
{id:'matrix',layout:'anim',name:'Matrix verde',icon:'⌘',fg:'#59ff87',bg:'#00150a',text:'SYSTEM ONLINE'},
{id:'glitch',layout:'anim',name:'Glitch cyber',icon:'▧',fg:'#61faff',bg:'#180c2b',text:'CYBER'},
{id:'butterfly',layout:'anim',name:'Mariposas',icon:'❋',fg:'#bda4ff',bg:'#17132f',text:'FLY'},
{id:'waves',layout:'anim',name:'Ondas neón',icon:'≈',fg:'#68d9ff',bg:'#0e1840',text:'VIBES'},
{id:'pixel',layout:'anim',name:'Pixel party',icon:'▦',fg:'#ff99df',bg:'#210b35',text:'LEVEL UP'},
{id:'pink',layout:'anim',name:'Glitch rosa',icon:'◩',fg:'#ff409b',bg:'#28072a',text:'PINK NOISE'},
{id:'bats',layout:'anim',name:'Murciélagos',icon:'⋎',fg:'#d783ff',bg:'#190a28',text:'AFTER DARK'},
{id:'moon',layout:'anim',name:'Luna',icon:'☾',fg:'#fff1c9',bg:'#16214b',text:'MOONLIGHT'},
{id:'sakura',layout:'anim',name:'Sakura',icon:'✿',fg:'#ffbada',bg:'#42243d',text:'HANAMI'},
{id:'retro',layout:'anim',name:'Juego retro',icon:'▣',fg:'#67ffcd',bg:'#11183a',text:'HIGH SCORE'},
{id:'donut',layout:'anim',name:'Dona ASCII 3D',icon:'@',fg:'#ff9de2',bg:'#12061f',text:'SPIN'},
{id:'fire',layout:'anim',name:'Fuego ASCII',icon:'#',fg:'#ff7a2f',bg:'#140404',text:'ON FIRE'},
{id:'plasma',layout:'anim',name:'Plasma ASCII',icon:'%',fg:'#7dfcff',bg:'#1a0630',text:'DREAMY'},
{id:'text',layout:'text',name:'Solo texto',icon:'Aa',fg:'#ffffff',bg:'#ff1688',text:'TU MENSAJE'}];
const ids=new Set(presets.map(x=>x.id));const defaults={v:1,scene:'gothic',text:'MONSTER HIGH',fg:'#ff6bbe',bg:'#200c29',speed:5,brightness:40,size:2,motion:'scroll',rotate:0,border:0,bold:0,eco:0,layout:'both',font:'pixel'};const layouts=['both','anim','text'],fonts=['pixel','sans','serif','mono','retro'];
function normalize(raw){if(!raw||typeof raw!=='object'||['border','bold','eco'].some(k=>raw[k]!==undefined&&![0,1].includes(raw[k]))||raw.v!==1||!ids.has(raw.scene)||typeof raw.text!=='string'||typeof raw.fg!=='string'||typeof raw.bg!=='string'||!/^#[0-9a-f]{6}$/i.test(raw.fg)||!/^#[0-9a-f]{6}$/i.test(raw.bg)||!Number.isInteger(raw.speed)||raw.speed<1||raw.speed>10||!Number.isInteger(raw.brightness)||raw.brightness<5||raw.brightness>100||![1,2,3].includes(raw.size)||!['scroll','fixed','blink'].includes(raw.motion)||![0,1].includes(raw.rotate)||(raw.layout!==undefined&&!layouts.includes(raw.layout))||(raw.font!==undefined&&!fonts.includes(raw.font)))throw new Error('Configuración no válida');const text=raw.text.normalize('NFD').replace(/[\u0300-\u036f]/g,'').replace(/[^\x20-\x7e]/g,'?').slice(0,40);return {v:1,scene:raw.scene,text,fg:raw.fg.toLowerCase(),bg:raw.bg.toLowerCase(),speed:raw.speed,brightness:raw.brightness,size:raw.size,motion:raw.motion,rotate:raw.rotate,border:raw.border??0,bold:raw.bold??0,eco:raw.eco??0,layout:raw.layout??'both',font:raw.font??'pixel'};}
let saving=false;let cfg={...defaults}, token='',connected=false, paused=false;let started=performance.now(),freezeAt=0;const $=id=>document.getElementById(id);const canvas=$('screen'),ctx=canvas.getContext('2d');let localDevice=location.hostname==='192.168.4.1'||location.hostname==='cyberclip.local';
let tiles=[];for(const p of presets){let b=document.createElement('button');b.className='tile';b.type='button';let i=document.createElement('span');i.textContent=p.icon;b.append(i,document.createTextNode(p.name));b.onclick=()=>{stopList();cfg={...cfg,scene:p.id,text:p.text,fg:p.fg,bg:p.bg,layout:p.layout};sync();started=paused?freezeAt:performance.now();};$('library').append(b);tiles.push(b)}
function setFeedback(s){$('feedback').textContent=s}
function sync(){for(const k of ['fg','bg','speed','brightness','size','motion','rotate','border','bold','eco','layout','font'])$(k).value=cfg[k];$('message').value=cfg.text;$('speedVal').textContent=cfg.speed+'/10';$('brightnessVal').textContent=cfg.brightness+'%';$('presetName').textContent=presets.find(p=>p.id===cfg.scene).name;tiles.forEach((b,i)=>{b.classList.toggle('selected',presets[i].id===cfg.scene);b.setAttribute('aria-pressed',String(presets[i].id===cfg.scene))});canvas.style.filter='brightness('+Math.max(.15,Math.min(cfg.eco?20:100,cfg.brightness)/100)+')';}
for(const k of ['fg','bg','speed','brightness','size','motion','rotate','border','bold','eco','layout','font'])$(k).addEventListener('input',()=>{stopList();cfg[k]=['speed','brightness','size','rotate','border','bold','eco'].includes(k)?Number($(k).value):$(k).value;sync()});
$('message').addEventListener('input',()=>{stopList();cfg.text=$('message').value;});$('message').addEventListener('change',()=>{const old=cfg.text;cfg=normalize(cfg);sync();if(old!==cfg.text)setFeedback('La pantalla usa texto ASCII; se quitaron acentos o se sustituyeron caracteres no disponibles.')});
$('reset').onclick=()=>{stopList();cfg={...defaults};sync();setFeedback('Configuración restablecida en el editor.')};
$('pause').onclick=()=>{paused=!paused;if(paused)freezeAt=performance.now();else started+=performance.now()-freezeAt;$('pause').textContent=paused?'Continuar':'Pausar'};
const GW=40,GH=16,ramp=' .:-=+*#%@';let heat=new Uint8Array(GW*(GH+1)),fireLast=0;
function rgb(h){const n=parseInt(h.slice(1),16);return[n>>16,n>>8&255,n&255]}
function mix(a,b,k){k=Math.max(0,Math.min(255,k))/255;const x=rgb(a),y=rgb(b);return'#'+x.map((v,i)=>Math.round(v*k+y[i]*(1-k)).toString(16).padStart(2,'0')).join('')}
function cell(cx,cy,c,col){if(c!==' '&&cx>=0&&cx<GW&&cy>=0&&cy<GH){ctx.fillStyle=col;ctx.fillText(c,cx*6,3+cy*8)}}
function level(cx,cy,v){const l=Math.max(0,Math.min(9,Math.floor(v*9.99)));if(l)cell(cx,cy,ramp[l],l>=8?mix('#ffffff',cfg.fg,90):mix(cfg.fg,cfg.bg,70+l*20))}
function ascii(t){ctx.font='8px monospace';ctx.textBaseline='top';let x,y;switch(cfg.scene){
case 'donut':{const zb=new Float32Array(GW*GH),lum=new Int8Array(GW*GH).fill(-1),cA=Math.cos(t),sA=Math.sin(t),cB=Math.cos(t*.5),sB=Math.sin(t*.5);
  for(let jj=0;jj<17;jj++){const j=jj*.37;const ct=Math.cos(j),st=Math.sin(j),h=ct+2;for(let ii=0;ii<53;ii++){const i=ii*.12,sp=Math.sin(i),cp=Math.cos(i),D=1/(sp*h*sA+st*cA+5),q=sp*h*cA-st*sA;
    x=20+Math.trunc(16*D*(cp*h*cB-q*sB));y=8+Math.trunc(12*D*(cp*h*sB+q*cB));const o=x+GW*y,N=Math.trunc(8*((st*sA-sp*ct*cA)*cB-sp*ct*sA-st*cA-cp*ct*sB));
    if(x>=0&&x<GW&&y>=0&&y<GH&&D>zb[o]){zb[o]=D;lum[o]=N>0?N:0}}}
  for(let i=0;i<GW*GH;i++)if(lum[i]>=0)cell(i%GW,Math.floor(i/GW),'.,-~:;=!*#$@'[lum[i]],mix(cfg.fg,cfg.bg,90+lum[i]*15));break}
case 'fire':{for(x=0;x<GW;x++)heat[GH*GW+x]=Math.random()<.75?36:14;let steps=Math.max(0,Math.min(4,Math.floor((t-fireLast)*20)));if(steps||t<fireLast)fireLast=t;
  while(steps--)for(let i=0;i<GW*GH;i++){const r=Math.floor(Math.random()*3),src=i+GW,dst=i-r+1;const cool=Math.floor(Math.random()*4);if(dst>=0&&dst<GW*GH)heat[dst]=heat[src]>cool?heat[src]-cool:0}
  for(let i=0;i<GW*GH;i++)level(i%GW,Math.floor(i/GW),heat[i]/36);break}
case 'plasma':for(y=0;y<GH;y++)for(x=0;x<GW;x++)level(x,y,(Math.sin(x*.22+t)+Math.sin(y*.45-t*1.3)+Math.sin((x+y*2)*.13+t*.7)+3)/6);break;
case 'matrix':for(x=0;x<GW;x++){const sp=4+x*7%5,len=6+x*3%7,head=Math.floor((t*sp+x*13)%(GH+len));for(let k=0;k<len;k++){y=head-k;if(y<0||y>=GH)continue;
  cell(x,y,String.fromCharCode(33+(x*31+y*17+Math.floor(t*6)*(k===0?7:1))%94),k===0?mix('#ffffff',cfg.fg,150):mix(cfg.fg,cfg.bg,255-Math.floor(k*200/len)))}}break}}
function hash2(a,b){let x=(Math.imul(a,374761393)+Math.imul(b,668265263))|0;x=Math.imul(x^(x>>>13),1274126177);return(x^(x>>>16))>>>0}
function pmod(a,m){a%=m;return a<0?a+m:a}
function sprite(cx,cy,rows,col){rows.forEach((r,y)=>[...r].forEach((c,x)=>cell(cx+x,cy+y,c,col)))}
const accent='#ff3c8c',W8='#ffffff';
function twinkles(t,n,from,to){for(let i=0;i<n;i++){const x=hash2(i,1)%GW,y=hash2(i,2)%GH;if(x>=from&&x<=to)continue;const l=Math.max(0,Math.min(2,Math.trunc(1.5+1.5*Math.sin(t*2+i*1.3))));cell(x,y,'.+*'[l],mix(W8,cfg.fg,70+l*60))}}
function classic(t){const fg=cfg.fg,bg=cfg.bg;let x,y;switch(cfg.scene){
case 'glitch':case 'pink':{const acc=cfg.scene==='pink'?W8:accent,noise='#%@=+*/\\|<>[]{}01',b=Math.trunc(t*8);
  for(y=0;y<GH;y++){const h=hash2(y,b),shift=(h>>>3)%5===0?h%7-3:0;for(let k=0;k<3;k++){const g=hash2(y*3+k,b+1000);if(g%3)continue;const x0=g%GW,len=3+(g>>>8)%12,col=(g>>>16)%4===0?acc:fg;for(x=x0;x<x0+len;x++)cell(x+shift,y,noise[hash2(x,y+b)%17],col)}}
  if(hash2(99,b)%4===0){y=hash2(98,b)%GH;for(x=0;x<GW;x++)cell(x,y,'-',mix(W8,fg,180))}break}
case 'retro':{const speed=16.5,ph=t*3;for(let k=0;k<3;k++)sprite(Math.trunc(pmod(k*14-t*1.5,GW+6))-3,1+k%2,['~~~~'],mix(fg,bg,90));
  for(x=0;x<GW;x++){cell(x,14,'=',fg);cell(x,15,(x+Math.trunc(t*speed))%4?'-':'+',mix(fg,bg,120))}
  sprite(7,12-Math.trunc(Math.max(0,Math.sin(ph))*4+.5),[' o ','/|\\'],mix(W8,fg,150));
  const ox=8+(pmod(1.5708-ph+3.1416,6.2832)-3.1416)*5.5;for(const o of [ox,ox+34.56]){cell(Math.trunc(o),12,'#',accent);cell(Math.trunc(o),13,'#',accent)}
  for(let k=0;k<4;k++)cell(Math.trunc(pmod(k*10-t*speed,GW)),8,'o',mix(W8,fg,200));
  [...('SCORE '+String(Math.trunc(t*10)%10000).padStart(4,'0'))].forEach((c,i)=>cell(29+i,0,c,fg));break}}}
// "3D" ASCII mirror of firmware/pico/pico.ino: inflated signed-distance shapes lit by a moving light.
// The firmware bakes each variant once (no FPU); the browser samples every frame with the same quantization.
let LX=0,LY=0,LZ=1;
function setLight(t){const a=t*.5;LX=Math.cos(a)*.5;LY=-.45;LZ=.8;const n=Math.hypot(LX,LY,LZ);LX/=n;LY/=n;LZ/=n}
function litColor(l,col){return l>.8?mix(W8,col,Math.trunc((l-.8)*900)):mix(col,cfg.bg,50+Math.trunc(l*256))}
function shadeLum(cx,cy,l,col){l=Math.max(0,Math.min(1,l));cell(cx,cy,ramp[1+Math.trunc(l*8.99)],litColor(l,col))}
function glyphAt(px,py,c,col){ctx.fillStyle=col;ctx.fillText(c,px,py)}
function slotAt(px,py,c,col,fill){ctx.fillStyle=fill;ctx.fillRect(px,py,6,8);glyphAt(px,py,c,col)}
const phase=(v,n)=>Math.max(0,Math.min(n-1,Math.trunc(v*n)));
function lit(f,rx,ry,soft,X,Y,col){
  const w=Math.trunc(rx*2/6)+2,h=Math.trunc(ry*2/8)+2,ox=Math.floor(X-w*3+.5),oy=Math.floor(Y-h*4+.5),under=mix(col,cfg.bg,70);
  for(let cy=0;cy<h;cy++)for(let cx=0;cx<w;cx++){
    const px=(cx-w*.5)*6,py=(cy-h*.5)*8,x=px+3,y=py+4,d=f(x,y);if(d>6)continue;
    const sx=ox+cx*6,sy=oy+cy*8;ctx.fillStyle=under;
    for(let q=0;q<4;q++)if(f(px+(q&1)*3+1.5,py+(q>>1)*4+2)<0)ctx.fillRect(sx+(q&1)*3,sy+(q>>1)*4,3,4);
    if(d>0)continue;
    const gx=(f(x+2,y)-d)*.5,gy=(f(x,y+2)-d)*.5,e=Math.min(1,-d/soft),k=1-e,nx=gx*k,ny=gy*k,nz=e+.25,n=127/Math.hypot(nx,ny,nz);
    const l=Math.min(1,.22+.78*Math.max(0,(Math.trunc(nx*n)*LX+Math.trunc(ny*n)*LY+Math.trunc(nz*n)*LZ)/127));
    glyphAt(sx,sy,ramp[1+Math.trunc(l*8.99)],litColor(l,col));
  }
}
const craters=[[-.35,-.2,.2],[.25,.3,.17],[.1,-.45,.12],[-.15,.45,.1]];
function sphere(sx,sy,r,lx,ly,lz,col,withCraters){
  const c0=Math.max(0,Math.trunc((sx-r)/6)),c1=Math.min(GW-1,Math.trunc((sx+r)/6)),r0=Math.max(0,Math.trunc((sy-r-3)/8)),r1=Math.min(GH-1,Math.trunc((sy+r-3)/8)),under=mix(col,cfg.bg,35);
  for(let cy=r0;cy<=r1;cy++)for(let cx=c0;cx<=c1;cx++){
    const px=cx*6,py=3+cy*8;
    ctx.fillStyle=under;for(let q=0;q<4;q++){const u=(px+(q&1)*3+1.5-sx)/r,v=(py+(q>>1)*4+2-sy)/r;if(u*u+v*v<1)ctx.fillRect(px+(q&1)*3,py+(q>>1)*4,3,4)}
    const dx=(px+3-sx)/r,dy=(py+4-sy)/r,q=dx*dx+dy*dy;if(q>1)continue;
    let l=dx*lx+dy*ly+Math.sqrt(1-q)*lz;
    if(withCraters)for(const[a,b,c]of craters)if((dx-a)**2+(dy-b)**2<c*c)l*=.55;
    shadeLum(cx,cy,l<0?.06:l,col);
  }
}
const sdCircle=(x,y,r)=>Math.hypot(x,y)-r;
function sdBox(x,y,bx,by,r){const qx=Math.abs(x)-bx+r,qy=Math.abs(y)-by+r;return Math.hypot(Math.max(qx,0),Math.max(qy,0))+Math.min(Math.max(qx,qy),0)-r}
const sdEllipse=(x,y,a,b)=>(Math.sqrt(x*x/(a*a)+y*y/(b*b))-1)*Math.min(a,b);
function smin(a,b,k){const h=Math.max(k-Math.abs(a-b),0)/k;return Math.min(a,b)-h*h*k*.25}
function sdTri(px,py,ax,ay,bx,by,cx,cy){
  const e0x=bx-ax,e0y=by-ay,e1x=cx-bx,e1y=cy-by,e2x=ax-cx,e2y=ay-cy,v0x=px-ax,v0y=py-ay,v1x=px-bx,v1y=py-by,v2x=px-cx,v2y=py-cy,cl=v=>Math.max(0,Math.min(1,v));
  const h0=cl((v0x*e0x+v0y*e0y)/(e0x*e0x+e0y*e0y)),h1=cl((v1x*e1x+v1y*e1y)/(e1x*e1x+e1y*e1y)),h2=cl((v2x*e2x+v2y*e2y)/(e2x*e2x+e2y*e2y));
  const q0x=v0x-e0x*h0,q0y=v0y-e0y*h0,q1x=v1x-e1x*h1,q1y=v1y-e1y*h1,q2x=v2x-e2x*h2,q2y=v2y-e2y*h2,s=e0x*e2y-e0y*e2x>0?1:-1;
  const dd=Math.min(q0x*q0x+q0y*q0y,q1x*q1x+q1y*q1y,q2x*q2x+q2y*q2y),ss=Math.min(s*(v0x*e0y-v0y*e0x),s*(v1x*e1y-v1y*e1x),s*(v2x*e2y-v2y*e2x));
  return -Math.sqrt(dd)*(ss>0?1:-1);
}
function sdStar5(px,py,r,rf){const k1x=.809017,k1y=-.587785,k2x=-k1x,k2y=k1y;px=Math.abs(px);let d=2*Math.max(k1x*px+k1y*py,0);px-=d*k1x;py-=d*k1y;d=2*Math.max(k2x*px+k2y*py,0);px-=d*k2x;py-=d*k2y;px=Math.abs(px);py-=r;
  const bx=-rf*k1y,by=rf*k1x-1,h=Math.max(0,Math.min(r,(px*bx+py*by)/(bx*bx+by*by))),qx=px-bx*h,qy=py-by*h;return Math.hypot(qx,qy)*(py*bx-px*by>0?1:-1)}
function sdHeart(x,y){x=Math.abs(x);if(y+x>1)return Math.hypot(x-.25,y-.75)-.35355;const b=y-1,m=.5*Math.max(x+y,0),c=x-m,e=y-m;return Math.sqrt(Math.min(x*x+b*b,c*c+e*e))*(x-y>0?1:-1)}
function shaded(t){const fg=cfg.fg,bg=cfg.bg;switch(cfg.scene){
case 'gothic':{twinkles(t,16,8,31);setLight(t);const SK=1.15,X=120,Y=55+3*Math.sin(t*1.5);
  lit((x,y)=>{x/=SK;y/=SK;const ax=Math.abs(x);let d=smin(sdCircle(x,y+8,31),sdBox(x,y-22,17,12,6),12);d=smin(d,sdCircle(ax-15,y-8,11),8);d=Math.max(d,-sdEllipse(ax-12.5,y-3,9,8));return Math.max(d,-sdCircle(x,y-15,4.5))*SK},36*SK,41*SK,16,X,Y,fg);
  lit((x,y)=>{x/=SK;y/=SK;return SK*Math.min(sdEllipse(x+9,y,10,7),sdEllipse(x-9,y,10,7),sdCircle(x,y,4.5))},21*SK,8*SK,8,X+24*SK,Y-34*SK,accent);
  const glow=mix(W8,accent,Math.trunc(140+110*Math.sin(t*3)));for(const s of[-1,1])slotAt(Math.trunc(X+s*12.5*SK)-3,Math.trunc(Y+3*SK)-4,'@',glow,mix(fg,bg,25));
  for(let k=-2;k<=2;k++)slotAt(Math.trunc(X)+k*6-3,Math.trunc(Y+26*SK)-4,'|',mix(W8,fg,120),mix(fg,bg,40));break}
case 'hearts':setLight(t);for(let i=4;i>=0;i--){const a=phase(.5+.5*Math.sin(t*1.3+i),3),ang=(a-1)*.3,HS=24+i*6,HC=Math.cos(ang),HN=Math.sin(ang);
  lit((x,y)=>sdHeart((x*HC+y*HN)/HS,(x*HN-y*HC)/HS+.55)*HS,HS,HS,HS*.4,25+(i*67)%190+Math.sin(t+i)*8,190-pmod(t*(14+i*3)+i*45,250),i>1?fg:mix(fg,bg,190+i*30))}break;
case 'stars':for(let i=0;i<30;i++)cell(Math.trunc(pmod(hash2(i,7)%GW-t*(1+i%3),GW)),hash2(i,8)%GH,'.',mix(fg,bg,90+(i%3)*50));setLight(t);
  for(let i=0;i<5;i++){const r=phase(pmod(t*(.5+i%3*.3),1.2566)/1.2566,6),a=r*.20944,R=14+(i*7)%14,C=Math.cos(a),S=Math.sin(a);
  lit((x,y)=>sdStar5(x*C+y*S,S*x-C*y,R,.5)*.9,R,R,R*.35,pmod(i*62-t*(6+i%3*4),310)-35,22+(i*41)%92,i%3?fg:mix(W8,fg,120))}break;
case 'butterfly':{setLight(t);const FK=1.6,cols=[fg,mix(fg,accent,140),mix(W8,fg,110)];for(let i=0;i<3;i++){const Wf=.3+.7*phase(Math.abs(Math.cos(t*5+i)),6)/5;
  lit((x,y)=>{x/=FK;y/=FK;const ax=Math.abs(x)/Wf;return Math.min(Math.min(sdEllipse(ax-13,y+5,13,10),sdEllipse(ax-9,y-8,8,7))*Wf,sdEllipse(x,y,2.5,12))*FK},(28*Wf+4)*FK,26,9,120+75*Math.sin(t*.6+i*2.1),64+30*Math.sin(t*.9+i*1.3),cols[i])}break}
case 'waves':{for(let i=0;i<12;i++)cell(hash2(i,5)%GW,hash2(i,6)%4,i%4?'.':'*',mix(W8,fg,60+(i%3)*50));sphere(120,14,9,0,0,1,mix(W8,fg,150),false);const lx=.3,ly=.8,lz=.52;
  for(let cy=5;cy<GH;cy++){const z=22/(cy-3.6),fade=Math.max(.3,Math.min(1,1.25-z*.045));for(let cx=0;cx<GW;cx++){const X=(cx-19.5)*z*.12,p1=X*1.1+z*.7-t*2,p2=X*.5-z*1.3+t*1.3,hx=.55*Math.cos(p1)+.175*Math.cos(p2),hz=.35*Math.cos(p1)-.455*Math.cos(p2),
    diff=Math.max(0,(-hx*lx+ly-hz*lz)/Math.sqrt(hx*hx+1+hz*hz));shadeLum(cx,cy,(.15+.6*diff*diff)*fade,fg)}}break}
case 'pixel':{setLight(t);const cols=[fg,accent,mix(W8,fg,130),mix(fg,bg,150)];for(let i=0;i<5;i++){const B=10+(i*5)%9;
  lit((x,y)=>sdBox(x,y,B,B,B*.35),B,B,B,26+i*47+Math.sin(t*.7+i)*6,128-B-Math.abs(Math.sin(t*(1.6+i*.23)+i))*60,cols[i%4])}break}
case 'bats':{twinkles(t,10,26,39);const a=t*.2;sphere(204,32,22,Math.sin(a)*.6,-.3,.74,mix(W8,fg,90),true);setLight(t);
  for(let i=2;i>=0;i--){const F=phase(.5+.5*Math.sin(t*7+i*2),6)/2.5-1,K=1.9-i*.45;
  lit((x,y)=>{x/=K;y/=K;const ax=Math.abs(x),d=Math.min(sdEllipse(x,y,6,9),sdTri(ax,y,2,-6,7,-6,6,-14));let w=Math.min(sdTri(ax,y,4,-3,34,-6+F*14,30,8+F*6),sdTri(ax,y,4,2,30,8+F*6,14,10))-2;w=Math.max(w,-sdCircle(ax-22,y-14-F*4,6));return Math.min(d,w)*K},38*K,22*K,6*K,pmod(t*22*(1+i*.3)+i*130,400)-80,40+i*28+Math.sin(t*2+i)*8,mix(fg,bg,255-i*45))}break}
case 'moon':{twinkles(t,18,8,31);const a=t*.25,lx=Math.sin(a),ly=-.25,lz=Math.cos(a),n=Math.hypot(lx,ly,lz);sphere(120,66,52,lx/n,ly/n,lz/n,fg,true);break}
case 'sakura':{for(let x=0;x<16;x++)cell(x,Math.trunc(x/5),x%5===4?'\\':'=',mix(fg,bg,120));
  for(let i=0;i<10;i++)cell(Math.trunc(pmod(i*5.3+Math.sin(t+i)*2+t*1.2,GW)),Math.trunc(pmod(t*(1.5+i%3*.6)+i*2.7,GH)),'*o*.'[(Math.trunc(t*4)+i)%4],mix(fg,bg,150));setLight(t);
  for(let i=0;i<5;i++){const R=14+(i*5)%10,A=phase(pmod(t*(.5+i*.2),1.2566)/1.2566,6)*.20944,X=pmod(i*53+Math.sin(t+i)*15+t*6,260)-10,Y=pmod(t*(10+i*3)+i*30,170)-20;
  lit((x,y)=>Math.hypot(x,y)-R*(.55+.45*Math.abs(Math.cos((Math.atan2(y,x)+A)*2.5))),R,R,R*.5,X,Y,i%2?fg:mix(W8,fg,110));slotAt(Math.trunc(X)-3,Math.trunc(Y)-4,'@',mix(W8,accent,150),mix(fg,bg,60))}break}}}
const fontCss={sans:'Arial, Helvetica, sans-serif',serif:'Georgia, "Times New Roman", serif',mono:'"Courier New", monospace'};
function draw(now){let t=((paused?freezeAt:now)-started)/1000*(.3+cfg.speed*.22);ctx.save();ctx.fillStyle=cfg.bg;ctx.fillRect(0,0,240,135);if(cfg.rotate){ctx.translate(240,135);ctx.rotate(Math.PI)}ctx.fillStyle=cfg.fg;let i,x,y;if(cfg.layout!=='text'){ascii(t);shaded(t);classic(t);}
if(cfg.layout!=='anim'){const text=normalize({...cfg,text:cfg.text}).text;ctx.font=cfg.font==='pixel'?cfg.size*10+'px monospace':cfg.font==='retro'?(cfg.size+1)*6+'px monospace':'bold '+[13,17,25][cfg.size-1]+'px '+fontCss[cfg.font];ctx.textBaseline='middle';ctx.fillStyle=cfg.fg;let width=cfg.font==='pixel'?text.length*6*cfg.size:ctx.measureText(text).width;let offset=cfg.motion==='scroll'?240-(t*34)%(240+Math.max(1,width)):Math.max(0,(240-width)/2);if(cfg.motion!=='blink'||Math.floor(t/2)%2===0){for(let j=0;j<=cfg.bold;j++)ctx.fillText(text,offset+j,cfg.layout==='text'||cfg.scene==='text'?67:113);}}
if(cfg.border){ctx.lineWidth=1;ctx.strokeStyle=cfg.fg;ctx.strokeRect(.5,.5,239,134)}
ctx.restore();requestAnimationFrame(draw)}
function state(yes,label){connected=yes;$('status').textContent=label;$('dot').className='dot '+(yes?'online':'offline');$('apply').disabled=!yes||saving}
async function loadDevice({replace=false}={}){if(!localDevice){state(false,'Editor sin conexión');setFeedback('Abre el panel local del broche para aplicar cambios.');return;}try{let r=await fetch('/api/status',{cache:'no-store',signal:AbortSignal.timeout(3500)});if(!r.ok)throw Error();let data=await r.json();token=data.token;if(typeof token!=='string'||!token||typeof data.displayReady!=='boolean'||!normalize(data.config))throw Error();if(replace&&JSON.stringify(cfg)===JSON.stringify(defaults)){cfg=normalize(data.config);sync()}state(!!data.displayReady,data.displayReady?'Broche conectado':'Esperando pantalla');if(!data.displayReady)setFeedback('Wi-Fi conectado; aún no hay confirmación del RP2040.');}catch(e){state(false,'Sin conexión');setFeedback('No se pudo contactar el broche. Revisa la red Wi-Fi.');}}
$('reconnect').onclick=()=>loadDevice();$('openLocal').onclick=()=>location.href='http://192.168.4.1/';
$('apply').onclick=async()=>{if(!connected||saving)return;saving=true;stopList();try{cfg=normalize(cfg);sync();$('apply').disabled=true;setFeedback('Enviando al broche…');let r=await fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json','X-Clip-Token':token},body:JSON.stringify(cfg),signal:AbortSignal.timeout(4500)});let d=await r.json();if(!r.ok||d.ok!==true)throw Error(d.error||'No se confirmó el guardado');setFeedback('Configuración guardada y confirmada por el RP2040.')}catch(e){setFeedback('No se pudo confirmar: '+e.message);}finally{saving=false;$('apply').disabled=!connected}};
$('export').onclick=()=>{cfg=normalize(cfg);sync();let a=document.createElement('a');const url=URL.createObjectURL(new Blob([JSON.stringify(cfg,null,2)],{type:'application/json'}));a.href=url;a.download='cyberclip-config.json';a.click();setTimeout(()=>URL.revokeObjectURL(url),1000);setFeedback('Configuración exportada.')};$('import').onclick=()=>$('file').click();$('file').onchange=async()=>{try{let f=$('file').files[0];if(!f)return;if(f.size>8192)throw Error('El archivo excede 8 KB');stopList();cfg=normalize(JSON.parse(await f.text()));sync();setFeedback('Configuración importada. Guarda en el broche para aplicarla.');}catch(e){setFeedback(e.message)}finally{$('file').value=''}};
const art=$('art');
let revision=0;
function freezeArt(){
  revision++;

}
function paintPixel(event){
  if(event.type==='pointermove'&&!event.buttons)return;
  freezeArt();
  const rect=art.getBoundingClientRect(),pen=art.getContext('2d');
  pen.fillStyle=cfg.fg;
  pen.fillRect(Math.floor((event.clientX-rect.left)*240/rect.width),Math.floor((event.clientY-rect.top)*135/rect.height),1,1);
}
art.onpointerdown=art.onpointermove=paintPixel;
$('cleanArt').onclick=()=>{freezeArt();const pen=art.getContext('2d');pen.fillStyle=cfg.bg;pen.fillRect(0,0,240,135)};
$('saveArt').onclick=()=>{const a=document.createElement('a');a.href=art.toDataURL();a.download='cyberclip.png';a.click()};
$('artFile').onchange=async event=>{
  const file=event.target.files[0];if(!file)return;
  event.target.value='';freezeArt();const ticket=revision;
  try{
    if(file.size>524288||file.size<24)throw Error();
    const header=new DataView(await file.slice(0,24).arrayBuffer());
    const gif=header.getUint32(0)===0x47494638;
    if(!gif&&header.getUint32(0)!==0x89504e47)throw Error();
    const w=gif?header.getUint16(6,true):header.getUint32(16);
    const h=gif?header.getUint16(8,true):header.getUint32(20);
    if(!w||!h||w>480||h>270)throw Error();
    const img=new Image(),url=URL.createObjectURL(file);
    try{img.src=url;await img.decode()}finally{URL.revokeObjectURL(url)}
    if(ticket!==revision)return;
    if(img.naturalWidth!==w||img.naturalHeight!==h)throw Error();
    const pen=art.getContext('2d'),scale=Math.min(240/w,135/h);
    pen.imageSmoothingEnabled=false;
    pen.fillStyle=cfg.bg;pen.fillRect(0,0,240,135);
    pen.drawImage(img,(240-w*scale)/2,(135-h*scale)/2,w*scale,h*scale);
    $('artStatus').textContent=gif?'Primer cuadro importado.':'PNG importado.';
  }catch{$('artStatus').textContent='Archivo inválido o fuera de los límites.'}
};
let profiles=[],playing=null;
function listProfiles(){
  const menu=$('profiles');
  menu.textContent='';
  for(const [index,item] of profiles.entries()){
    const opt=document.createElement('option');opt.value=index;
    opt.textContent=(index+1)+' · '+item.scene+' · '+item.text;
    menu.append(opt);
  }
  menu.disabled=!profiles.length;
  for(const id of ['restoreProfile','removeProfile','play'])$(id).disabled=!profiles.length;
}
function saveList(next){
  stopList();
  try{localStorage.setItem('clip.v1',JSON.stringify(next));profiles=next;listProfiles();setFeedback('Lista local actualizada.')}
  catch{setFeedback('El navegador no permite guardar la lista. Exporta el diseño en JSON.')}
}
function showProfile(i){
  if(!profiles[i])return;
  $('profiles').value=i;cfg={...profiles[i]};started=paused?freezeAt:performance.now();sync();
}
function stopList(){if(playing!==null)clearInterval(playing);playing=null;$('play').textContent='Reproducir aquí'}
try{profiles=JSON.parse(localStorage.getItem('clip.v1')||'[]').slice(0,12).map(normalize)}catch{}
listProfiles();
$('saveProfile').onclick=()=>profiles.length<12?saveList([...profiles,normalize(cfg)]):setFeedback('La lista está llena.');
$('removeProfile').onclick=()=>saveList(profiles.filter((_,i)=>i!==Number($('profiles').value)));
$('restoreProfile').onclick=()=>{stopList();showProfile(Number($('profiles').value))};
$('play').onclick=()=>{
  if(playing!==null)return stopList();
  let i=Number($('profiles').value);showProfile(i);
  $('play').textContent='Detener lista';
  playing=setInterval(()=>showProfile(++i%profiles.length),8000);
};
sync();requestAnimationFrame(draw);loadDevice({replace:true});if(localDevice)setInterval(()=>loadDevice(),5000);
</script>
</body></html>
)CYBERCLIP";
