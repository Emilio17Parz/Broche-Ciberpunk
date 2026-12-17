# CyberClip Studio — funcionando en placa (USB, fuera del cuerpo)
Una suite para personalizar un broche digital sin servidor externo. Destinada a la **LILYGO T-PicoC3 RP2040 + ESP32-C3**, con TFT ST7789 de 135 × 240 píxeles; no es la T-Display-S3. La etiqueta comercial «Type Y» no identifica de manera inequívoca la revisión: verifica la serigrafía y el conector de tu unidad antes de flashear o conectar una batería.

## Qué incluye
- Editor web responsive: 17 animaciones de arte ASCII animado (rejilla de 40 × 16 caracteres). Las figuras (calavera, corazones, estrellas, mariposas, cubos, murciélagos, flores) son «3D» sombreadas como la dona: formas de distancia con relieve e iluminadas por una luz que se mueve, precalculadas una vez en la placa porque el RP2040 no tiene FPU. Escenas: calavera gótica, corazones, estrellas con estrella fugaz, lluvia Matrix, glitch, mariposas, mar, pixel party, murciélagos, luna, sakura, mini juego con marcador, dona 3D, fuego y plasma, además de «solo texto». Cada escena trae su composición por defecto (casi todas sin texto) y se puede cambiar, composición «animación + texto», «solo animación» o «solo texto», 5 tipos de letra (pixel, sans, serif, máquina de escribir y retro mini), texto editable de hasta 40 caracteres ASCII, texto editable de hasta 40 caracteres ASCII, colores, tamaño, velocidad, brillo, orientación y movimiento.
- Gothic Pop (tema Monster High por personalización del texto y calavera original de formas geométricas; sin logos ni imágenes oficiales), corazones, estrellas, Matrix, glitch, mariposas, ondas, pixel party, solo texto, glitch rosa, murciélagos, luna, sakura y juego retro.
- Vista previa en Canvas (aproximada, no envío de video); exportación/importación JSON.
- Firmware RP2040 (compilado a 133 MHz con el reloj de periféricos ligado al del sistema: SPI ~33 MHz, unos 30 fps medidos): dibuja las animaciones, gestiona botones y brillo, guarda la configuración en su flash y, en el segundo núcleo, controla el Wi-Fi del C3.
- Wi-Fi AP WPA2 del ESP32-C3 con su firmware ESP-AT de fábrica, servidor HTTP local y API con token, sin reprogramar el C3.
- Misma página en GitHub Pages y dentro de la placa (sin CDN, sin cuentas).
- Botón GP6: encender/apagar retroiluminación. GP7 reinicia la animación al soltarlo. Mantenerlo 800 ms cambia de escena temporalmente hasta la siguiente sincronización. Apagar la pantalla **no apaga eléctricamente toda la placa**.

## Arquitectura
```
Teléfono ── Wi-Fi AP WPA2 (2.4 GHz) ── ESP32-C3 (ESP-AT de fábrica)
                                          │ UART 115200 RTS/CTS (interna)
                                          ▼
                        RP2040 núcleo 1: AT + servidor HTTP + API
                        RP2040 núcleo 0: animación ─── SPI ─── ST7789
```

Un USB-C reversible permite programar los dos microcontroladores dependiendo de la orientación del cable. No se necesitan cables UART externos: el enlace es interno. Asignación provisional del proyecto (ver [bitácora](VALIDACION.md)) — RP2040 SPI MOSI GP3, SCK GP2, CS GP5, DC GP1, RST GP0, BL GP4, PWR_ON GP22; botones GP6/GP7; UART RP2040 TX8/RX9 y C3 TX7/RX6. El enlace inicial no utiliza RTS/CTS; si aparecen pérdidas, probar control de flujo GP10/11 y GPIO4/5 únicamente después de verificar el esquemático de la revisión y la configuración de ambos cores.

**Fuentes:**
- https://github.com/Xinyuan-LilyGO/T-PicoC3
- https://github.com/Xinyuan-LilyGO/T-PicoC3/issues/14
- https://github.com/Xinyuan-LilyGO/T-PicoC3/blob/main/Schematic/T-PicoC3.pdf
- https://lilygo.cc/en-us/products/t-pico
- https://www.tinytronics.nl/en/development-boards/microcontroller-boards/with-wi-fi/lilygo-t-picoc3-esp32-c3-rp2040-dual-mcu-with-1.14-inch-tft-display

