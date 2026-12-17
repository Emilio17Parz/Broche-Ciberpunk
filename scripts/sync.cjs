const fs=require('node:fs');
process.chdir(require('path').resolve(__dirname,'..'));
const html=fs.readFileSync('docs/index.html','utf8').replaceAll('\r\n','\n');
if(html.includes(')CYBERCLIP"'))throw Error('Delimitador inv?lido');
for(const target of ['pico','esp32'])fs.copyFileSync('firmware/common/config.h','firmware/'+target+'/config.h');
fs.writeFileSync('CyberClip-Studio-editor.html',html);
fs.writeFileSync('firmware/esp32/web_page.h','#pragma once\n#include <pgmspace.h>\nstatic const char WEB_PAGE[] PROGMEM = R"CYBERCLIP('+html+')CYBERCLIP";\n');
