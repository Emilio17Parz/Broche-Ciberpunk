/* Offline build of the application only. Never opens USB. */
const fs=require('node:fs'),cp=require('node:child_process'),path=require('node:path');
process.chdir(path.join(__dirname,'..'));
require('./sync.cjs');
const base=process.env.LOCALAPPDATA.replaceAll('\\','/')+'/Arduino15/packages/esp32';
const hw=base+'/hardware/esp32/3.3.11',sdk=base+'/tools/esp32c3-libs/3.3.11';
const prefix=base+'/tools/esp-rv32/2601/bin/riscv32-esp-elf-';
const out=fs.mkdtempSync((fs.mkdirSync('build',{recursive:true}),'build/c3-'));
console.log(out);
const dirs=[hw+'/cores/esp32',...['WiFi','Network','FS','WebServer','Preferences','Hash','NetworkClientSecure'].map(n=>hw+'/libraries/'+n+'/src')];
const flags=['-c','-Os','-DF_CPU=160000000L','-DARDUINO=10607','-DARDUINO_ESP32C3_DEV','-DARDUINO_ARCH_ESP32','-DARDUINO_BOARD="ESP32C3_DEV"','-DARDUINO_VARIANT="esp32c3"','-DARDUINO_PARTITION_default','-DESP32=ESP32','-DCORE_DEBUG_LEVEL=0','-DARDUINO_RUNNING_CORE=0','-DARDUINO_EVENT_RUNNING_CORE=0','-DARDUINO_USB_MODE=1','-DARDUINO_USB_CDC_ON_BOOT=1','@'+sdk+'/flags/defines','-iprefix',sdk+'/include/','@'+sdk+'/flags/includes','-I'+sdk+'/dio_qspi/include','-I'+hw+'/variants/esp32c3',...dirs.map(d=>'-I'+d)];
const files=dirs.flatMap(d=>fs.readdirSync(d,{recursive:true}).filter(f=>/\.(cpp|c|S)$/.test(f)).map(f=>d+'/'+f));
const objects=files.map((_,i)=>out+'/'+i+'.o');
let index=0;
async function worker(){
 while(index<files.length){
  const i=index++,file=files[i],ext=file.split('.').pop();
  await require('node:util').promisify(cp.execFile)(prefix+(ext==='cpp'?'g++':'gcc')+'.exe',['@'+sdk+'/flags/'+ext+'_flags',...flags,file,'-o',objects[i]]);
 }
}
async function build(){
 await Promise.all(Array.from({length:4},worker));
 const run=(tool,args)=>cp.execFileSync(prefix+tool+'.exe',args,{stdio:'inherit'});
 run('g++',['@'+sdk+'/flags/cpp_flags',...flags,'-x','c++','firmware/esp32/esp32.ino','-o',out+'/app.o']);
 run('ar',['rcs',out+'/core.a',...objects]);
 run('g++',['-Wl,--Map='+out+'/app.map','-L'+sdk+'/lib','-L'+sdk+'/ld','-L'+sdk+'/dio_qspi','-Wl,--wrap=esp_panic_handler','-Wl,--wrap=esp_bt_mem_release','-Wl,--wrap=esp_bt_controller_mem_release','@'+sdk+'/flags/ld_flags','@'+sdk+'/flags/ld_scripts','-Wl,--start-group',out+'/app.o',out+'/core.a','@'+sdk+'/flags/ld_libs','-Wl,--end-group','-Wl,-EL','-o',out+'/app.elf']);
 run('size',[out+'/app.elf']);
 cp.execFileSync(base+'/tools/esptool_py/5.3.1/esptool.exe',['--chip','esp32c3','elf2image','--flash-mode','dio','--flash-freq','80m','--flash-size','4MB','--elf-sha256-offset','0xb0','-o',out+'/app.bin',out+'/app.elf'],{stdio:'inherit'});
 cp.execFileSync(base+'/tools/esptool_py/5.3.1/esptool.exe',['--chip','esp32c3','image-info',out+'/app.bin'],{stdio:'inherit'});
}
build().catch(e=>{console.error(e.stderr||e.message);process.exitCode=1});
