@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0"

echo ============================================
echo   RawTrampis Pro - GitHub Release Publisher
echo ============================================
echo.

if not exist "rawtrampis.mod.geode" (
    echo [ERROR] rawtrampis.mod.geode not found!
    echo Run build.ps1 first to build the .geode package.
    pause
    exit /b 1
)

for /f "usebackq delims=" %%v in (`powershell -NoProfile -Command "(Get-Content mod.json -Raw | ConvertFrom-Json).version"`) do set "VERSION=%%v"
if "%VERSION%"=="" (
    echo [ERROR] Could not read version from mod.json.
    pause
    exit /b 1
)
if /I not "%VERSION%"=="v6.0.6" (
    echo [ERROR] This publisher is prepared for v6.0.6, but mod.json says %VERSION%.
    pause
    exit /b 1
)

powershell -NoProfile -Command "Add-Type -AssemblyName System.IO.Compression.FileSystem; $z = [IO.Compression.ZipFile]::OpenRead('rawtrampis.mod.geode'); try { $entry = $z.GetEntry('mod.json'); if (-not $entry) { throw 'Package has no root mod.json' }; $reader = [IO.StreamReader]::new($entry.Open()); try { $packageVersion = ($reader.ReadToEnd() | ConvertFrom-Json).version } finally { $reader.Dispose() }; if ($packageVersion -ne '%VERSION%') { throw ('Package version ' + $packageVersion + ' does not match mod.json version %VERSION%') } } finally { $z.Dispose() }"
if errorlevel 1 (
    echo [ERROR] The .geode package does not match mod.json. Run build.ps1 before publishing.
    pause
    exit /b 1
)
echo Detected version from mod.json: %VERSION%
echo Package: rawtrampis.mod.geode
echo.

where gh >nul 2>&1
if errorlevel 1 (
    echo [ERROR] GitHub CLI ^(gh^) is not installed or not in PATH.
    echo Install it from https://cli.github.com/
    pause
    exit /b 1
)

gh auth status >nul 2>&1
if errorlevel 1 (
    echo You are not logged into GitHub CLI. Starting login...
    gh auth login
    if errorlevel 1 (
        echo [ERROR] GitHub login failed.
        pause
        exit /b 1
    )
)

echo.
echo [1/4] Updating README.md version header and extracting changelog...
powershell -NoProfile -Command "$ver = '%VERSION%'; if (Test-Path 'README.md') { $readme = Get-Content 'README.md' -Raw -Encoding UTF8; $readme = $readme -replace '^# RawTrampis Pro v[0-9]+\.[0-9]+\.[0-9]+', ('# RawTrampis Pro ' + $ver); Set-Content 'README.md' -Value $readme -NoNewline -Encoding UTF8 }; $cl = Get-Content 'changelog.md' -Raw -Encoding UTF8; $m = [regex]::Match($cl, '(?s)(## ' + [regex]::Escape($ver) + '.*?)(?=\r?\n---|\z)'); if ($m.Success) { $notes = $m.Groups[1].Value -replace '<c-[0-9a-fA-F]+>', '' -replace '</c>', ''; Set-Content 'release_notes.tmp' -Value $notes.Trim() -Encoding UTF8 } else { throw ('No changelog section found for ' + $ver) }"
if errorlevel 1 (
    echo [ERROR] Could not prepare v6.0.6 release notes.
    del /q release_notes.tmp >nul 2>&1
    pause
    exit /b 1
)

echo.
echo Release %VERSION% will commit tracked changes, push to GitHub, and create or update the GitHub release.
echo Untracked files are not included.
choice /c YN /n /m "Continue? [Y/N] "
if errorlevel 2 (
    del /q release_notes.tmp >nul 2>&1
    echo Cancelled. Nothing was committed or published.
    pause
    exit /b 0
)

echo.
echo [2/4] Committing and pushing tracked changes to GitHub...
git add -u
git diff --cached --quiet
if errorlevel 1 (
    git commit -m "Release %VERSION%"
) else (
    echo No new tracked changes to commit.
)
if errorlevel 1 (
    del /q release_notes.tmp >nul 2>&1
    echo [ERROR] Git commit failed.
    pause
    exit /b 1
)

git push
if errorlevel 1 (
    del /q release_notes.tmp >nul 2>&1
    echo [ERROR] git push failed.
    pause
    exit /b 1
)

echo.
echo [3/4] Publishing GitHub Release %VERSION% with changelog...
gh release view "%VERSION%" >nul 2>&1
if errorlevel 1 (
    gh release create "%VERSION%" "rawtrampis.mod.geode" --title "%VERSION%" --notes-file "release_notes.tmp"
) else (
    echo Release %VERSION% already exists. Updating notes and asset...
    gh release edit "%VERSION%" --title "%VERSION%" --notes-file "release_notes.tmp"
    if errorlevel 1 goto release_failed
    gh release upload "%VERSION%" "rawtrampis.mod.geode" --clobber
)

if errorlevel 1 goto release_failed
del /q release_notes.tmp >nul 2>&1

echo.
echo [4/4] Done! Release %VERSION% is live on GitHub with README and changelog updated.
echo Auto-updater will now detect %VERSION% and download rawtrampis.mod.geode.
echo.
pause
exit /b 0

:release_failed
del /q release_notes.tmp >nul 2>&1
echo [ERROR] Failed to publish GitHub release.
pause
exit /b 1
