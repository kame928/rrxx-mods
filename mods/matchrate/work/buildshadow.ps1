Push-Location C:/rrxx/rrxx-recomp
. ./tools/env.ps1
Pop-Location
python work/buildshadow.py *> work/buildshadow.log
Get-Content work/buildshadow.log -Tail 2|ForEach-Object {$_.Substring(0,[Math]::Min(130,$_.Length))}
