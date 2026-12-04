# RawTrampis Pro v6.2.1

## v6.2.1

### Fixed
- Route ImGui mouse-wheel movement directly to the tab content under the pointer. This avoids scroll capture getting stuck on another window or after menu animations and Auto Sort, and keeps scrolling usable with modifier state set.

### Release
- Updated source/package and Life versions, visible labels, description, README, About, changelog, release notes, and publisher staging to v6.2.1. Built locally for testing; not published.

## v6.2.0

### Fixed
- First launch measures every panel expanded and off-screen before applying the same Auto Sort routine as the interface button.
- Auto Sort uses preserved expanded dimensions for collapsed tabs; UI Scale changes refresh those dimensions and revalidate the layout.
- Invalid theme schemas are rejected before active theme state changes, and imported font sizes are clamped before ImGui applies them.
- Keep mouse-wheel scrolling available after rebinding by no longer overwriting event-driven ImGui modifiers with stale Cocos key state.

### Release
- Updated source/package and Life versions, visible labels, description, README, About, changelog, release notes, and publisher staging to v6.2.0. Local test build only; not published.


## v6.1.9

### Fixed
- **Keybind and wheel scrolling:** synchronize modifier releases from the key manager and clear stale ImGui capture after menu close. This prevents a remapped menu key or bare Control binding from leaving wheel input stuck until Tab is pressed.
- **Scaling:** align Sidebar and Panel dimensions with the effective DPI/user scale, keep each layout within the visible viewport, and cap extreme combined scale at 2.5x.

### Changed
- **Legacy Wave Trail placement:** group it in Level alongside Legacy Trail and the other legacy controls while retaining its player-trail rendering behavior.

### Release
- Updated source, package, visible version labels, description, README, About, changelog, release notes, and publisher staging to v6.1.9. Built for local testing; not published.

## v6.1.8

### Added
- **Legacy Wave Trail:** draw the classic 2.1 wave path directly with RawTrampis' integrated renderer, including offset-path and crossing fixes. No separate mod is required.
- **CBF Extrapolate:** expose an in-menu toggle below Frame Extrapolation when the optional `square3ang.cbfextrapolate` v2.4.0+ module is installed.
- **Click Between Frames settings:** move Click Between Frames into the Player tab and place Click Between Steps in its expandable settings.

### Fixed
- On the first launch after this update, arrange tabs with the same placement algorithm used by Auto Sort and save the result.
- Corrected first-launch sorting to call the exact same reset routine as Auto Sort Tabs, including installs that already opened an earlier v6.1.8 build.
- Set the default Cheat Indicator scale to 1.0 and migrate the old 0.5 default once while preserving other custom scale values.
- Restore native mouse-wheel scrolling for long ImGui tab contents without showing the scrollbar.

### Release
- Synced package metadata, source and Life versions, visible labels, README, About, changelog, release notes, and publisher staging to v6.1.8. This is a local test build and is not published.

## v6.1.7

### Fixed
- Prevent the normal Auto Deafen percentage from triggering during a StartPos run unless the specific StartPos percentage option is enabled and an enabled rule matches.
- Shorten that option's label to **StartPos Settings**.
- Restore the configured deafen chord immediately when a failed attempt is detected, before restarting from 0%.
- Move StartPos-specific deafen rules into Auto Deafen's settings, next to Death Limit and Include Practice; Smart StartPos keeps its own behavior settings.

### Release
- Updated the mod, Life UI, release description, documentation, and publisher staging to v6.1.7. This build is for local testing and has not been published.

## v6.1.6

### Fixed
- Corrected the Shortcuts window's default stack position for first launch and Auto Sort Tabs.
- Keep an open module-settings popup attached to its window while the menu close animation runs.
- Renderer changes now wait until the active settings callback finishes and fully tear down the previous menu renderer before initializing the next one, preventing duplicated UI after switching between ImGui and Cocos.
- Cocos popup cleanup now clears stored node pointers before removal, avoiding reentrant teardown with stale state.
- ImGui shutdown clears old popup/action state, restores normal input and cursor behavior, and closes the old menu before the next renderer starts.

### Release
- Updated the mod, Life UI, release description, documentation, and publisher staging to v6.1.6. This build is for local testing and has not been published.

## v6.1.5

