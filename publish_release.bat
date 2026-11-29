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
echo [1/3] Committing and pushing changes to GitHub...
git add -A
git diff --cached --quiet
if errorlevel 1 (
    git commit -m "Release %VERSION%"
) else (
    echo No new changes to commit.
)
git push
if errorlevel 1 (
    echo [ERROR] git push failed.
    pause
    exit /b 1
)

echo.
echo [2/3] Publishing GitHub Release %VERSION%...
gh release view "%VERSION%" >nul 2>&1
if errorlevel 1 (
    gh release create "%VERSION%" "rawtrampis.mod.geode" --title "%VERSION%" --notes "RawTrampis Pro %VERSION%"
) else (
    echo Release %VERSION% already exists. Updating asset...
    gh release upload "%VERSION%" "rawtrampis.mod.geode" --clobber
)

if errorlevel 1 (
    echo [ERROR] Failed to publish GitHub release.
    pause
    exit /b 1
)

echo.
echo [3/3] Done! Release %VERSION% is live on GitHub.
echo Auto-updater will now detect %VERSION% and download rawtrampis.mod.geode.
echo.
pause
