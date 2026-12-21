Push-Location C:/rrxx/rrxx-recomp
. ./tools/env.ps1
Pop-Location
python work/ropehair.py *> work/ropehair.log
Get-Content work/ropehair.log -Tail 2|ForEach-Object {$_.Substring(0,[Math]::Min(130,$_.Length))}