## 1. Material
- Tu T-PicoC3, cable USB-A a USB-C **de datos** (si el puerto no distingue los chips al invertirlo, prueba otro cable).
- PC Windows con Arduino IDE 2 o Arduino CLI y Python 3 (para generar las cabeceras).
- Opcional, para la etapa posterior: carcasa rígida no conductora con separación entre batería y electrónica, clip, adaptador USB certificado de 5 V.
- **No compres todavía una batería por el nombre JST solamente.** El T-PicoC3 documentado por distribuidor tiene conector compatible Molex PicoBlade de 1.25 mm y cargador TP4054 4.2 V nominal/500 mA sin protección de batería. Confirma en tu revisión exacta el conector, polaridad y corriente; usa pack 1S LiPo nominal 3.7 V protegido, cuya ficha técnica permita esa corriente. Una batería de 1000 mAh es una posibilidad, no una garantía de compatibilidad ni de tamaño. Nunca conectes una celda de polaridad desconocida. Haz las primeras pruebas alimentando exclusivamente por USB. Antes de usar cerca del cabello, prueba temperatura, aislamiento y resistencia mecánica fuera de la cabeza; nunca cargues el prototipo puesto.

## 2. Probar el editor ya
Abre `docs/index.html` en tu navegador. El modo sin placa permite editar y exportar JSON, pero no guardar en el dispositivo.

Si prefieres un servidor de desarrollo:
```powershell
py -m http.server 8080 --directory docs
```
Visita http://localhost:8080.

## 3. Preparar Arduino IDE
Añade ambos índices de placas en Preferencias → URLs adicionales:
- https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
- https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json

Instala Raspberry Pi Pico/RP2040 por Earle F. Philhower y esp32 por Espressif Systems. Para el Pico instala desde el gestor ArduinoJson 7.x, Adafruit GFX Library, Adafruit ST7735 and ST7789 Library (y dependencias sugeridas).
No se usa el core Arduino Mbed RP2040, porque el código emplea métodos del core Philhower.

Genera las cabeceras desde la raíz cada vez que cambie el HTML o el contrato:
```powershell
node scripts/sync.cjs
```

### RP2040
1. Desconecta la batería. Conecta USB orientado hacia Pico (2E8A:000A). `./scripts/usb.ps1` lo confirma.
2. Compila con `./scripts/build-pico.ps1` (instala core y bibliotecas fijadas y genera `build/pico/pico.ino.uf2`).
3. Respalda antes de la primera carga: entra en BOOTSEL (BOOT + RES, o abrir el puerto a 1200 baudios) y `picotool save -r 0x10000000 0x10400000 respaldo.bin`. En Windows picotool necesita WinUSB en «RP2 Boot (Interface 1)» (Zadig). No subas el respaldo.
4. Carga con `picotool load -v -x build/pico/pico.ino.uf2` o copiando el UF2 a la unidad RPI-RP2. Mantén GP6 al encender para ver barras de color, borde y esquinas.

### Wi-Fi (ESP32-C3 con su firmware de fábrica)
El C3 trae de fábrica ESP-AT 2.3.0.0 (MINI-1), como documenta LilyGO. El Pico lo controla por la UART interna: crea el AP WPA2 `CyberClip-xxxx` con clave aleatoria de 12 caracteres (generada en el primer arranque y guardada en el Pico) y sirve el editor comprimido y la API. **No hace falta programar el C3.**

`firmware/esp32/esp32.ino` es una alternativa (servidor en el C3, protocolo JSON a 38400) que **no es compatible** con el firmware actual del Pico y no se ha cargado: en esta unidad el USB del C3 enumera pero falla en toda transferencia de control (error Win32 31 / LIBUSB_ERROR_PIPE, ver VALIDACION.md). `firmware/at-bridge` es un puente serie USB↔C3 para diagnóstico.

### Comprobaciones sin flashear

- En Windows usa `./scripts/usb.ps1` en cada orientación. Registra la pareja VID/PID, no supongas que el número COM es permanente.
- `node tests/contract.cjs` comprueba los identificadores, los límites de mensajes de ejemplo y la sincronización web.
- `node scripts/build-c3.cjs` usa los paquetes locales de Arduino15 en Windows (Espressif 3.3.11, esp-rv32 2601 y esptool 5.3.1). El C3 usa cJSON del SDK. Genera exclusivamente la aplicación y comprueba la imagen con image-info. No incluye gestor de arranque ni tabla de particiones.
- La configuración de compilación DIO 80 MHz, 4 MB es provisional. Confirmar flash, particiones y revisión antes de cualquier carga.

