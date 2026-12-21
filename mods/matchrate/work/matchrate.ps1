Push-Location C:/rrxx/rrxx-recomp
. ./tools/env.ps1
Pop-Location
python work/matchrate.py *> work/matchrate.log
Get-Content work/matchrate.log -Tail 2|ForEach-Object {$_.Substring(0,[Math]::Min(130,$_.Length))}


