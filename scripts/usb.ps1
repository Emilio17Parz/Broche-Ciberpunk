# Read-only USB inventory. Do not open a COM port or toggle DTR/RTS.
$ErrorActionPreference = 'Stop'
$inventory = pnputil.exe /enum-devices /connected /bus USB /deviceids
if ($LASTEXITCODE) { throw "PnP enumeration failed ($LASTEXITCODE)" }
$found = foreach ($block in (($inventory -join "`n") -split "\n\s*\n")) {
  if ($block -notmatch 'VID_(2E8A|303A)&PID_([0-9A-F]{4})') { continue }
  $id = "$($Matches[1]):$($Matches[2])"
  $kind = switch ($id) {
    '2E8A:000A' { 'RP2040 SDK CDC' }
    '2E8A:0003' { 'RP2040 BOOTSEL' }
    '303A:1001' { 'Espressif USB Serial/JTAG - chip model unconfirmed' }
    default { 'Unknown model' }
  }
  $port = [regex]::Match($block,'COM[0-9]+').Value
  [pscustomobject]@{ USB=$id; Port=$port; Interface=$kind }
}
if ($found) { $found | Sort-Object USB,Port -Unique }
else { Write-Output 'No matching USB interface found' }
