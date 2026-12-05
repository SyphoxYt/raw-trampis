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

rem Fail before asking for GitHub credentials if the local index is unreadable.
git rev-parse --is-inside-work-tree >nul 2>&1
if errorlevel 1 goto git_repo_failed
git rev-parse --verify HEAD >nul 2>&1
if errorlevel 1 goto git_repo_failed
git status --porcelain --untracked-files=no >nul 2>&1
if errorlevel 1 goto git_repo_failed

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

rem Geode packages are checksummed; never overwrite a release tag or its asset.
gh release view "%VERSION%" >nul 2>&1
if not errorlevel 1 (
    echo [ERROR] GitHub release %VERSION% already exists.
    echo Geode release assets are immutable; bump the version and create a new tag instead of replacing it.
    pause
    exit /b 1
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
echo Release %VERSION% will commit tracked changes, push to GitHub, and create a new GitHub release.
echo Only release inputs listed by this script are added from untracked files; unrelated untracked files are excluded.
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
rem Explicitly stage the release documents, build metadata, Life close-path fix,
rem and license notices for the version read from mod.json.
git add -- README.md about.md changelog.md mod.json publish_release.bat validate_release.ps1 "%RELEASE_NOTES%"
git add -- build.ps1 cmake/Translations.cmake src/hacks/Bot/MemoryPracticeFix.cpp src/hacks/Level/AutoDeafen.cpp local-translations/translations/en_US.lang.json local-translations/translations/ar_SA.lang.json
git add -- src/hacks/Global/StretchResolution.cpp
git add -- src/hacks/Level/AutoDeafen.cpp src/hacks/Level/SmartStartPos.cpp
git add -- src/modules/gui/gui.cpp src/modules/gui/cocos/cocos.cpp src/modules/gui/imgui/imgui.cpp src/main.cpp
git add -- src/modules/gui/imgui src/modules/gui/cocos/cocos.cpp
git add -- src/hacks/Global/HideTextAlerts.cpp src/hacks/Global/SafeMode.hpp src/hacks/Level/AutoDeafen.hpp
git add -- "%RELEASE_NOTES%" validate_release.ps1
git add -- src/hacks/Level/ShadowMode.cpp src/hacks/Level/DecorativeObjectIDs.hpp
if errorlevel 1 goto git_stage_failed
git add -- local-translations/translations resources/translations
if errorlevel 1 goto git_stage_failed
git add -- life-ui/src/LifeRuntime.cpp src/hacks/Life/LifeHooks.cpp src/hacks/Player/LegacyWaveTrail.cpp
git add -- resources/Licenses/GPL-3.0.txt resources/Licenses/LGPL-3.0.txt resources/Licenses/MIT-SimplePatchLoader.txt resources/Licenses/Qt-6.8.3-NOTICE.txt
git add -- README.md about.md changelog.md mod.json publish_release.bat validate_release.ps1 "%RELEASE_NOTES%"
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
gh release create "%VERSION%" "rawtrampis.mod.geode" --title "%VERSION%" --notes-file "release_notes.tmp"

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

:git_repo_failed
    echo [ERROR] Git cannot read this repository or its index.
    echo Back up and repair .git\index, then retry. Nothing was committed or published.
    pause
    exit /b 1

:git_stage_failed
    del /q release_notes.tmp >nul 2>&1
    echo [ERROR] Git could not stage all release inputs. Nothing was committed or published.
    pause
    exit /b 1
