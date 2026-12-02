$OutputDirectory = if ($args.Count -gt 0) { $args[0] } else { Join-Path $PSScriptRoot 'release' }
$ErrorActionPreference = 'Stop'
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$msbuild = & $vswhere -latest -products '*' -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) { throw 'Visual C++ Build Tools and MFC are required.' }
$output = [IO.Path]::GetFullPath(($OutputDirectory))
$intermediate = Join-Path $output 'obj\'
& $msbuild (Join-Path $PSScriptRoot 'HwpUserAction\HwpUserAction.vcxproj') /p:Configuration=Release /p:Platform=Win32 /p:PlatformToolset=v143 /p:WindowsTargetPlatformVersion=10.0 "/p:OutDir=$output" "/p:IntDir=$intermediate" /verbosity:minimal /nologo
if ($LASTEXITCODE -ne 0) { throw 'Native add-on build failed.' }
Write-Output (Join-Path $output 'HwpUserAction.dll')
