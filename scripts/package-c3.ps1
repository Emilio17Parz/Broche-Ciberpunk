$ErrorActionPreference='Stop'
$base="$env:LOCALAPPDATA\Arduino15\packages\esp32"
$tools="$base\hardware\esp32\3.3.11\tools"
$esp="$base\tools\esptool_py\5.3.1\esptool.exe"
$elf="$base\tools\esp32c3-libs\3.3.11\bin\bootloader_dio_80m.elf"
$out=Join-Path $PSScriptRoot '..\build\candidate-c3'
New-Item -ItemType Directory -Force $out | Out-Null
$app=Join-Path $PSScriptRoot '..\build\c3-xv2VcB\app.bin'
if((Get-FileHash $app).Hash -ne '2A0DD38CB44156A5F6463F2D9FEFC074B6EB48C1FE739116427AD008F3B84F6A'){throw 'Unexpected application'}
if((Get-Item $app).Length -gt 0x140000){throw 'Application exceeds ota_0'}
Copy-Item $app "$out\app.bin"
& $esp --chip esp32c3 elf2image --flash-mode dio --flash-freq 80m --flash-size 4MB -o "$out\bootloader.bin" $elf
if($LASTEXITCODE -or (Get-Item "$out\bootloader.bin").Length -gt 0x8000){throw 'Bootloader'}
& "$tools\gen_esp32part.exe" -q "$tools\partitions\default.csv" "$out\partitions.bin"
if($LASTEXITCODE){throw 'Partitions'}
Copy-Item "$tools\partitions\boot_app0.bin" "$out\boot_app0.bin"
foreach($image in 'app','bootloader'){
  $info=& $esp --chip esp32c3 image-info "$out\$image.bin"
  if($LASTEXITCODE -or !($info -match 'Chip ID: 5 ') -or !($info -match 'Checksum: .*\(valid\)') -or !($info -match 'Validation hash: .*\(valid\)')){throw "Invalid $image"}
}
Get-ChildItem "$out\*.bin" | ForEach-Object {"$($_.Name) $($_.Length) $((Get-FileHash $_.FullName).Hash)"} | Tee-Object -FilePath "$out\manifest.txt"
