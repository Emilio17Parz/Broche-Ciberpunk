# Local installation and compilation only. No upload, reset or serial connection.
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$cli = Join-Path $env:LOCALAPPDATA 'Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe'
if (!(Test-Path -LiteralPath $cli)) { $cli = (Get-Command arduino-cli.exe).Source }
$env:ARDUINO_DIRECTORIES_DATA = Join-Path $root 'build\arduino'
$env:ARDUINO_DIRECTORIES_USER = Join-Path $root 'build\sketchbook'
$env:ARDUINO_DIRECTORIES_DOWNLOADS = Join-Path $root 'build\downloads'
$env:ARDUINO_BUILD_CACHE_PATH = Join-Path $root 'build\cache'
$index = 'https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json'
function Invoke-ClipArduino {
    & $cli @args
    if ($LASTEXITCODE) { throw "Arduino CLI failed ($LASTEXITCODE)" }
}
node (Join-Path $PSScriptRoot 'sync.cjs')
if ($LASTEXITCODE) { throw 'Sync failed' }
Invoke-ClipArduino core update-index --additional-urls $index
Invoke-ClipArduino core install rp2040:rp2040@6.5.0 --additional-urls $index
Invoke-ClipArduino lib update-index
Invoke-ClipArduino lib install --no-deps 'ArduinoJson@7.4.3' 'Adafruit BusIO@1.17.4' 'Adafruit GFX Library@1.12.6' 'Adafruit ST7735 and ST7789 Library@1.11.0'
Invoke-ClipArduino core list
Invoke-ClipArduino lib list
Invoke-ClipArduino compile --fqbn rp2040:rp2040:rpipico:freq=133 --build-path (Join-Path $root 'build\pico') (Join-Path $root 'firmware\pico')
