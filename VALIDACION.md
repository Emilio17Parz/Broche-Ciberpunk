# Bitácora de validación · 17 de diciembre de 2026

## Fase 0

Git 2.56.1.windows.1, Node 24.22.1, Chrome 158.0.8127.38, Arduino CLI 1.5.1 incluido con Arduino IDE. El lanzador py no encuentra intérprete. Sin puertos COM enumerados por .NET. CIM denegado. No se pudo identificar la unidad ni confirmar revisión por fotos. Solo USB durante el diagnóstico.

- [Selector oficial](https://github.com/Xinyuan-LilyGO/T-PicoC3/blob/main/lib/TFT_eSPI/User_Setup_Select.h) y [Setup137](https://github.com/Xinyuan-LilyGO/T-PicoC3/blob/main/lib/TFT_eSPI/User_Setups/Setup137_LilyGo_TDisplay_RP2040.h) concuerdan en ST7789 135 × 240 con desplazamientos, CS5 DC1 RST0 MOSI3 SCK2 del Pico. BL4 figura comentado. Conservamos BL4, alimentación GP22 y botones GP6/7 pendientes de verificar contra la unidad. SPI de escritura sin MISO para liberar GP4. [API SPI](https://github.com/earlephilhower/arduino-pico/blob/master/libraries/SPI/src/SPI.h).
- [Prueba comunitaria en el repositorio de LilyGO](https://github.com/Xinyuan-LilyGO/T-PicoC3/issues/14) usa UART1 38400 con TX8 → RX6 y RX9 ← TX7 (Pico a la izquierda). CTS10/RTS11 del Pico frente a RTS4/CTS5 del C3. Nuestro código deja el control de flujo deshabilitado. No se pudo inspeccionar directamente el [PDF](https://github.com/Xinyuan-LilyGO/T-PicoC3/blob/main/Schematic/T-PicoC3.pdf). Verificar antes de programar. No puentear contactos.
- No se detectaron credenciales incrustadas en la revisión de código y búsqueda de patrones comunes. No conservar registros serie con contraseña. La carpeta original carecía de Git. Se inicializó cyberclip/auditoria, pero Windows bloquea .git/index.lock. Los commits locales están en build/history con el mismo árbol de trabajo. CyberClip.bundle permite recuperar el historial con git clone CyberClip.bundle CyberClip-recuperado en una carpeta nueva. No publicar el bundle ni build.

## Fase 1

Ambos comandos fallaron antes de compilar fuentes. Registros locales en build/pico.log y build/esp32.log. Core Philhower ausente del índice disponible. Hay archivos Espressif 3.3.11 pero CLI deniega acceso a Arduino15/packages y tmp y reporta plataforma no encontrada. No se instalaron dependencias. Tras autorizar la preparación del entorno y disponer de las bibliotecas del README, repetir desde la raíz con CLI disponible en PATH.

~~~powershell
node scripts/sync.cjs
arduino-cli core list
arduino-cli lib list
arduino-cli compile --fqbn rp2040:rp2040:rpipico firmware/pico
arduino-cli compile --fqbn esp32:esp32:esp32c3:CDCOnBoot=cdc firmware/esp32
~~~

Guardar versiones, tamaño y RAM estática por chip y repetir en limpio. No hay binarios verificados. El lienzo requiere 64 800 bytes por cálculo, sin contar objetos ni pilas.

## Fases 2 y 3

Prueba local con node tests/browser.cjs en Chrome headless sobre archivos del proyecto y perfil temporal. En este entorno aislado se usó ISOLATED_TEST=1 para desactivar el sandbox interno de Chrome por fallo del proceso GPU. Usar el modo normal fuera de este entorno. Resultado PASS 390 14 y PASS 1280 14. Se verificaron 14 cuadros distintos, selección aria-pressed, ancho sin desborde, ASCII, perfiles, inicio y parada de lista, controles, PNG, GIF, archivo y JSON inválidos, ausencia de equipo, estado mal formado, conexión simulada, token POST y desconexión. Las pruebas no comparan contra píxeles físicos. No se ejecutaron Playwright ni el simulador original por falta de Python y @napi-rs/canvas.

Pendientes de desarrollo tras medir memoria y validar el enlace: GIF animado, almacenamiento de imágenes en Pico con fragmentos, checksum y recuperación, listas autónomas y suspensión de Wi-Fi con reactivación probada. Sin medición de batería ni control automático. Ninguna promesa de autonomía.

## Pruebas físicas pendientes y recuperación

1. Identificar las dos caras, revisión, conector y orientación USB. Obtener respaldo verificable por chip o imágenes de fábrica coincidentes antes de cargar. Conservar los [ejemplos originales](https://github.com/Xinyuan-LilyGO/T-PicoC3). Sin respaldo, detenerse para acordar recuperación. Pedir permiso por chip.
2. Tras carga autorizada del Pico, mantener GP6 al arrancar. Comprobar barras roja, verde, azul, blanca y negra, contorno completo y etiquetas TOP L y BOT R. Soltar para iniciar UART. Verificar animación sin C3, GP6, GP7 corto y largo, brillo y ambas orientaciones. Registrar frame_us y heap por USB a 115200.
3. Desconectar e invertir USB. Identificar C3 y solicitar autorización independiente. Probar AP, token inválido (403), configuración inválida (400), guardado y cambio visible. Registrar uartMs y heap en /api/status sin copiar el token. ACK confirma procesamiento por el Pico, no una lectura óptica.
4. Probar arranque en ambos órdenes, pérdida de enlace (más de 8 s), rechazo de guardado (503), recuperación y 10 reinicios independientes comprobando configuración NVS. Si falla, detener cargas y conservar registros sin secretos. Para recuperar Pico identificar BOOTSEL con BOOT y RES y usar solo UF2 compatible autorizado. Para C3 confirmar el puerto y el mapa de particiones del respaldo antes de restaurar con autorización. No borrar memorias.
5. Medir corriente a 5, 20, 40 y 100 %, ahorro y BL apagado. Ensayo supervisado de 60 minutos fuera del cuerpo con temperatura instrumental al inicio y cada 10 minutos. Registrar valores, instrumento y anomalías. Pendientes todos los datos físicos.
6. No entregar para uso corporal sin comprobar cargador, corriente, polaridad, protección, aislamiento, carcasa y sujeción. Empaquetar solo tras validar, con guía de conexión privada, cable de datos, respaldo y versiones verificadas. No cargar puesto.

## Fase 4

CI propuesta solo para editor y sincronización. No se ha ejecutado en GitHub. Sin remoto ni publicación. Solicitar autorización antes de crear repositorio, subir código o activar Pages.

## Segunda sesión · 17 de diciembre de 2026

Esta sección actualiza el diagnóstico inicial. Las dos rutas proporcionadas contienen el mismo frente (SHA-256 idéntico). Sin reverso legible, V1.2 sigue pendiente de confirmación. No se incorporaron fotos al repositorio. El archivo oficial del esquemático se localizó en GitHub pero no se pudo leer el PDF.

- Orientación A observada en Windows mediante pnputil y .NET, COM9 con 2E8A:000A. [Asignación oficial de Raspberry Pi](https://github.com/raspberrypi/usb-pid/blob/main/Readme.md) para la interfaz CDC de RP2040. No identifica revisión de la placa ni contenido del firmware. Sin abrir el puerto. Para B desconectar, invertir solo la punta de la placa, reconectar y ejecutar ./scripts/usb.ps1. Una interfaz Espressif compartida por varios modelos requiere comprobación adicional antes de cargar.
- Se intentó instalar localmente el core y bibliotecas del Pico mediante scripts/build-pico.ps1 y Arduino CLI, y las dependencias JS por npm. Los accesos a GitHub, Arduino y npm fueron denegados por la red del entorno. El compilador ARM genérico detectado no incorpora el core Philhower, ArduinoJson ni los controladores Adafruit. Repetir ./scripts/build-pico.ps1 cuando haya acceso. No hay UF2 comprobado.
- Para el C3 se usó el SDK local Arduino-ESP32 3.3.11 y cJSON de ESP-IDF, sin descargar dependencias. El programa comprueba el ID de la respuesta UART y lee de vuelta la cadena NVS al modificarla. No reescribe configuraciones idénticas. El estado de la API refleja el enlace con el Pico. Los cambios temporales de GP7 no se guardan en NVS.
- node tests/contract.cjs comprobó estáticamente los 14 identificadores, igualdad del HTML servido, cabeceras y mensajes JSON de ejemplo. Máximo observado 285 bytes incluido LF para los casos generados. Sin medición del enlace. Chrome local con API simulada pasó 320, 360, 390, 768 y 1280 px, 14 escenas y envíos por ancho, y fallo simulado de ACK. Una primera ejecución a 360 quedó sin resultado y se amplió el tiempo virtual a 12 segundos. El ensayo se realizó en entorno aislado con ISOLATED_TEST=1.
- Origin vinculado en build/history a https://github.com/Emilio17Parz/Broche-Ciberpunk.git. El directorio .git de la raíz permanece bloqueado para escritura. Para consultar el historial desde la raíz usar git --git-dir=build/history --work-tree=. log --oneline. El bundle no guarda la URL de origin. Pendiente inspeccionar ramas, archivos, historial y Pages remotos, integrar en rama separada sin reescribir el historial y obtener autorización antes de publicar. Configuración prevista de Pages desde main y /docs. No se ejecutó ninguna operación remota de escritura.
- Segunda compilación C3 desde cero con node scripts/build-c3.cjs y ESP-IDF 5.5.5, aplicación build/c3-xv2VcB/app.bin de 1050032 bytes, SHA-256 2A0DD38CB44156A5F6463F2D9FEFC074B6EB48C1FE739116427AD008F3B84F6A. Esptool validó checksum y hash interno. Es una imagen de aplicación sin bootloader ni particiones. Parámetros provisionales de 4 MB DIO 80 MHz. No cargar sin verificar la flash real y obtener autorización.

## Tercera sesión

La orientación B expuso 303A:1001, USB Serial/JTAG de Espressif en COM10. Windows indicó dispositivo iniciado con usbser.inf, pero esptool 5.3.1 y .NET fallaron al configurar el puerto con error 31. El chip exacto, flash y seguridad quedan pendientes de lectura. Sin respaldo ni escritura en la placa. La red sigue denegando acceso de la terminal a GitHub y Arduino. No se publicó nada.

scripts/package-c3.ps1 generó el candidato local en build/candidate-c3. App de 1050032 bytes, bootloader de 18688, tabla de particiones de 3072 y boot_app0 de 8192. Image-info validó aplicación y bootloader. Comprobar los parámetros contra la unidad antes de programar. Se repitió node tests/contract.cjs con resultado satisfactorio.

## Cuarta sesión · reintento y relevo

Windows sigue enumerando COM10 con usbser.inf. Esptool 5.3.1 devolvió error Win32 31 al configurar el puerto y 4.5.1 tampoco consiguió abrirlo. No hay respaldo ni escritura. scripts/backup-c3.ps1 busca un único puerto serie 303A:1001, requiere identificación ESP32-C3 y 4 MB, consulta seguridad, lee la memoria y verifica el archivo. Solo se comprobó la ruta de fallo al abrir el puerto. El proceso puede reiniciar el dispositivo. No compartir build/private-backups.

Arduino CLI no pudo descargar los índices. Git y gh tampoco alcanzaron GitHub. El script local de Pico y la nueva tarea de CI fijan Philhower 6.5.0, ArduinoJson 7.4.3, BusIO 1.17.4, GFX 1.12.6 y ST7735/ST7789 1.11.0 como versiones candidatas. El workflow de firmware intenta compilar ambos chips de forma independiente sin cargar la placa. Pendiente de ejecución. Pasaron de nuevo node tests/contract.cjs y las 14 escenas a 320, 360, 390, 768 y 1280 px en Chrome con API simulada.

## Quinta sesión · pruebas físicas en la PC del usuario (Claude)

Todo lo siguiente se midió en la placa real, alimentada solo por USB y fuera del cuerpo.

**Publicación.** El remoto estaba vacío y privado. Se publicaron sin forzar `main` y `cyberclip/auditoria` (4fa6486). Con autorización del usuario el repositorio pasó a público y Pages se activó desde main /docs: https://emilio17parz.github.io/Broche-Ciberpunk/ responde 200 y es idéntico byte a byte a docs/index.html. El editor solo llama a la API cuando se sirve desde 192.168.4.1. El workflow Firmware (ejecución manual 50122683688) compiló ambos sketches en GitHub.

**ESP32-C3 por USB: bloqueado por el enlace físico.** 303A:1001, número de serie con MAC Espressif 7C:DF:A1:B4:98:04. CreateFile abre COM10, pero SetCommState y EscapeCommFunction fallan con Win32 31. OpenOCD por la interfaz JTAG (WinUSB) recibe LIBUSB_ERROR_PIPE al pedir descriptores. Se probó con reconexión limpia, con el procedimiento oficial IO9→GND de LilyGO («Method 2», hecho por el usuario) y en otro puerto del PC, donde Windows informó «Error de solicitud de descriptor de dispositivo». Se concluye que el enlace USB del lado C3 es eléctricamente marginal, con el cable actual o en la placa. No se leyó ni se escribió su flash. Pendiente: probar otro cable USB-C de datos.

**El C3 sí funciona por la UART interna.** Con `firmware/at-bridge` en el Pico (TX8 RX9 CTS10 RTS11 a 115200, según el ejemplo oficial esp_at_port.py) respondió `AT+GMR`: AT 2.3.0.0, SDK v4.3.1, Bin 2.3.0(MINI-1), `+UART_CUR:115201,8,1,0,1`, `+SYSRAM:186292,182320`. `AT+CWLAP` (modo 3, sin persistir) vio 7 redes, la de casa a −61 dBm. `+RFPOWER:78`. Decisión: no reflashear el C3, porque sin un USB fiable no habría forma de recuperarlo, y usar su ESP-AT desde el Pico.

**RP2040.** Detectado como RP2040 B2 con flash de 4096 KB. Antes de cargar se respaldó la flash completa con picotool, tras instalar WinUSB en «RP2 Boot (Interface 1)» con Zadig 2.9 de firma válida (Akeo). Dos lecturas de 4 MiB dieron el mismo SHA-256 3bdcdce6e8ea49ae13e03e78d32e8774e26d65c9f3afd91d94c066dd1ee5d54b, y `picotool verify` contra la flash dio OK. El respaldo está en build/private-backups, fuera de Git. Core Philhower 6.5.0 con las bibliotecas fijadas: el primer UF2 ocupaba 86 380 bytes; el final, con Wi-Fi, 109 556 bytes y 10 964 bytes de RAM global.

**Pantalla y botones**, confirmados visualmente por el usuario: Gothic Pop correcto, sin recortes ni basura en los bordes, y orientación horizontal correcta. GP6 apaga y enciende la retroiluminación; mantener GP7 cambia de escena. Cada cuadro tarda unos 25,5 ms en dibujarse (periodo de 66 ms, unos 15 fps) y el heap libre se mantiene estable en 180 844 bytes.

**Wi-Fi y API, pruebas reales desde el PC unido al AP** (script local; el Wi-Fi de casa se restauró después):
- Asociación WPA2 y DHCP: 192.168.4.2.
- `GET /`: 200 con gzip; la página descomprimida es idéntica a docs/index.html; 0,91 s.
- `GET /api/status`: 200 con token de 32 caracteres; 0,095 s. Con un Origin ajeno: 403.
- `POST /api/config`: token incorrecto → 403; Content-Type text/plain → 415; escena inválida → 400; configuración válida → 200 en 0,149 s, y `/api/status` refleja después la configuración guardada.
- **Celular del usuario:** pantalla de credenciales con GP7 al encender, conexión a la red, carga de la página, guardado y cambio visible en el broche. Todo correcto.

**Persistencia:** la configuración guardada por Wi-Fi se mantuvo tras recargar el firmware y en **10 de 10 reinicios** (BOOTSEL seguido de reboot, con USB conectado). En cada arranque el Pico reinicia el C3 con `AT+RST` y el Wi-Fi quedó activo (wifi=1). No se probó un corte de alimentación en frío distinto de la desconexión del usuario.

**Pendiente:** consumo y temperatura (no hay medidor), batería, carcasa, otro cable para el USB del C3, y repetir node tests/browser.cjs tras futuros cambios del editor (esta sesión no lo modificó; pasó a 320, 360, 390, 768 y 1280 px sin el modo aislado). No se recomienda el uso corporal hasta verificar la seguridad.

### Animaciones, composición y tipos de letra (misma sesión, a petición del usuario)

- Nuevos campos opcionales `layout` (both/anim/text) y `font` (pixel/sans/serif/mono/retro). Una configuración guardada sin ellos sigue siendo válida (probado: 200) y una fuente desconocida se rechaza (400). Hay tres escenas ASCII nuevas (donut, fire, plasma) y Matrix se reescribió como lluvia ASCII con degradado.
- Medido: el SPI tardaba 23,9 ms por cuadro porque el core alimenta clk_peri a 48 MHz (24 MHz de SPI máximo) aunque la CPU vaya a 200 MHz; con freq=133 el resultado era el mismo. Ahora se compila a 133 MHz y clk_peri se toma de clk_sys (dentro de especificación): SPI 17,4 ms. El UART del C3 sigue funcionando (wifi=1 en todos los arranques).
- Tiempo de cuadro en placa, enviando cada configuración por Wi-Fi real (periodo de 33 ms): escenas clásicas entre 19,8 y 22,1 ms (ondas 28,9), Matrix 21,5, fuego 23,6, plasma 28,2 y dona 33,0–34,0 ms. Unos 30 fps (antes ~15); la dona, unos 29. Las ASCII se optimizaron con glifos precalculados escritos en el búfer, una tabla de senos y trigonometría precalculada en la dona (antes 55, 44 y 37 ms).
- Las 4 combinaciones de layout (anim/text) × fuente (sans/serif) × tamaño (1/3) respondieron 200 con telemetría correcta. Tras el barrido se restauró la configuración del usuario.
- Pruebas: `node tests/contract.cjs` y `node tests/browser.cjs` (17 escenas, 320–1280 px, selectores nuevos, configuración heredada y POST con fuente) pasan. La vista previa web se revisó con capturas de Chrome. La revisión visual en la pantalla física de las escenas y fuentes nuevas depende del usuario.

### Escenas clásicas en ASCII (a petición del usuario, tras aprobar en su celular las escenas ASCII nuevas)

- Las 13 escenas geométricas se rehicieron como arte ASCII animado con sprites y campos de densidad en la misma rejilla, y el editor web las reproduce con la misma lógica. `cell()` recorta en los bordes de la rejilla, porque los sprites pueden salirse.
- Cada preset trae su composición: Gothic Pop con texto, «Solo texto» solo con texto y el resto solo animación. El usuario puede cambiarla.
- Medido en placa por Wi-Fi real: las escenas clásicas tardan entre 19,7 y 23,8 ms por cuadro (unos 30 fps); la configuración del usuario se restauró.
- Pasan `contract.cjs` (que ahora también compila el script del editor; esta vez detectó barras invertidas perdidas al generar el código) y `browser.cjs` en 5 anchos. La vista previa de las 17 escenas se revisó con capturas de Chrome. Falta que el usuario revise la pantalla física.

### Figuras «3D» sombreadas (a petición del usuario: «que se vean como la dona»)

- La calavera, los corazones, las estrellas de cinco puntas, las mariposas, los cubos, los murciélagos y las flores de sakura pasan a ser campos de distancia con relieve (normales), iluminados por una luz que se mueve y dibujados con la rampa ASCII. Bajo cada carácter va una silueta a media celda. La luna es una esfera con cráteres y el mar, un campo de alturas en perspectiva.
- Primera medición en placa, evaluando las formas en cada cuadro: murciélagos 442 ms, calavera 109 ms, mariposas 89 ms y corazones 64 ms por cuadro. Es demasiado lento porque el RP2040 no tiene FPU.
- Solución: cada variante (tamaño, fase de aleteo o paso de giro, 6 por figura) se calcula una sola vez en una arena de 16 KB que se vacía al cambiar de escena. En cada cuadro solo se recalcula la iluminación y se dibuja en posiciones de píxel, de modo que el movimiento es suave. La vista previa web usa la misma cuantización.
- Nueva medición en placa por Wi-Fi real: calavera 23,6 ms, corazones 25,5, estrellas 22,2, mariposas 26,3, cubos 22,7, murciélagos 29,3, sakura 23,5, mar 36,4, luna 36,5; el resto entre 19,9 y 33,8 ms. La memoria libre bajó de 174 KB a 156 KB. Se probó la configuración heredada (200) y una fuente inválida (400), y la configuración del usuario se restauró.
- Se corrigió un error que solo afectaba a la vista previa web: `mix()` devolvía `rgb()` y `rgb()` solo lee `#hex`, así que los colores mezclados dos veces salían negros. `contract.cjs` ahora lo comprueba, igual que el vaciado de la arena al cambiar de escena.
- Revisado en capturas 2× de dos momentos de la animación. Falta que el usuario revise la pantalla física.

### Mini reproductor por Bluetooth (iPhone, Apple Media Service): prueba de viabilidad

- El ESP-AT de fábrica del C3 (2.3.0.0, MINI-1) trae comandos BLE de servidor, cliente GATT y seguridad (`AT+CMD?`).
- En rol cliente (`AT+BLEINIT=1`) no puede anunciarse (`AT+BLEADVPARAM`/`AT+BLEADVSTART` devuelven ERROR). En rol servidor (`=2`) sí se anuncia con la solicitud del servicio AMS.
- Con el iPhone del usuario: «CyberClip» apareció en Ajustes > Bluetooth, se conectó y se enlazó con bonding (`+BLEAUTHCMPL:0,0`), en dos intentos y con el AP Wi-Fi funcionando a la vez.
- Bloqueo: estando conectado y enlazado, `AT+BLEGATTCPRIMSRV=0` respondió ERROR en los 7 intentos, el último 20 s después del enlace. Este firmware no permite leer servicios del iPhone en rol servidor. La documentación de 2.3.0.0 sugiere lo contrario, pero en la placa no funciona. Sin eso no se puede leer AMS (título, artista, estado).
- Conclusión: mostrar la canción requiere un firmware propio en el C3 (cliente AMS con NimBLE más el enlace UART al RP2040), y grabarlo exige recuperar el USB del C3 (otro cable o reparación). No se intentó una OTA a ciegas: no hay respaldo del C3 ni vía de recuperación si falla.
- Después se volvió a grabar el firmware principal del RP2040: telemetría a 24 ms por cuadro y Wi-Fi activo. La configuración y las credenciales del AP siguen intactas (sector leído).
