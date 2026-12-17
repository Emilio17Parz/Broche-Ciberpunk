const fs=require('node:fs'),path=require('node:path'),{spawnSync}=require('node:child_process');
const html=fs.readFileSync('docs/index.html','utf8');
const test=`
(async()=>{
 const check=(value,msg)=>{if(!value)throw Error(msg)};
 check(!connected&&$('apply').disabled,'offline');
 check(document.documentElement.scrollWidth<=innerWidth,'overflow '+innerWidth);
 check(tiles.length===17,'tiles');
 const frames=new Set();
 for(const tile of tiles){tile.click();draw(started+1000);frames.add(canvas.toDataURL());check(tile.getAttribute('aria-pressed')==='true','aria')}
 check(frames.size===17,'frames '+frames.size);
 $('message').value='¡Hola corazón!';$('message').dispatchEvent(new Event('input'));$('message').dispatchEvent(new Event('change'));
 check(cfg.text==='?Hola corazon!','ascii');
 $('saveProfile').click();$('reset').click();$('restoreProfile').click();check(cfg.text==='?Hola corazon!','profile');
 $('play').click();check(playing!==null,'playlist');$('play').click();check(playing===null,'stop');$('removeProfile').click();
 for(const k of ['eco','bold','border','rotate']){$(k).value=1;$(k).dispatchEvent(new Event('input'));check(cfg[k]===1,k)}
 for(const [k,v] of [['layout','anim'],['font','serif'],['layout','text'],['font','retro']]){$(k).value=v;$(k).dispatchEvent(new Event('input'));check(cfg[k]===v,k);draw(started+1500)}
 check(normalize({...defaults,layout:undefined,font:undefined}).font==='pixel','legacy config');
 draw(started+2000);
 $('cleanArt').click();
 const png=new Blob([Uint8Array.from(atob(art.toDataURL().split(',')[1]),c=>c.charCodeAt(0))],{type:'image/png'});
 const upload=async f=>$('artFile').onchange({target:{files:[f]}});
 await upload(png);check($('artStatus').textContent.includes('PNG'),'png');
 await upload(new Blob([Uint8Array.from(atob('R0lGODlhAQABAIAAAAAAAP///ywAAAAAAQABAAACAUwAOw=='),c=>c.charCodeAt(0))],{type:'image/gif'}));
 check($('artStatus').textContent.includes('Primer cuadro'),'gif');
 await upload(new Blob(['bad']));check($('artStatus').textContent.includes('inválido'),'invalid image');
 const files=new DataTransfer();files.items.add(new File(['{}'],'bad.json'));$('file').files=files.files;await $('file').onchange();
 check($('feedback').textContent.includes('válida'),'json');
 localDevice=true;
 let status={token:'demo',displayReady:'false',config:defaults},posted;
 window.fetch=async(url,options)=>({ok:true,json:async()=>{if(options.method){posted=options;return {ok:true}}return status}});
 await loadDevice();check(!connected,'bad status');
 status.displayReady=true;await loadDevice();check(connected,'connect');
 await $('apply').onclick();check(posted.headers['X-Clip-Token']==='demo'&&JSON.parse(posted.body).eco===1&&JSON.parse(posted.body).font==='retro','post');
 for(const tile of tiles){
   tile.click();await $('apply').onclick();
   check(JSON.parse(posted.body).scene===cfg.scene,'scene POST');
 }
 window.fetch=async()=>({ok:false,json:async()=>({error:'UART'})});
 await $('apply').onclick();check($('feedback').textContent.includes('UART'),'missing ACK');
 window.fetch=async()=>{throw Error('offline')};await loadDevice();check(!connected,'lost');
 parent.document.body.textContent='PASS '+innerWidth+' '+frames.size;
})().catch(e=>parent.document.body.textContent='FAIL '+e.stack);
`;
fs.mkdirSync('build',{recursive:true});
for(const width of [320,360,390,768,1280]){
 const src=html.replace('</script>',test+'</script>').replaceAll('&','&amp;').replaceAll('"','&quot;');
 fs.writeFileSync('build/check.html','<!doctype html><body><iframe style="border:none" width="'+width+'" height="844" srcdoc="'+src+'"></iframe>');
 const args=['--headless','--disable-gpu','--disable-background-networking','--user-data-dir='+fs.mkdtempSync(path.resolve('build/profile-')),'--window-size='+width+',900','--virtual-time-budget=12000','--dump-dom',require('node:url').pathToFileURL(path.resolve('build/check.html')).href];
 if(process.env.ISOLATED_TEST)args.unshift('--no-sandbox');
 const r=spawnSync(process.env.CHROMIUM_PATH||'C:/Program Files/Google/Chrome/Application/chrome.exe',args,{encoding:'utf8',timeout:35000});
 const result=r.stdout?.match(/<body>(PASS|FAIL)[^<]+/)?.[0];
 console.log(r.status,result||r.error||r.stdout?.slice(-180)||r.stderr?.slice(-350));
 if(r.status!==0||result!=='<body>PASS '+width+' 17')process.exitCode=1;
}
