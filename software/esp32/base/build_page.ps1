$projectDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$page = Get-Content -LiteralPath (Join-Path $projectDir 'page.html') -Raw -Encoding utf8
if ($page.Contains(')PAGE"')) { throw 'HTML contains the C++ raw-string terminator.' }
$header = "#pragma once`nconst char PAGE[] PROGMEM = R`"PAGE(`n$page`n)PAGE`";`n"
Set-Content -LiteralPath (Join-Path $projectDir 'Page.h') -Value $header -Encoding utf8 -NoNewline
