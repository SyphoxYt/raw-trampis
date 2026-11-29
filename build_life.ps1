$ErrorActionPreference = "Stop"
$project = $PSScriptRoot
$root = Split-Path -Parent $project
$tools = Join-Path $root "tools"
$qtRoot = Join-Path $tools "Qt\6.8.3\msvc2022_64"
$cmakeBin = Join-Path $tools "cmake-3.31.8\cmake-3.31.8-windows-x86_64\bin"
$ninjaBin = Join-Path $tools "ninja"

if (-not (Test-Path (Join-Path $qtRoot "bin\windeployqt6.exe"))) {
    throw "Qt 6.8.3 MSVC2022 x64 not found at $qtRoot"
}

$env:PATH = (@($cmakeBin, $ninjaBin, (Join-Path $qtRoot "bin"), $env:PATH) | Where-Object { $_ } | Select-Object -Unique) -join ";"

$vswhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path $vswhere)) { throw "vswhere.exe not found." }
$vsInstall = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vsInstall) { throw "Visual Studio C++ toolchain not found." }
$devCmd = Join-Path $vsInstall "Common7\Tools\VsDevCmd.bat"
$devVars = & $env:ComSpec /d /c "call `"$devCmd`" -no_logo -arch=x64 -host_arch=x64 >nul && set"
if ($LASTEXITCODE -ne 0) { throw "VsDevCmd initialization failed." }
foreach ($line in $devVars) {
    if ($line -match '^([^=]+)=(.*)$') { Set-Item -Path "Env:$($matches[1])" -Value $matches[2] }
}

$localSdk = Join-Path $tools "WindowsSDK-NuGet\c"
$localSdkVersion = "10.0.26100.0"
$localSdkInclude = Join-Path $localSdk "Include\$localSdkVersion"
if (Test-Path (Join-Path $localSdkInclude "um\Windows.h")) {
    $env:WindowsSdkDir = "$localSdk\"
    $env:WindowsSDKVersion = "$localSdkVersion\"
    $env:UniversalCRTSdkDir = "$localSdk\"
    $env:UCRTVersion = "$localSdkVersion"
    $env:INCLUDE = (@((Join-Path $localSdkInclude "ucrt"), (Join-Path $localSdkInclude "shared"), (Join-Path $localSdkInclude "um"), (Join-Path $localSdkInclude "winrt"), (Join-Path $localSdkInclude "cppwinrt"), $env:INCLUDE) | Where-Object { $_ }) -join ";"
    $env:LIB = (@((Join-Path $localSdk "ucrt\x64"), (Join-Path $localSdk "um\x64"), $env:LIB) | Where-Object { $_ }) -join ";"
}

$lifeSrc = Join-Path $project "life-ui"
$lifeBuild = Join-Path $project "build-life"
$deployDir = Join-Path $project "resources\life"

cmake -S $lifeSrc -B $lifeBuild -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH="$qtRoot" `
    -DCMAKE_C_COMPILER=cl `
    -DCMAKE_CXX_COMPILER=cl
if ($LASTEXITCODE -ne 0) { throw "CMake configure for RawTrampisLife failed ($LASTEXITCODE)" }

cmake --build $lifeBuild --parallel 4
if ($LASTEXITCODE -ne 0) { throw "Build for RawTrampisLife failed ($LASTEXITCODE)" }

$exeBuilt = Join-Path $lifeBuild "RawTrampisLife.exe"
if (-not (Test-Path $exeBuilt)) { throw "Missing $exeBuilt after build" }

if (Test-Path $deployDir) {
    Remove-Item -LiteralPath $deployDir -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $deployDir | Out-Null
Copy-Item -LiteralPath $exeBuilt -Destination (Join-Path $deployDir "RawTrampisLife.exe") -Force

& (Join-Path $qtRoot "bin\windeployqt6.exe") `
    --release `
    --no-translations `
    --no-compiler-runtime `
    --qmldir (Join-Path $lifeSrc "qml") `
    (Join-Path $deployDir "RawTrampisLife.exe")
if ($LASTEXITCODE -ne 0) { throw "windeployqt6 failed ($LASTEXITCODE)" }

# Copy MSVC runtime DLLs if missing so end-users never hit VCRUNTIME140.dll errors
$vcRedist = @("vcruntime140.dll", "vcruntime140_1.dll", "msvcp140.dll", "msvcp140_1.dll", "concrt140.dll")
$sys32 = Join-Path $env:SystemRoot "System32"
foreach ($dll in $vcRedist) {
    $srcDll = Join-Path $sys32 $dll
    if (Test-Path $srcDll) {
        Copy-Item -LiteralPath $srcDll -Destination (Join-Path $deployDir $dll) -Force
    }
}

Write-Host "Deployed RawTrampisLife + Qt 6 runtime to: $deployDir"
Get-ChildItem -Path $deployDir -Recurse | Measure-Object -Property Length -Sum | ForEach-Object {
    Write-Host ("Total files: {0}, Total size: {1:N2} MB" -f $_.Count, ($_.Sum / 1MB))
}

$lifeZip = Join-Path $project "resources\RawTrampisLife.zip"
if (Test-Path $lifeZip) {
    Remove-Item -LiteralPath $lifeZip -Force
}
Add-Type -AssemblyName System.IO.Compression.FileSystem
[System.IO.Compression.ZipFile]::CreateFromDirectory(
    $deployDir,
    $lifeZip,
    [System.IO.Compression.CompressionLevel]::Optimal,
    $false
)
$zipMb = (Get-Item $lifeZip).Length / 1MB
Write-Host ("Bundled RawTrampisLife.zip for .geode packaging: {0:N2} MB" -f $zipMb)
