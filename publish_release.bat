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
set "RELEASE_NOTES=release_notes_%VERSION%.md"
powershell -NoProfile -ExecutionPolicy Bypass -File "validate_release.ps1" -ExpectedVersion "%VERSION%"
if errorlevel 1 (
    echo [ERROR] Release validation failed. Fix the specific error above, then run build.ps1 and retry.
    pause
    exit /b 1
)
echo Package version, description, DLL, and release docs validated.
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
copy /y "%RELEASE_NOTES%" "release_notes.tmp" >nul
if errorlevel 1 goto release_docs_failed
goto release_docs_ready

:release_docs_failed
    echo [ERROR] Could not prepare the validated %VERSION% release notes.
    echo Check %RELEASE_NOTES% and the %VERSION% documentation.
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
rem Explicitly stage the complete v6.2.1 release set and this release's source changes.
git add -- README.md about.md changelog.md mod.json publish_release.bat validate_release.ps1 "%RELEASE_NOTES%"
git add -- build.ps1 cmake/Translations.cmake src/hacks/Bot/MemoryPracticeFix.cpp src/hacks/Level/AutoDeafen.cpp local-translations/translations/en_US.lang.json local-translations/translations/ar_SA.lang.json
git add -- src/hacks/Global/StretchResolution.cpp
git add -- src/hacks/Level/AutoDeafen.cpp src/hacks/Level/SmartStartPos.cpp
git add -- src/modules/gui/gui.cpp src/modules/gui/cocos/cocos.cpp src/modules/gui/imgui/imgui.cpp src/main.cpp
git add -- src/modules/gui/imgui src/modules/gui/cocos/cocos.cpp
git add -- src/hacks/Global/HideTextAlerts.cpp src/hacks/Global/SafeMode.hpp src/hacks/Level/AutoDeafen.hpp
git add -- "%RELEASE_NOTES%" validate_release.ps1
git add -- src/hacks/Global/CustomBackground.cpp src/hacks/Global/LoadAudioToMemory.cpp src/hacks/Global/LockDelta.cpp src/hacks/Level/AutoMusicSync.cpp
git add -- src/hacks/Global/CBFToggle.cpp src/hacks/Player/NoWavePulse.cpp src/modules/gui/imgui/core/tab.cpp src/modules/gui/imgui/layouts/tabbed.cpp resources/translations/en_US.lang.json local-translations/translations/en_US.lang.json CMakeLists.txt life-ui/CMakeLists.txt life-ui/qml/components/LiquidSidebar.qml life-ui/src/LifeBackend.cpp
git add -- src/hacks/Player/LegacyWaveTrail.cpp
git add -- src/modules/keybinds/keyboard.cpp src/modules/gui/theming/manager.cpp src/modules/gui/imgui/layouts/sidebar.cpp src/modules/gui/imgui/layouts/panel.cpp
git add -- src/modules/gui/imgui/core/window.cpp src/modules/gui/imgui/core/window.hpp src/modules/gui/imgui/layouts/tabbed.cpp src/modules/gui/imgui/layouts/tabbed.hpp
git add -- cmake/IncludeLibs.cmake cmake/patches/gd-imgui-cocos-key-modifier-state.patch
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
