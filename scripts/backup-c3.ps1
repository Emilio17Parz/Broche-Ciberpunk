# Queries ROM, reads flash into an ignored folder, verifies against hardware.
# esptool can reset the C3. It never writes flash in this script.
$ErrorActionPreference='Stop'
$esp="$env:LOCALAPPDATA\Arduino15\packages\esp32\tools\esptool_py\5.3.1\esptool.exe"
$ports=@(& "$PSScriptRoot\usb.ps1" | Where-Object { $_.USB -eq '303A:1001' -and $_.Port })
if($ports.Count -ne 1){throw 'Expected one Espressif serial interface. Run scripts/usb.ps1.'}
$serial=$ports[0].Port
function Invoke-ClipRead {
    param([string[]]$Arguments)
    if($Arguments[0] -notin 'flash-id','get-security-info','read-flash','verify-flash'){throw 'Unsupported operation'}
    $ErrorActionPreference='Continue'
    $output=& $esp --chip esp32c3 --port $serial --connect-attempts 2 @Arguments 2>&1
    $code=$LASTEXITCODE
    $safe=($output | ForEach-Object {"$_"} | Where-Object {$_ -notmatch 'MAC:|key digest|key purpose'}) -join "`n"
    if($code){throw $safe}
    return $safe
}
$id=Invoke-ClipRead -Arguments @('flash-id')
Write-Output $id
if($id -notmatch '(?im)Chip (?:type|is)\s*:?\s*ESP32-C3\b' -or $id -notmatch '(?im)Detected flash size:\s*4MB\b'){
    throw 'Check chip model and flash size manually. No backup created.'
}
$security=Invoke-ClipRead -Arguments @('get-security-info')
$security -split "`n" | Where-Object {$_ -match 'secure boot|flash encryption'}
$folder=Join-Path $PSScriptRoot ('..\build\private-backups\'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $folder -Force | Out-Null
$file=Join-Path $folder 'original.bin'
Invoke-ClipRead -Arguments @('read-flash','0','0x400000',$file) | Out-Null
if((Get-Item -LiteralPath $file).Length -ne 4194304){throw 'Incomplete backup'}
Invoke-ClipRead -Arguments @('verify-flash','0',$file) | Out-Null
(Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash | Set-Content (Join-Path $folder 'verified.sha256') -Encoding ASCII
Write-Output "Verified backup: $file"