### Fixed
- Fixed the Label Settings ImGui assertion by enforcing a nonzero separator size after DPI scaling and preserving a valid scale through zero-sized display updates.
- Improved mouse-wheel scrolling through long tabs, including Level, while keeping the draggable scrollbar hidden.

### Added
- Added **Auto Sort Tabs** to restore and persist the default organized positions of tab windows.
- Replaced the mod icon with the supplied gradient RT logo.

### Release maintenance
- Synchronized source/package/Life versions, descriptions, README, About, changelog, release notes, and publisher staging to v6.1.5. The local package is for testing and was not published.

## v6.1.2

### Added
- Trail Cutting starts a new wave-trail segment at gravity changes.
- Custom Background provides a menu background color control.
- Load Audio to Memory preloads music while enabled; this trades memory use for reduced streaming.
- Lock Delta sets a fixed simulation interval, with optional multi-step catch-up to real elapsed time.
- Auto Music Sync checks the level clock on single-song levels and corrects drift above a configurable threshold.
- All Passable now supports solid, hazard, slope, and other-object categories.
- No Particles adds a player-burst category, and Classic Particles keeps particle emitters running while hiding newer bursts.
- Added a Geode display selector for Windowed, Fullscreen, and Borderless Classic modes.

### Fixed
- Removed duplicate wave-trail updates on the first update.
- Restored original collision flags for objects when All Passable or a category is turned off.

### Release maintenance
- Updated v6.1.2 metadata, docs, Life bundle, translations, and publisher validation. The build script packages without requiring a Geode install profile; the publisher has not been run.

## v6.1.1

- Added optional confirmation before quitting a level.
- Added No Death X and No Playtest Zoom editor controls. No Playtest Zoom works even when the editor zoom-extension feature is off.
- Added No Wave Trail with visibility restoration when disabled.
- Classic Particles now hides 2.2 dash/swing burst emitters without stopping them, so the emitters remain reusable.
- Added replay auto-save on level exit and a visible JSON/GDR/GDR2 import-convert action.
- Added replay state/input count, Session Time, and run Jumps label variables.
- Added a conservative Pointercrate-reference cheat-indicator mode and a separate Disable Cheats toggle. Indicator ruleset affects color only and never blocks gameplay.
- Added independent portal and player-burst particle controls, and restored particle visibility when the parent No Particles option is turned off.
- Auto Deafen can now require a configurable maximum number of deaths at its progress threshold. Death count persists across retries for the current level session; Practice Mode triggering has a separate option.
- Added Hide Text Alerts to suppress Geometry Dash's in-game text alert popups.
- Hardened Legacy Trail's point-count bound and Custom Wave Trail's polygon handling.
- Bumped the settings-import prompt marker and synchronized release metadata and docs to v6.1.1.
- Constrained the optional Globed dependency to the API-compatible 2.1.4–2.2.x range for the Geode 5.11.2 build.

## v6.1.0

- Stretched aspect modes now retain Geometry Dash's original vertical coordinate layout, use Exact Fit across the complete drawable viewport, and restore the original design size and policy when disabled.
- Settings migration scans installed Geode menu save/config folders, including unloaded mods, and recognizes Mega Hack profile JSON by its structure. Compatible values are matched by key and type; unsupported settings are skipped. Existing installs receive a fresh v6.1.0 import prompt.
- Frame Extrapolation predicts angular movement alongside player position and restores the true state before simulation and on disable/reset.
- Refreshed release description, version labels, documentation, and publisher checks for v6.1.0. The publisher has not been run.

## v6.0.9

- Fixed stretch mode being reset by Geometry Dash viewport changes. The selected Exact Fit design resolution is now reapplied after those changes to keep the camera and viewport aligned.
- Added 1280×960 and 1024×768 stretch modes.
- Updated release metadata and documentation.

## v6.0.8

- Added four resolution choices to Interface settings: Default, 1720×1080, 1440×1080, and 1080×1080. The three stretched modes use Exact Fit so the image fills the window without black bars.
- Added independent controls for stretching menu text and in-level text. Disable either option to preserve the proportions of that text while the rest of the frame is stretched.
- Versioned the main mod and Qt Life runtime to v6.0.8; refreshed the release documentation and publisher checks.

## Previous release: v6.0.7

