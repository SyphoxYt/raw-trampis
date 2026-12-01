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

rem Read the root metadata version directly. This avoids PowerShell JSON output
rem formatting/encoding differences inside FOR /F command substitution.
set "VERSION="
for /f "tokens=2 delims=:, " %%v in ('findstr /c:"version" mod.json') do if not defined VERSION set "VERSION=%%~v"
if "%VERSION%"=="" (
    echo [ERROR] Could not read version from mod.json.
    pause
    exit /b 1
)
if /I not "%VERSION%"=="v6.0.8" (
    echo [ERROR] This publisher is prepared for v6.0.8, but mod.json says %VERSION%.
    pause
    exit /b 1
)

rem Read the version from the package's root mod.json with Windows tar.
rem This keeps the check independent of PowerShell JSON/ZIP behavior.
set "PACKAGE_VERSION="
for /f "tokens=2 delims=:, " %%v in ('tar -xOf "rawtrampis.mod.geode" mod.json ^| findstr /c:"version"') do if not defined PACKAGE_VERSION set "PACKAGE_VERSION=%%~v"
if "%PACKAGE_VERSION%"=="" (
    echo [ERROR] Could not read the root mod.json from rawtrampis.mod.geode.
    echo Rebuild the package with build.ps1, then try again.
    pause
    exit /b 1
)
if /I not "%PACKAGE_VERSION%"=="%VERSION%" (
    echo [ERROR] Package version %PACKAGE_VERSION% does not match mod.json version %VERSION%.
    echo Rebuild rawtrampis.mod.geode with build.ps1, then try again.
    pause
    exit /b 1
)
echo Package version matches mod.json: %PACKAGE_VERSION%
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
echo [1/4] Checking release docs and preparing the detailed changelog...
findstr /x /c:"# RawTrampis Pro %VERSION%" README.md >nul
if errorlevel 1 goto release_docs_failed
findstr /x /c:"# RawTrampis Pro %VERSION%" about.md >nul
if errorlevel 1 goto release_docs_failed
findstr /c:"description" mod.json | findstr /c:"%VERSION%" >nul
if errorlevel 1 goto release_docs_failed
findstr /b /c:"## %VERSION%" changelog.md >nul
if errorlevel 1 goto release_docs_failed
if not exist "release_notes_v6.0.8.md" goto release_docs_failed
findstr /b /c:"## %VERSION%" release_notes_v6.0.8.md >nul
if errorlevel 1 goto release_docs_failed
tar -xOf "rawtrampis.mod.geode" mod.json | findstr /c:"description" | findstr /c:"%VERSION%" >nul
if errorlevel 1 goto release_docs_failed
copy /y "release_notes_v6.0.8.md" "release_notes.tmp" >nul
if errorlevel 1 goto release_docs_failed
goto release_docs_ready

:release_docs_failed
    echo [ERROR] README, About, description, changelog, or release notes do not match %VERSION%.
    echo Update the v6.0.8 release files and try again.
    del /q release_notes.tmp >nul 2>&1
    pause
    exit /b 1

:release_docs_ready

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
git add -- src/hacks/Global/StretchResolution.cpp
git add -- release_notes_v6.0.8.md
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
