param([string]$src='search',[string]$name='search')
$env:TEMP=$PWD.Path; $env:TMP=$PWD.Path
clang -target x86_64-pc-windows-msvc -O3 -march=native -ffreestanding -fno-builtin -c "$src.c" -o "$name.obj"
if($LASTEXITCODE){throw 'compile failed'}
lld-link /dll /noentry /nodefaultlib /out:"$name.dll" "$name.obj"
if($LASTEXITCODE){throw 'link failed'}
