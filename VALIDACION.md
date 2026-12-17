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
