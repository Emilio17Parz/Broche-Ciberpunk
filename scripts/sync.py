from pathlib import Path
root=Path(__file__).resolve().parents[1]
for target in ('pico','esp32'):
    (root/'firmware'/target/'config.h').write_bytes((root/'firmware/common/config.h').read_bytes())
html=(root/'docs/index.html').read_text(encoding='utf-8')
(root/'CyberClip-Studio-editor.html').write_bytes(html.encode('utf-8'))
assert ')CYBERCLIP"' not in html
(root/'firmware/esp32/web_page.h').write_text('#pragma once\n#include <pgmspace.h>\nstatic const char WEB_PAGE[] PROGMEM = R"CYBERCLIP('+html+')CYBERCLIP";\n',encoding='utf-8')
print('Generated headers synchronized.')
