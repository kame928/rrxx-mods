@echo off
chcp 65001 >nul
powershell.exe -NoProfile -Command "$ErrorActionPreference='Stop'; $p='C:\rrxx\camera-speed.txt'; $old=(Get-Content $p -Raw).Trim() -split '\s+'; function Read-Multiplier($label,$low,$high,$v){while($true){$s=(Read-Host ($label+'  '+$low+' - '+$high+'  [Enter = '+$v+']')).Trim(); if(!$s){return $v}; if($s -match '^([0-9]+(\.[0-9]+)?|\.[0-9]+)$' -and [double]$s -ge $low -and [double]$s -le $high){return $s};Write-Host '範囲内の数値を入力してください'}}; $a=Read-Multiplier 'Shift 高速倍率' 1 10 $old[0]; $b=Read-Multiplier 'Ctrl 低速倍率' 0.05 1 $old[1]; Set-Content -LiteralPath $p -Value ($a+' '+$b) -Encoding ascii; Write-Host ('保存しました  Shift x'+$a+'   Ctrl x'+$b)"
if not defined RR_TEST_SPEED pause