## 4. GitHub Pages

Editor publicado: https://emilio17parz.github.io/Broche-Ciberpunk/ (Pages desde main /docs, comprobado idéntico a docs/index.html). Desde ahí se edita y exporta; el guardado en el broche se hace en http://192.168.4.1 conectado a su Wi-Fi.

Destino solicitado [Emilio17Parz/Broche-Ciberpunk](https://github.com/Emilio17Parz/Broche-Ciberpunk). La carpeta docs incluye .nojekyll y el editor autónomo. El Pico entrega el mismo HTML (gzip) por Wi-Fi con la API local. Mantener la rama de trabajo separada hasta inspeccionar el historial remoto y acordar la publicación.

El editor es estático. Solo con autorización explícita para crear y publicar el repositorio y previa revisión del historial. En Settings → Pages elige Deploy from a branch → main → /docs. No incluyas contraseñas ni credenciales de red. El sitio de Pages sirve para editar y exportar/importar archivos; el control real se efectúa en el panel local del ESP32. No intentes solicitudes directas desde HTTPS público hacia HTTP privado: los navegadores restringen estas conexiones (mixed content/local network access). La página local funciona sin internet; el C3 no necesita iniciar sesión en GitHub.

Flujo de uso del regalo:
1. Enciende el dispositivo.
2. Para ver el nombre y la clave del Wi-Fi: mantén pulsado GP7 mientras conectas la alimentación; suéltalo para continuar.
3. Conecta el teléfono a esa red (acepta «sin internet») y abre http://192.168.4.1.
4. Elige animación, cambia texto, colores, brillo y velocidad.
5. Guarda. La pantalla cambia al instante y la configuración sobrevive a reinicios.

- GET /api/status: token efímero de sesión, configuración guardada y heap del Pico. Solo responde a Host/Origin 192.168.4.1.
- POST /api/config: JSON versión 1 + X-Clip-Token, mismo origen. Devuelve 200 solo tras aplicar la configuración y verificar su escritura en flash; 400/403/413/415 ante datos o accesos inválidos; 500 si falla la flash.
- Persistencia en la flash del RP2040 (último sector, con suma de comprobación y relectura tras escribir): nombre y clave del AP y diseño. Un guardado idéntico no reescribe la flash.
- UART interna RP2040 ↔ ESP32-C3 a 115200 con RTS/CTS (GP8/9/10/11), comandos ESP-AT. El Pico ejecuta `AT+SYSSTORE=0` antes de configurar el AP: la flash del C3 no se modifica. Si el C3 se reinicia o deja de responder 45 s, el Pico lo reconfigura.
- El AP no se conecta a internet ni a un router doméstico. El token evita comandos triviales de páginas ajenas; no es autenticación de internet. El firmware no está diseñado para exposición pública ni para redirigir puertos.

Ejemplo:
```json
{"v":1,"scene":"gothic","text":"MONSTER HIGH","fg":"#ff6bbe","bg":"#200c29","speed":5,"brightness":40,"size":2,"motion":"scroll","rotate":0}
```
Acentos se transliteran y emojis se sustituyen por '?'; el firmware inicial usa la fuente ASCII de Adafruit. Los caracteres especiales, fuentes personalizadas, GIF, carga de imágenes, escenas en playlist, lectura real de batería y apagado de energía quedan para una siguiente iteración. No se promete duración de batería hasta medir el consumo.

## 6. Pruebas y estado

Consulta [VALIDACION.md](VALIDACION.md) antes de cargar firmware. La aplicación C3 se compiló localmente con el SDK de Espressif. La compilación del Pico sigue pendiente. La prueba del navegador usa una API simulada.

- Ejecuta `node tests/browser.cjs` con Chrome instalado. CHROMIUM_PATH permite elegir el ejecutable.
- Pruebas complementarias con dependencias opcionales disponibles localmente mediante `node tests/test_editor_sim.cjs` y `py tests/test_editor.py`.
- Cada perfil admite border, bold y eco opcionales (0 o 1). Ahorro limita el brillo solicitado al 20 % y espacia los cuadros a 150 ms como mínimo. Falta medir el consumo.
- La lista de hasta 12 diseños vive en el almacenamiento del navegador por origen. La exportación JSON contiene solo el diseño actual. El taller permite pintar y guardar PNG de 240 × 135 e importar PNG o el primer cuadro GIF (512 KiB, dimensiones máximas 480 × 270). No envía imágenes ni listas a la placa.
