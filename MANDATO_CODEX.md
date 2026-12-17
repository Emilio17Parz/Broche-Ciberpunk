# Mandato para Codex local: CyberClip Studio
Trabaja exclusivamente en este repositorio. Objetivo: convertir el prototipo v0.1 en un regalo estable para mi LilyGO T-PicoC3 Type Y. No inventes resultados. Primero diagnostica; no sobrescribas firmware ni borres memorias sin mi autorización explícita. No publiques ni uses servicios de IA externos sin autorización.

## Fase 0 — Auditar
- Inspecciona README, archivos, Git, Python, Node, Arduino CLI/IDE, versiones, puertos USB, identificación del dispositivo. Determina versión exacta de placa con foto de anverso/reverso proporcionada por mí.
- Contrasta esquemático y ejemplos oficiales de LilyGO; documenta SPI ST7789, GPIO de alimentación LCD, BL, botones, UART interno y posible RTS/CTS. No asumas que cualquier ESP32-C3 controla la TFT.
- Verifica que no aparezcan datos privados, claves o contraseñas en Git. Crea rama local de trabajo. Guarda log.
- Alimentar inicialmente solo por USB. Confirma revisión del cargador integrado, polaridad, conector y corrientes antes de sugerir pack. Nada de pruebas puesto en el cabello.

## Fase 1 — Compilar y validar cada chip
- Instala o detecta herramientas solo si autorizadas; registra versiones. Compila ambos sketches (Arduino-Pico Philhower y Espressif Arduino ESP32-C3) y corrige errores reales. No cambies pines por intuición.
- Ejecuta prueba ST7789 de color, orientación, límites, backlight, 240×135 y animación por USB. Después prueba UART bidireccional con ACK y heartbeat, reset de cada chip, arranque en cualquier orden, pérdida de comunicación.
- Pide aprobación antes de flashear cada chip. Usa cable de datos, identidad de puerto y orientación USB correcta. Conserva ejemplos/factory firmware y documenta recuperación; no puentear pines sin verificar.

## Fase 2 — Suite
- Mantén el diseño visual cyber Y2K responsivo y fácil de usar desde el teléfono. Completa vista previa acorde a la pantalla, los 9 estilos iniciales, textos propios, colores, velocidad, orientación y brillo. Tema Monster High con estética gótica pop: dibujos propios, sin copiar ilustraciones/logos oficiales. Agrega más variantes originales (glitch rosa, murciélagos, luna, sakura, juego retro), efectos configurables, marcos y tipografías compatibles.
- Implementa pixel-art editable, importación de imágenes y GIF: resolución 240×135, procesamiento 100% local, límites de tamaño, memoria/flash, formato RGB565 y compresión solo si están medidas. Evita transmitir video por UART; almacena assets en RP2040 con limitación, fragmentación, checksum y recuperación.
- Añade playlists y perfiles guardados; botones: ciclo de modo y apagado/encendido según pruebas.
- Brillo adaptado y protección por batería baja solo si existe medición real verificada; nunca inventes nivel. Modo ahorro y Wi-Fi configurable, con reactivación definida y temporización segura.
- Web local del ESP32, API con validación, límites, token, ACK, persistencia y recuperación. GitHub Pages será editor estático, no puente HTTPS→HTTP. Import/export de perfiles. No expongas puertos a internet.

## Fase 3 — QA
- Ejecuta pruebas JS y Playwright en escritorio/móvil; simula errores, falta de dispositivo, respuesta inválida y archivos inválidos. Verifica accesibilidad y renderización.
- Prueba compilación reproducible y registra tamaño de firmware, memoria libre, duración de frames y UART. Mide consumo real a varios brillos y modos (si hay medidor). Prueba 60 minutos fuera del cabello; registra temperaturas con instrumento; evita dejarlo cargando sin supervisión. Bloquea recomendación de uso hasta verificar carcasa e aislamiento.
- Prueba configuración persistente y recuperación tras reset 10 veces. No afirmes que las pruebas físicas pasaron si no está conectada la placa.
- Entrega firmware binario por chip únicamente después de compilar y comprobar; documento de instalación, empaquetado y checklist del regalo.

## Fase 4 — Git
- Commits locales por fase, README actualizada, .gitignore, script para generar web embebida, workflow de CI reproducible si es viable. No uses secretos en repositorio.
- Solicita aprobación antes de crear o publicar repo GitHub (cuenta Emilio17Parz si confirmo). Pages desde docs. Devuelve enlace real solo tras comprobarlo.
- Prioridad: primero pantalla y Wi-Fi funcionales en placa, luego funciones adicionales. Si falta memoria, tiempo o hardware, no improvises: deja listos los tests y documenta pendientes.

Al final informa: archivos modificados, compilación por chip, pruebas ejecutadas/omitidas, medidas reales, bugs, decisiones tomadas, instrucciones de continuación y siguiente paso.
