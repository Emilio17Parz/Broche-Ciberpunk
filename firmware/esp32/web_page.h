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
{id:'gothic',name:'Monster High · Gothic Pop',icon:'♱',fg:'#ff6bbe',bg:'#200c29',text:'MONSTER HIGH'},
{id:'hearts',name:'Corazones',icon:'♥',fg:'#ff5c9e',bg:'#210b18',text:'LOVE'},
{id:'stars',name:'Estrellas',icon:'✦',fg:'#fff0a5',bg:'#141331',text:'STARGIRL'},
{id:'matrix',name:'Matrix verde',icon:'⌘',fg:'#59ff87',bg:'#00150a',text:'SYSTEM ONLINE'},
{id:'glitch',name:'Glitch cyber',icon:'▧',fg:'#61faff',bg:'#180c2b',text:'CYBER'},
{id:'butterfly',name:'Mariposas',icon:'❋',fg:'#bda4ff',bg:'#17132f',text:'FLY'},
{id:'waves',name:'Ondas neón',icon:'≈',fg:'#68d9ff',bg:'#0e1840',text:'VIBES'},
{id:'pixel',name:'Pixel party',icon:'▦',fg:'#ff99df',bg:'#210b35',text:'LEVEL UP'},
{id:'pink',name:'Glitch rosa',icon:'◩',fg:'#ff409b',bg:'#28072a',text:'PINK NOISE'},
{id:'bats',name:'Murciélagos',icon:'⋎',fg:'#d783ff',bg:'#190a28',text:'AFTER DARK'},
{id:'moon',name:'Luna',icon:'☾',fg:'#fff1c9',bg:'#16214b',text:'MOONLIGHT'},
{id:'sakura',name:'Sakura',icon:'✿',fg:'#ffbada',bg:'#42243d',text:'HANAMI'},
{id:'retro',name:'Juego retro',icon:'▣',fg:'#67ffcd',bg:'#11183a',text:'HIGH SCORE'},
{id:'donut',name:'Dona ASCII 3D',icon:'@',fg:'#ff9de2',bg:'#12061f',text:'SPIN'},
{id:'fire',name:'Fuego ASCII',icon:'#',fg:'#ff7a2f',bg:'#140404',text:'ON FIRE'},
{id:'plasma',name:'Plasma ASCII',icon:'%',fg:'#7dfcff',bg:'#1a0630',text:'DREAMY'},
{id:'text',name:'Solo texto',icon:'Aa',fg:'#ffffff',bg:'#ff1688',text:'TU MENSAJE'}];
const ids=new Set(presets.map(x=>x.id));const defaults={v:1,scene:'gothic',text:'MONSTER HIGH',fg:'#ff6bbe',bg:'#200c29',speed:5,brightness:40,size:2,motion:'scroll',rotate:0,border:0,bold:0,eco:0,layout:'both',font:'pixel'};const layouts=['both','anim','text'],fonts=['pixel','sans','serif','mono','retro'];
function normalize(raw){if(!raw||typeof raw!=='object'||['border','bold','eco'].some(k=>raw[k]!==undefined&&![0,1].includes(raw[k]))||raw.v!==1||!ids.has(raw.scene)||typeof raw.text!=='string'||typeof raw.fg!=='string'||typeof raw.bg!=='string'||!/^#[0-9a-f]{6}$/i.test(raw.fg)||!/^#[0-9a-f]{6}$/i.test(raw.bg)||!Number.isInteger(raw.speed)||raw.speed<1||raw.speed>10||!Number.isInteger(raw.brightness)||raw.brightness<5||raw.brightness>100||![1,2,3].includes(raw.size)||!['scroll','fixed','blink'].includes(raw.motion)||![0,1].includes(raw.rotate)||(raw.layout!==undefined&&!layouts.includes(raw.layout))||(raw.font!==undefined&&!fonts.includes(raw.font)))throw new Error('Configuración no válida');const text=raw.text.normalize('NFD').replace(/[\u0300-\u036f]/g,'').replace(/[^\x20-\x7e]/g,'?').slice(0,40);return {v:1,scene:raw.scene,text,fg:raw.fg.toLowerCase(),bg:raw.bg.toLowerCase(),speed:raw.speed,brightness:raw.brightness,size:raw.size,motion:raw.motion,rotate:raw.rotate,border:raw.border??0,bold:raw.bold??0,eco:raw.eco??0,layout:raw.layout??'both',font:raw.font??'pixel'};}
let saving=false;let cfg={...defaults}, token='',connected=false, paused=false;let started=performance.now(),freezeAt=0;const $=id=>document.getElementById(id);const canvas=$('screen'),ctx=canvas.getContext('2d');let localDevice=location.hostname==='192.168.4.1'||location.hostname==='cyberclip.local';
let tiles=[];for(const p of presets){let b=document.createElement('button');b.className='tile';b.type='button';let i=document.createElement('span');i.textContent=p.icon;b.append(i,document.createTextNode(p.name));b.onclick=()=>{stopList();cfg={...cfg,scene:p.id,text:p.text,fg:p.fg,bg:p.bg};sync();started=paused?freezeAt:performance.now();};$('library').append(b);tiles.push(b)}
function setFeedback(s){$('feedback').textContent=s}
function sync(){for(const k of ['fg','bg','speed','brightness','size','motion','rotate','border','bold','eco','layout','font'])$(k).value=cfg[k];$('message').value=cfg.text;$('speedVal').textContent=cfg.speed+'/10';$('brightnessVal').textContent=cfg.brightness+'%';$('presetName').textContent=presets.find(p=>p.id===cfg.scene).name;tiles.forEach((b,i)=>{b.classList.toggle('selected',presets[i].id===cfg.scene);b.setAttribute('aria-pressed',String(presets[i].id===cfg.scene))});canvas.style.filter='brightness('+Math.max(.15,Math.min(cfg.eco?20:100,cfg.brightness)/100)+')';}
for(const k of ['fg','bg','speed','brightness','size','motion','rotate','border','bold','eco','layout','font'])$(k).addEventListener('input',()=>{stopList();cfg[k]=['speed','brightness','size','rotate','border','bold','eco'].includes(k)?Number($(k).value):$(k).value;sync()});
$('message').addEventListener('input',()=>{stopList();cfg.text=$('message').value;});$('message').addEventListener('change',()=>{const old=cfg.text;cfg=normalize(cfg);sync();if(old!==cfg.text)setFeedback('La pantalla usa texto ASCII; se quitaron acentos o se sustituyeron caracteres no disponibles.')});
$('reset').onclick=()=>{stopList();cfg={...defaults};sync();setFeedback('Configuración restablecida en el editor.')};
$('pause').onclick=()=>{paused=!paused;if(paused)freezeAt=performance.now();else started+=performance.now()-freezeAt;$('pause').textContent=paused?'Continuar':'Pausar'};
function shapeHeart(x,y,s){ctx.fillRect(x-s,y-s,s,s);ctx.fillRect(x+s,y-s,s,s);ctx.fillRect(x-s,y,s*3,s);for(let i=0;i<s;i++)ctx.fillRect(x-s+i,y+s+i,3*s-2*i,1)}
function star(x,y,r){ctx.fillRect(x-1,y-r,3,2*r+1);ctx.fillRect(x-r,y-1,2*r+1,3)}
function circle(x,y,r){ctx.beginPath();ctx.arc(x,y,r,0,2*Math.PI);ctx.fill()}
function skull(x,y){ctx.fillStyle=cfg.fg;circle(x,y,19);ctx.fillRect(x-11,y+10,22,11);ctx.fillStyle=cfg.bg;circle(x-7,y-2,4);circle(x+7,y-2,4);ctx.fillRect(x-1,y+6,3,4);for(let a=-6;a<=6;a+=6)ctx.fillRect(x+a,y+16,2,5);ctx.fillStyle='#ff428d';ctx.beginPath();ctx.moveTo(x+5,y-14);ctx.lineTo(x-6,y-27);ctx.lineTo(x+13,y-23);ctx.lineTo(x+24,y-29);ctx.lineTo(x+24,y-13);ctx.fill();}
const GW=40,GH=16,ramp=' .:-=+*#%@';let heat=new Uint8Array(GW*(GH+1)),fireLast=0;
function rgb(h){const n=parseInt(h.slice(1),16);return[n>>16,n>>8&255,n&255]}
function mix(a,b,k){k=Math.max(0,Math.min(255,k))/255;const x=rgb(a),y=rgb(b);return'rgb('+x.map((v,i)=>Math.round(v*k+y[i]*(1-k))).join(',')+')'}
function cell(cx,cy,c,col){if(c!==' '){ctx.fillStyle=col;ctx.fillText(c,cx*6,3+cy*8)}}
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
const fontCss={sans:'Arial, Helvetica, sans-serif',serif:'Georgia, "Times New Roman", serif',mono:'"Courier New", monospace'};
function draw(now){let t=((paused?freezeAt:now)-started)/1000*(.3+cfg.speed*.22);ctx.save();ctx.fillStyle=cfg.bg;ctx.fillRect(0,0,240,135);if(cfg.rotate){ctx.translate(240,135);ctx.rotate(Math.PI)}ctx.fillStyle=cfg.fg;let i,x,y;if(cfg.layout!=='text'){ascii(t);ctx.fillStyle=cfg.fg;switch(cfg.scene){
case 'gothic':skull(120,43+Math.round(Math.sin(t*2)*4));for(i=0;i<8;i++)star(12+i*31%220,12+(i*23)%65,3+Math.round((1+Math.sin(t+i))*2));break;
case 'hearts':for(i=0;i<9;i++)shapeHeart(10+i*29%235,80-((t*18+i*19)%91),4+i%4);break;
case 'stars':for(i=0;i<16;i++)star((i*47+t*12)%240,10+i*23%74,2+Math.round((1+Math.sin(t*2+i))*2));break;
case 'pink':case 'glitch':for(i=0;i<12;i++){ctx.fillStyle=i%3===0?(cfg.scene==='pink'?'#ffffff':'#ff3eac'):cfg.fg;ctx.fillRect((i*61+Math.floor(t*35)*(i+1))%240,5+i*6,12+i*5,2+i%4)}break;
case 'butterfly':for(i=0;i<5;i++){x=27+i*46;y=40+Math.sin(t*2+i)*19;let w=7+Math.abs(Math.sin(t*5+i))*11;ctx.beginPath();ctx.ellipse(x-w/2,y-4,w,10,-.45,0,Math.PI*2);ctx.ellipse(x+w/2,y-4,w,10,.45,0,Math.PI*2);ctx.fill();ctx.fillStyle=cfg.bg;ctx.fillRect(x-1,y-12,2,20);ctx.fillStyle=cfg.fg;}break;
case 'waves':for(i=0;i<4;i++){ctx.beginPath();ctx.strokeStyle=cfg.fg;ctx.lineWidth=2;for(x=0;x<240;x+=2){y=39+i*9+Math.sin(x*.055+t*2+i)*15;if(x===0)ctx.moveTo(x,y);else ctx.lineTo(x,y)}ctx.stroke()}break;
case 'moon':
  circle(119,44,32);ctx.fillStyle=cfg.bg;circle(132,36,28);ctx.fillStyle=cfg.fg;
  for(i=0;i<7;i++)star(19+i*33,20+i*17%54,3+Math.trunc(2*Math.sin(t+i)));break;
case 'bats':
  for(i=0;i<5;i++){
    x=25+i*47;y=40+14*Math.sin(t+i);circle(x,y,5);
    for(const d of [-1,1]){ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(x+d*19,y+13*Math.sin(4*t+i));ctx.lineTo(x+d*9,y+7);ctx.fill()}
  }break;
case 'sakura':
  for(i=0;i<12;i++)for(let k=0;k<5;k++)circle(14+i*41%212+5*Math.cos(k*1.257+t),(t*14+i*23)%90+5*Math.sin(k*1.257+t),3);break;
case 'retro':
  ctx.fillRect(10+t*40%210,61-28*Math.abs(Math.sin(t*3)),12,12);
  for(i=0;i<12;i++)ctx.fillRect(i*20,76,16,4);break;
case 'pixel':for(i=0;i<22;i++)ctx.fillRect((i*37+t*14)%240,5+(i*21)%75,3+(i%5)*2,3+(i%5)*2);break;}}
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