- Broader first-launch settings detection for Mega Hack, Eclipse Menu, OpenHack, BetterEdit, QOLMod, Nova, and compatible installed Geode menus. The queued prompt identifies the detected source, and the check retries on a later menu entry if no compatible source file is present.
- Mega Hack v9 imports supported enabled features from its active profile along with compatible numeric and boolean options. Geode menu configuration is matched recursively by setting key; unmatched settings are left alone.
- RAWTRAMPIS LIFE accepts Escape and X to close, with X ignored while a text field is active.
- FPS/TPS controls show integer labels. Frame Extrapolation follows the TPS Bypass capped time-warp step and clears its saved visual state when switched off.
- Updated package, Life runtime, descriptions, translations, documentation, and release publisher to v6.0.7.

On first launch when a compatible settings source is present, RawTrampis checks known menus and other installed Geode menus with readable settings files. The queued prompt names detected menus and asks whether to copy compatible settings. Geode settings are matched recursively; Mega Hack v9 imports supported numeric values and enabled features from its active profile. Unsupported options are skipped. Settings can also be imported or exported from the RawTrampis menu tab. Numeric controls accelerate with faster horizontal drags; Ctrl-click keeps exact text entry available.

## RAWTRAMPIS LIFE (`Ctrl+N`)
Press **Ctrl+N** anywhere inside Geometry Dash to toggle **RAWTRAMPIS LIFE** — rendered directly **in-game** via **Qt 6 + QML** in a Liquid Glass floating panel (draggable, 8-way resizable, minimizable, and closed with `Esc`, `X`, or `Ctrl+N` with no separate window):
- **7 Full Themes & Customizer:** `Liquid Glass`, `Midnight`, `Arctic`, `Obsidian`, `Aurora`, `Neon`, and `Minimal` with live theme previews, custom accent color, glass opacity, background intensity, blur intensity, animation intensity, and corner radius.
- **Insights & Selective Graphs:** Weekly comparisons, Normal vs Practice balance, weekday rhythm charts, top level breakdowns, and habit analytics derived strictly from real tracked runs.
- **RawTrampis Vault:** Unified achievement & collectible archive across 7 rarities (`Common` through `Mythic` + `Secret`), custom vector artwork, unlock reveal animations, and pin-to-overview showcase.

## Opening & Navigation
Press **Tab** to open or close the in-game menu, or **Ctrl+N** to open **RAWTRAMPIS LIFE** (shortcuts customizable in **Keybinds**). Drag category panels by their title bars to arrange your layout — positions save automatically across theme changes and game restarts. Life remembers its panel position and size when closed and reopened.

## Key Features
- **Gameplay & Practice:** Noclip (with End-Screen Death count, Noclip %, and interactive Death Map), Physics & TPS Bypass, Frame Extrapolation, StartPos Switcher, Smart StartPos, Auto Deafen, Hitbox & Trajectory viewers, and Replay/Bot tools.
- **Auto Deafen Key Combinations:** Capture up to five simultaneously held keys in a chord, including `Shift + ' + 0`; release the keys to save.
- **Level & Cosmetic:** No Pulse, No Orb Ring, No Camera / Zoom / Shake, No Dash / Swing Fire, Custom & Solid Wave Trails, Icon Randomiser, Frozen Animations, Player on Top, and a live **Pause Menu Icon Kit** button.
- **Audio & Bypass:** Pitch Shift with Shuffle Modes (`Timer`, `Every Attempt`, `Both`) + full **Remove Song Reverb**, Audio Speed, Challenge Level, Keymaster, Treasure Room, Unlock Icons/Shops/Vaults, and more.
- **Creator Tools:** Editor Extension, Place Over, Multiple Editor Trails, Toolbox Button Bypass, Trigger Value Bypass, Copy Hack, and Verify Hack.
- **Themes & Profiles:** Includes MegaHack v9 Purple and 25+ other themes, background blur, custom fonts, saved configuration profiles, settings import/export, drag-adjustable numeric fields, and an automatic GitHub updater.

Noclip and the Cheat Indicator are optional and disabled by default. Use gameplay-altering features only where permitted; assisted attempts may not qualify for records or leaderboards.

**License scope:** the RawTrampis License applies to project-owned original contributions and branding assets. Eclipse-derived code remains under EPL-2.0. Third-party components retain their respective licenses.
