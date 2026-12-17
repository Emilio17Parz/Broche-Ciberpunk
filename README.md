# CyberClip Studio — prototipo en validación USB
Una suite para personalizar un broche digital sin servidor externo. Destinada a la **LILYGO T-PicoC3 RP2040 + ESP32-C3**, con TFT ST7789 de 135 × 240 píxeles; no es la T-Display-S3. La etiqueta comercial «Type Y» no identifica de manera inequívoca la revisión: verifica la serigrafía y el conector de tu unidad antes de flashear o conectar una batería.

## Qué incluye
- Editor web responsive: 14 animaciones procedurales, texto editable de hasta 40 caracteres ASCII, colores, tamaño, velocidad, brillo, orientación y movimiento.
- Gothic Pop (tema Monster High por personalización del texto y calavera original de formas geométricas; sin logos ni imágenes oficiales), corazones, estrellas, Matrix, glitch, mariposas, ondas, pixel party, solo texto, glitch rosa, murciélagos, luna, sakura y juego retro.
- Vista previa en Canvas (aproximada, no envío de video); exportación/importación JSON.
- Firmware RP2040 para dibujar localmente y controlar pantalla, encendido de retroiluminación y botones.
- Firmware C3: Wi-Fi AP protegido WPA, servidor HTTP local, API con token, persistencia NVS, UART con confirmación.
- Misma página en GitHub Pages y dentro de la placa (sin CDN, sin cuentas).
- Botón GP6: encender/apagar retroiluminación. GP7 reinicia la animación al soltarlo. Mantenerlo 800 ms cambia de escena temporalmente hasta la siguiente sincronización. Apagar la pantalla **no apaga eléctricamente toda la placa**.

## Arquitectura
```
Teléfono ── Wi-Fi local (AP, 2.4 GHz) ── ESP32-C3
                                          │ UART1 38400
                                          ▼
                               RP2040 ─── SPI ─── ST7789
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

### RP2040 primero
1. Desconecta la batería. Conecta USB orientado hacia Pico; verifica la identidad en Administrador de dispositivos/Arduino IDE. Si se requiere modo BOOTSEL, sigue el procedimiento BOOT + RESET del fabricante, sin puentear pines.
2. Abre `firmware/pico/pico.ino`, selecciona Raspberry Pi Pico (core Philhower), compila primero y carga solo cuando no existan errores.
3. Comprueba que la pantalla dibuje Gothic Pop incluso sin Wi-Fi. Verifica ambos botones y que no haya recortes.
4. Anota revisión, puerto, versiones y cualquier anomalía de rotación/color/pines.

### ESP32-C3 después
1. Desconecta por completo y da vuelta al conector USB-C de la placa. Selecciona el puerto que se identifique como ESP32-C3 USB/JTAG/serial, no Pico.
2. Abre `firmware/esp32/esp32.ino`, placa ESP32C3 Dev Module. Si el menú está disponible, habilita USB CDC On Boot para poder leer el monitor serie. Compila y carga.
3. Abre el monitor serie a 115200; al arrancar imprime nombre y contraseña aleatoria persistente para la red Wi-Fi. No hagas pública la contraseña.
4. Si no aparece por USB, **detente y revisa el procedimiento oficial y revisión**. No improvises puentes.
5. Desde el teléfono conéctate a esa red (acepta permanecer conectado aunque no haya internet), abre http://192.168.4.1. Debe decir Broche conectado después de recibir ACK del RP2040.
6. Elige una animación, modifica texto y pulsa Guardar en el broche. Comprueba la pantalla y reinicia sin borrar NVS para verificar persistencia.

### Comprobaciones sin flashear

- En Windows usa `./scripts/usb.ps1` en cada orientación. Registra la pareja VID/PID, no supongas que el número COM es permanente.
- `node tests/contract.cjs` comprueba los identificadores, los límites de mensajes de ejemplo y la sincronización web.
- `node scripts/build-c3.cjs` usa los paquetes locales de Arduino15 en Windows (Espressif 3.3.11, esp-rv32 2601 y esptool 5.3.1). El C3 usa cJSON del SDK. Genera exclusivamente la aplicación y comprueba la imagen con image-info. No incluye gestor de arranque ni tabla de particiones.
- La configuración de compilación DIO 80 MHz, 4 MB es provisional. Confirmar flash, particiones y revisión antes de cualquier carga.

## 4. GitHub Pages

Destino solicitado [Emilio17Parz/Broche-Ciberpunk](https://github.com/Emilio17Parz/Broche-Ciberpunk). La carpeta docs incluye .nojekyll y el editor autónomo. El servidor ESP32 entrega el mismo HTML por Wi-Fi con la API local. Mantener la rama de trabajo separada hasta inspeccionar el historial remoto y acordar la publicación.

El editor es estático. Solo con autorización explícita para crear y publicar el repositorio y previa revisión del historial. En Settings → Pages elige Deploy from a branch → main → /docs. No incluyas contraseñas ni credenciales de red. El sitio de Pages sirve para editar y exportar/importar archivos; el control real se efectúa en el panel local del ESP32. No intentes solicitudes directas desde HTTPS público hacia HTTP privado: los navegadores restringen estas conexiones (mixed content/local network access). La página local funciona sin internet; el C3 no necesita iniciar sesión en GitHub.

Flujo de uso del regalo:
1. Enciende el dispositivo.
2. Conecta el teléfono a su Wi-Fi exclusivo.
3. Abre la URL local.
4. Elige animación, cambia texto, colores, brillo y velocidad.
5. Guarda. La pantalla se actualiza y el C3 conserva la configuración.

## 5. API y datos
- GET /api/status: estado del enlace con el RP2040 por ACK/heartbeat, configuración, token efímero.
- POST /api/config: JSON versión 1 + X-Clip-Token, mismo origen. Devuelve confirmación solo tras ACK y persistencia; 503 si no responde la pantalla.
- Prefs NVS: contraseña de AP y configuración persistentes; recupera valores al reinicio.
- UART: JSON delimitado por salto de línea con ID y ACK, máximo 768 bytes. Heartbeat cada tres segundos, prueba de ausencia a ocho segundos.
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
