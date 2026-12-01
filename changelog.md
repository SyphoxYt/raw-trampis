# RawTrampis Pro — Release History

This changelog records the project’s user-visible changes from v1.0.0 through v6.0.8. Changes are grouped by category for quick scanning.

## v6.0.8 — Stretched Resolution and Text Controls

### Added
- Added Interface resolution modes: Default, 1720×1080, 1440×1080, and 1080×1080.
- Stretched modes use Cocos2d Exact Fit to map the full design frame to the full window, so they do not add letterbox bars.
- Added separate Stretch Menu Text and Stretch In-Game Text settings. When either is disabled, matching BMFont, TTF, and Atlas labels are horizontally compensated to preserve their proportions while gameplay and other UI remain stretched.
- Added descriptions and English strings for all three settings.

### Fixed
- Restoring Default reinstates the original design resolution and policy. It preserves the captured scaling factors for the original window size and recalculates them if the window was resized.
- Text scaling is limited to the requested label classes, caches the two text settings to keep per-label rendering light, and restores each label’s original horizontal scale after drawing.
- Matched the Qt Life QML module output directory to its module URI so Qt’s generated type information and QML tooling resolve from the correct path.

### Updated
- Bumped the mod, Qt Life runtime, descriptions, README, About page, changelog, translations, and publisher to v6.0.8.
- Reviewed resolution changes, text hooks, settings persistence, Life viewport handling, and release packaging for integration issues.

---

## v6.0.7 — Broader Settings Import and Life Keyboard Controls

### Added
- Expanded first-launch menu detection to include QOLMod and Nova, plus metadata-based discovery of other installed Geode menus. A candidate is only included when it has a readable settings file.
- Mega Hack v9 import now reads enabled features from the active `DEFAULT` profile as well as compatible numeric options. Supported profile features include Frame Extrapolation, Smart StartPos, Random Seed lock, StartPos Switcher, hitboxes, wave-trail options, unlock bypasses, and Fast Chests.
- Nested Geode settings objects are searched recursively for keys that match RawTrampis settings, allowing compatible options to import even when the source groups its configuration.
- The import prompt now names the detected menus and explains that compatible values and profile toggles will be copied. Copy and Skip remain explicit choices.

### Fixed
- RAWTRAMPIS LIFE now receives Escape input from the game and closes with Escape or X. X remains available while the panel is open and is ignored when a text input has focus.
- FPS and TPS bypass controls now show whole-number labels (for example, `320 FPS`) instead of unnecessary decimal places.
- Frame Extrapolation now uses the same capped time-warp step size as TPS Bypass, keeping its render remainder synchronized with the physics tick calculation.

### Updated
- Bumped mod metadata, Qt Life runtime labels, README, About page, translations, and publisher version checks to v6.0.7.
- Added a fresh v6.0.7 settings-import marker so existing installations receive the expanded import prompt once.

---

## v6.0.6 — Reliable Settings Import and Accelerated Numeric Controls

### Fixed
- Reworked first-launch settings import to use Geode’s queued popup manager. The prompt waits through scene transitions and other dialogs instead of being lost during startup timing.
- Added a fresh v6.0.6 import marker and queued-source diagnostics. If no compatible menu file is present, the check remains eligible on the next menu entry.
- Numeric controls now accelerate with faster cursor movement while keeping slow drags precise. Ctrl-click still opens exact text entry, and bounded values remain clamped.
- Applied the same drag behavior to standalone label, opacity, offset, and event timing controls.

### Updated
- Bumped the mod, Qt Life runtime, description, documentation, and release publisher to v6.0.6.

---

## v6.0.5 — Keybinds, Settings Import, and Numeric Controls

### Fixed
- Auto Deafen now keeps the feature label distinct from its keybind, and the recorder is labeled **Record Deafen Keys**. Chords still capture up to five keys held together.
- First-launch menu settings import runs after the main menu transition, retries while another alert is open, and logs detected source paths so failed detection is diagnosable. The one-time marker is only written after the user chooses Skip or Copy.
- Search highlights matching controls inside a feature’s nested settings panel, including all controls under a matching feature.
- Frame Extrapolation restores true player positions before each physics update, follows the active TPS setting, and resets its interpolation state on deaths and level resets.
- Numeric controls across float and integer inputs, toggle values, and sliders support horizontal dragging and Ctrl-click exact entry with range clamping.

### Updated
- Bumped the mod, Qt Life runtime, description, documentation, and release publisher to v6.0.5.
- Improved numeric-control tooltips to explain drag adjustment and exact entry.

---

## v6.0.4 — Settings, Keybind Capture, and Life Reliability

### Added
- Added settings import and export buttons to the RawTrampis tab. Imports require confirmation and apply only compatible RawTrampis settings.
- Numeric settings now support horizontal drag adjustment while retaining direct text entry with Ctrl-click.
- RawTrampis Life saves and restores its panel position and size across close/reopen and game launches.

### Fixed
- Auto Deafen now captures up to five keys held at the same time and saves the chord when all captured keys are released. Escape cancels capture.
- Renamed the Auto Deafen threshold keybind control so its Keybinds tab label is clear.
- Settings migration rechecks Mega Hack's local v9 settings path, waits for other dialogs to close, and uses a fresh v6.0.4 first-run marker.
- Life menu close/reopen transitions always clear the external blur state and restore the correct cursor/menu visibility.

### Updated
- Bumped the mod, Qt Life runtime, package description, documentation, and release publisher to v6.0.4.
- Reworked release notes into Added, Fixed, and Updated sections.

---

## v6.0.3 - Settings Import, Life Data Safety, and Input/Scaling Fixes

Adds an opt-in first-launch settings import from detected Geometry Dash mod menus and fixes data integrity, key input, scaling, and release-package checks.

### Added: First-Launch Settings Import
- Detects installed Mega Hack, Eclipse Menu, OpenHack, and BetterEdit on the first launch after v6.0.3.
- Asks before copying settings. Geode menu settings transfer matching options; Mega Hack v9 transfers supported shared numeric settings. Declining skips the one-time prompt.
- Sets the default cheat indicator scale to 1.0.

### Fixed: Data, Input, Scaling, and Release Reliability
- Life imports are applied before shutdown saves; imports check successful atomic writes, exports preserve an existing destination if writing fails, and backups no longer overwrite same-second snapshots.
- Life text focus now suppresses game keybinds, and common text editing/navigation keys are forwarded to its QML inputs.
- Life panel sizing and drag-resize bounds respect the available viewport; desktop menu scale uses both display dimensions.
- Auto Deafen rejects manually entered keys that cannot be synthesized on Windows.
- Release publisher checks that the packaged mod manifest matches the requested version before publishing.

### Updated: Version and Documentation
- Updated package, Qt LIFE runtime, README, About, release description, and release publisher to v6.0.3.

---

## v6.0.2 — LIFE Shortcut Repair, Auto Deafen Chords & Reliability Fixes

**Repairs the LIFE QML open path and extends Auto Deafen to record and send chords of up to five actual keys.**

### <c-4aa3df>FIXED</c> LIFE Panel Visibility & Auto Deafen Key Combinations
- **LIFE QML visibility call:** Exposed `setPanelVisibleState` to QML so the panel shortcut can update visibility without a runtime TypeError.
- **Auto Deafen chords:** Replaces the modifier-only picker with a recorder and editable chord field. Capture up to five individually pressed keys, then press Enter to save; combinations such as `Shift + ' + 0` are sent together.
- **Key synthesis safety:** Maps supported punctuation, navigation, lock, keypad, and modifier keys explicitly; unsupported keys no longer silently trigger F10. Reports incomplete Windows input delivery in the log.
- **LIFE shortcut config:** Keeps Ctrl+N, whose stored value is valid for this project’s keybind serializer, rather than resetting user preferences.

### <c-4aa3df>UPDATED</c> Version & Documentation
- Updated package, Qt LIFE runtime, README, About, and release description to v6.0.2.

## v6.0.1 — In-Game RAWTRAMPIS LIFE, Liquid Glass Redesign, 7 Themes, Insights & Vault

**Brings RAWTRAMPIS LIFE directly inside Geometry Dash via Qt 6 QQuickRenderControl OpenGL offscreen compositing, fixes Ctrl+N and the blur vertex shader, and introduces the iOS 27 Liquid Glass UI with 7 complete themes, Insights analytics, and the RawTrampis Vault.**

### <c-4aa3df>ADDED</c> In-Game Liquid Glass LIFE, Themes, Insights & Vault
- **In-Game Qt 6 Overlay (RawTrampisLifeCore.dll):** Renders RAWTRAMPIS LIFE directly inside Geometry Dash using QQuickRenderControl + OpenGL FBO compositing with full mouse, wheel, keyboard, and ESC close handling — no external window or focus loss.
- **iOS 27 Liquid Glass & 7 Complete Themes:** Added Liquid Glass, Midnight, Arctic, Obsidian, Aurora, Neon, and Minimal themes with live ThemePreviewCard previews, custom accent swatches, glass opacity, background intensity, blur intensity, corner radius, and animation intensity controls.
- **Insights Analytics:** Added a dedicated Insights tab featuring weekly comparisons, Normal vs Practice splits, efficiency metrics, weekday rhythm chart, top level investment, and data-driven gameplay observations.
- **RawTrampis Vault (Replaces Badges):** Migrated all existing badge progress into the new Vault with 28 collectibles across 7 rarity tiers — including 4 new **Secret** tier collectibles (Flawless Clear, One Tap, Practice Architect, Marathon 500) — plus snapshot backup creation and restoration in Settings.

### <c-40e34a>FIXED</c> Ctrl+N Keybind, Blur Shader, Empty Keybind Warning & Reverb
- **Ctrl+N Keybind & Modifier Polling:** Fixed keybinds::Manager::init() resetting life.toggle, added KEY_Control/KEY_Shift/KEY_Alt mappings, and added a Win32 GetAsyncKeyState modifier fallback.
- **Blur Vertex Shader (pp-vert.glsl):** Restored the corrupted 
esources/Blur/pp-vert.glsl shader so post-processing blur compiles and links cleanly on startup.
- **Empty Keybind Warning & Reverb:** Guarded setKeybindState() against empty IDs and ensured FMOD reverb properties are cleared when Remove Song Reverb is active.

---

## v6.0.0 — RAWTRAMPIS LIFE (Qt 6 + QML Liquid Glass) & Reverb Removal Fix

**Introduces RAWTRAMPIS LIFE (`Ctrl+N`) built inside RawTrampis using Qt 6 + Qt Quick + QML, plus a complete fix for Remove Song Reverb.**

### <c-4aa3df>ADDED</c> RAWTRAMPIS LIFE — Personal Geometry Dash Chronicle
- **Qt 6 + QML Panel GUI:** Toggle anytime with **Ctrl+N** (or the button in `Global`). Built as a floating desktop **panel window** (not a dropdown) — freely draggable, 8-way edge/corner resizable, minimizable, and equipped with Escape/Close focus restoration back to Geometry Dash.
- **iOS 27 Liquid Glass Design & Motion:** Multi-layer translucent surfaces, Windows DWM Acrylic composition, specular borders, dynamic ambient aurora lighting, smooth entrance/exit transitions, staggered cards, animated counters, and a **Reduced Motion** accessibility toggle.
- **Authentic Career Tracking:** Automatically tracks active gameplay playtime (excluding menus/pause/idle), Normal vs Practice attempts and time splits, single-death counting, personal best percentages, completions, sessions, and daily streaks with atomic saves, rolling backups, crash recovery, and JSON export/import.
- **8 Full Sections:** `Overview` (Total Time Played Hero + Days/Years equivalents + 6 stat cards + Personal Highlights), `Levels` (search/sort/filter + inline manual difficulty/Demon tagging), `Activity` (`7D / 30D / 12M / All` charts + 26-week heatmap + milestones), `Records`, `Badges` (24 bespoke vector badges across `Common`–`Mythic` tiers with pin-to-showcase), `History`, `Insights`, and `Settings`.

### <c-40e34a>FIXED</c> Remove Song Reverb
- **FMOD Reverb Group & DSP Bypass:** Hooked `FMODAudioEngine::getChannelGroup` to disable reverb channel routing when enabled and bypassed `FMOD_DSP_TYPE_SFXREVERB` across background music, reverb, global channel groups, and the master channel group.

---

## v5.0.2 — Duplicate ID Fix, Auto Deafen Fix, & End-Screen Alignment

**Fixes ImGui duplicate-ID overlaps, fixes Auto Deafen keybind reading & hardware key simulation, places Noclip end-screen stats cleanly under Time, and updates `about.md` to a general mod overview.**

### <c-40e34a>FIXED</c> UI Duplicates, Auto Deafen, & Noclip End-Screen
- **Removed Duplicate Mods:** Removed duplicate `No Ghost Trail` (`NoGhostTrail.cpp`) and duplicate `Uncomplete Level` button, resolving the Dear ImGui conflicting-ID / overlapping-item error.
- **Auto Deafen:** Fixed `level.autodeafen.key` config type (`KeybindProps` instead of `int`) and added hardware scan codes + modifier keys (`Ctrl`, `Shift`, `Alt`) to `SendInput` so Discord deafening triggers reliably.
- **Remove Song Reverb:** Added `Remove Song Reverb` under Pitch Shift / Shuffle Pitches options, bypassing `FMOD_DSP_TYPE_SFXREVERB` and locking `FMODAudioEngine::updateReverb` off.
- **Noclip End-Screen Placement:** Anchored `Attempts`, `Jumps`, `Time`, `Deaths`, and `Noclip %` from the natural `Attempts` position so `Deaths` and `Noclip %` sit cleanly under `Time`.
- **General `about.md`:** Rewrote `about.md` as a general overview of RawTrampis Pro rather than update notes.

---

## v5.0.1 — Geode Description & Icon Kit Eye-Layer Fix

**Updates the Geode mod page description (`about.md`) and fixes the Pause Menu Icon Kit removing secondary/eye layers when switching icons.**

### <c-40e34a>FIXED</c> Geode Description & Icon Kit Secondary Layer
- **Geode Mod Description:** Updated `about.md` so Geometry Dash's Geode mod page displays the full v5.0.1 feature description.
- **Icon Kit Eye/Secondary Layer Fix:** Preloaded icon textures with `GameManager::loadIcon` before applying frames and applied player colors/glow after frame updates without calling `updatePlayerArt()`, preventing the secondary/eye layer from disappearing.

---

## v5.0.0 — MegaHack v9 Theme, New Logo, & 30+ New Mods

**Major v5.0.0 milestone adding the MegaHack v9 Purple theme, a new logo, Tab default menu keybind, and over 30 new Bypass, Creator, Level, Player, Global, and Utility mods.**

### <c-4aa3df>ADDED</c> Theme, Logo, & New Features
- **MegaHack v9 Purple Theme:** Added `MegaHack v9` theme matching the purple header, sharp 0-rounding panels, and dark slate-navy layout.
- **New Logo:** Updated `rawtrampis-icon.png` with a new RawTrampis logo.
- **Default Menu Keybind:** Changed the default menu toggle keybind to `Tab`.
- **Bypass:** Added `Challenge Level`, `Keymaster`, and `Treasure Room`.
- **Creator:** Added `Editor Extension`, `Multiple Editor Trails`, `Place Over`, `Toolbox Button Bypass`, `Trigger Value Bypass`, and `Accurate Save`.
- **Level:** Added `Hide Pause Button`, `No Camera`, `No Camera Zoom`, `No Shake`, `No Circle Effect`, `No New Best Popup`, `Show Total Attempts`, `StartPos Reset Camera`, `Force Ice`, `Replay Last Checkpoint`, `Auto Deafen`, `Frozen Animations`, `Coin Shower`, and `Hide Endscreen Extras`.
- **Player / Cosmetic:** Added `Icon Randomiser`, `No Dash Fire`, `No Swing Fire`, `No Ghost Trail`, `Player on Top`, `No Wave Pulse`, `No Trail Behind Wave`, and `Classic Particles`.
- **Global & Utility:** Added `No Transition`, `Thread Priority`, `Hide Menu Snow`, `Uncomplete Level`, and `Crash Game`.

---

## v4.6.7 — Pause Icon Kit Live Player Sync Fix

**Fixes the Pause Menu Icon Kit so icon, color, and glow changes apply immediately inside the active level without needing to leave and rejoin.**

### <c-40e34a>FIXED</c> Live In-Level Icon Kit Updates
- **Immediate Player Sync:** Added full `GameManager` -> `PlayLayer` player syncing (`syncPlayLayerPlayers`) on `GJGarageLayer::onSelect`, `GJGarageLayer::onBack`, and `PauseLayer::onResume` so changing icons, colors, or glow in the pause-menu Icon Kit updates `m_player1` and `m_player2` immediately in-level.

---

## v4.6.6 — Frame Extrapolation Placement & Polish

**Places Frame Extrapolation directly under Physics Bypass in the Global tab while keeping its outer-hook priority for smooth sub-tick visual interpolation.**

### <c-40e34a>FIXED</c> Menu Ordering & Frame Extrapolation
- **Global Tab Placement:** Adjusted `FrameExtrapolation` hack priority (`-13`) so it appears directly below **Physics Bypass** (`-14`) instead of at the top of the Global tab, while keeping its `GJBaseGameLayer::update` hook priority at `-20` so it wraps outside TPS Bypass and receives true render `dt`.

---

## v4.6.51 — Icon Kit Stay-in-Level, Button Size, & Updater Version Text Fix

**Fixes returning from the Pause Menu Icon Kit without kicking you from the level, keeps Pause Menu button sizes uniform, and fixes the blank Latest version text in the auto-updater popup.**

### <c-40e34a>FIXED</c> Icon Kit & Auto-Updater Bugs
- **Stay in Level on Icon Kit Exit:** Hooked `GJGarageLayer::onBack` and switched to `PlayLayer::get()` so exiting the Icon Kit pops cleanly back to the paused level instead of returning to the main menu.
- **Uniform Pause Button Size:** Sized the green cube Icon Kit button with `CircleBaseSize::Small` so `left-button-menu` keeps all pause buttons the exact same size.
- **Auto-Updater Latest Version Text:** Fixed argument evaluation order (`std::move(info.latestVer)` emptying `Latest:` before `fmt::format`) so both Installed and Latest versions always display.

---

## v4.6.5 — Pause Screen White-Screen Fix & Stability

**Fixes the white-screen bug when pressing Escape in a level and ensures the Pause Menu Icon Kit button works reliably.**

### <c-40e34a>FIXED</c> Pause Menu Icon Kit White-Screen Bug
- **Pause Button Scaling Fix:** `SimplePlayer` has zero content size (`{0, 0}`), which caused `CircleButtonSprite` to scale it to infinity and turn the entire screen white upon opening `PauseLayer`. Added `SimplePlayer` after `CircleButtonSprite` creation at fixed scale `0.72f` and switched the button callback to `GJGarageLayer::scene()`.

---

## v4.6.4 — Pause Icon Kit, Pitch Shifter Fix, & End-Screen Alignment

**Replaces the pause-menu icon changer with a native GD Icon Kit (green cube button) that updates icons and colors live, fixes Pitch Shift audio/channel attachment and adds Shuffle Modes, fixes Noclip EndLevelLayer overlap after animations, and ensures the auto-update popup appears immediately on startup.**

### <c-4aa3df>ADDED</c> Native Pause Icon Kit & Pitch Shuffle Modes
- **Pause Menu Icon Kit:** Always-on green cube pause button that opens Geometry Dash’s native Icon Kit (`GJGarageLayer`) with live player/color/glow/trail updates in `PlayLayer` (including Separate Dual Icons support).
- **Shuffle Mode & Live Readout:** Choose between `Timer`, `Every Attempt`, or `Both` in Shuffle Pitches options, with a live `Current Pitch` readout.

### <c-40e34a>FIXED</c> Pitch Shift, Auto-Updater, & Noclip End-Screen
- **Pitch Shift DSP & Channel Tracking:** Switched to `FFTSIZE 2048` on `m_backgroundMusicChannel` with automatic re-attachment across song changes so music shifts cleanly without delaying SFX.
- **Immediate Startup Auto-Updater:** Hooked `MenuLayer::onEnterTransitionDidFinish` so the update popup appears immediately upon opening Geometry Dash rather than getting lost during loading transitions.
- **Noclip Level Complete Screen:** Hooked `EndLevelLayer::showLayer` and stopped conflicting label animations so `Attempts`, `Jumps`, `Time`, `Deaths`, and `Noclip %` align and scale cleanly without overlapping.

---

## v4.6.2 — Pause Icon Customizer, Pitch Shuffler, & Fixes

**Adds a live in-game Icon Customizer in the pause menu, upgrades the Pitch Shifter with pitch shuffling, separates Frame Extrapolation into its own toggle, and fixes No Pulse and Noclip end-screen scaling.**

### <c-4aa3df>ADDED</c> Pause Menu Icon Customizer & Pitch Shuffler
- **Pause Menu Icon Customizer:** Adds a RawTrampis logo button in the pause menu that opens a full Icon Customizer (Icons for all 9 gamemodes, Col 1, Col 2, Glow, Trail, Ship Fire, Death Effect, plus Randomize Icons & Colors) with live player updates.
- **Improved Pitch Shifter & Shuffle Pitches:** Upgraded DSP quality (`FFTSIZE 4096`, `OVERLAP 8`), attached to the master channel group so it persists across song changes, and added `Shuffle Pitches` with configurable interval and min/max pitch range.
- **Standalone Frame Extrapolation:** Moved Frame Extrapolation out of Physics Bypass into its own dedicated Global option running outside TPS Bypass for accurate sub-tick interpolation.

### <c-40e34a>FIXED</c> Visual & UI fixes
- **No Pulse:** Fixed pulsing objects shrinking to their smallest size instead of staying at normal size (`1.0`).
- **Noclip Level Complete Screen:** Fixed label scaling and vertical centering so `Attempts`, `Jumps`, `Time`, `Deaths`, and `Noclip %` no longer overlap.

---

## v4.6.1 — Bug fixes, Noclip run details, themes, and auto-updater

**A major stability and feature update fixing menu/keybind issues, adding Noclip EndLevelLayer stats, Frame Extrapolation, new Level toggles, MegaHack themes, and automatic updates.**

### <c-40e34a>FIXED</c> Menu positioning & keybinds
- Fixed the Tabbed menu spawning in random or off-screen positions when closing, reopening, or spamming the menu toggle, and auto-healed previously corrupted window positions.
- Fixed keybind capture so modifier combinations (`Ctrl+Key`, `Shift+Key`, `Alt+Key`), context-menu `"Change Keybind..."`, and external popup dismissal work reliably without locking inputs.
- Fixed Noclip `resetLevel()` state leakage (`m_deadLastFrame` and `noclipAccuracy`) and `PanelLayout` tab index bounds safety.

### <c-4aa3df>ADDED</c> Gameplay, themes, and updater
- **Noclip End-Screen Stats & Death Map:** Shows `Deaths` and clickable `Noclip: XX.XX%` on the Level Complete screen (matching native label scaling), opening a `Noclip` popup with a death-marker progress bar and `start% - end%` interval list.
- **Frame Extrapolation:** Added under Physics Bypass in Global for smoother visual movement between physics ticks without altering hitboxes.
- **No Pulse & No Orb Ring:** Added under the Level tab alongside the other `No ...` options.
- **MegaHack Themes:** Added MegaHack Blue, MegaHack Red, MegaHack Purple, MegaHack Orange, MegaHack Pink, and MegaHack Cyan.
- **Auto-Updater:** Automatically checks GitHub Releases for newer versions, prompts to download and install, and notifies you to restart the game when ready.

---

## v4.6.0 — Theme switching and layout persistence

**A focused reliability release for theme changes, panel layout, and project licensing.**

### <c-40e34a>FIXED</c> Theme switching
- Fixed the ImGui context refresh that made the interface collapse into a single narrow column after a theme or font reload.
- Reapplied each tab panel’s saved on-screen position after the new ImGui context is created, while preserving the selected theme and animations.
- Kept regular user dragging native to ImGui; position restoration is a one-frame operation after context creation, not a per-frame lock.

### <c-40e34a>FIXED</c> Persistent panel positions
- Save each tab’s position as soon as a drag finishes, so an unexpected game exit or restart no longer discards the most recent arrangement.
- Track ImGui’s actual window movement and synchronize it with the animation position, including drags that continue just beyond the panel edge.

### <c-4aa3df>UPDATED</c> Description and changelog
- Expanded the description with the updated theme refresh behavior, panel-position persistence, and the complete navigation and customization overview.
- Reorganized the release notes with clear, color-coded FIXED and UPDATED headings while preserving the v1–v4.5 history.

### <c-4aa3df>UPDATED</c> Licensing notice
- Added the RawTrampis License notice for project-owned original contributions and assets.
- Kept the complete EPL-2.0 text in `LICENSE-EPL-2.0.md` for Eclipse-derived code and documented the license boundaries in `LICENSE.md`.

---

## v4.5.0 — Interface stability and polish

### <c-40e34a>FIXED</c> Window movement and blur
- Restored title-bar dragging without overriding ImGui’s normal movement between animation frames.
- Synchronized saved panel positions with live movement and clamped bottom-edge size constraints to a valid minimum.
- Fixed renderer changes resetting blur from an unset temporary value; blur now follows the theme preference and is disabled safely on unsupported renderers.

### <c-40e34a>FIXED</c> Theme picker
- Added large-list popup behavior and scale-aware bounds for a more reliable scrollable theme list.
- Kept side-by-side main and accent previews in MegaHack-inspired palette order.

### <c-4aa3df>UPDATED</c> Mod information
- Expanded the description with navigation, themes, search, profiles, keybinds, practice behavior, and compatibility notes.

## v4.4.0

### <c-40e34a>FIXED</c> Themes and interface
- Rebuilt the theme selector with scale-aware sizing, wider readable rows, extra spacing, a scrollable list, and paired main/background and accent color swatches.
- Added the 15 MegaHack-inspired palette names shown in the reference: Nona, Nona Lux, Octavus, Septima, Sextus, Festive, Genesis, Catppuccin, Mint, Purple Rain, Platypus, Barbie, Navy, Cyanish, and 7up. Existing RawTrampis and bundled themes remain available.
- Fixed tab panels snapping back after being dragged. Panels now keep their positions, and automatic layout runs only when creating a fresh layout.
- Improved window position synchronization so ImGui animations and direct dragging use the same position.

### <c-4aa3df>UPDATED</c> Metadata
- Updated the Geode changelog and expanded the theme and interface notes in the mod description.

## v4.3.0

- Search highlights matching controls and dims unrelated controls without hiding the rest of the layout.
- Added profile name, save, and load controls to RawTrampis. Profile names are restricted to safe filename characters, and loading applies registered feature callbacks.
- Improved feature keybind management with the currently assigned key, distinct Change and Remove actions, and visible assignment confirmation.
- Reworked the theme dropdown with larger spaced rows and accent-color previews; added Arctic, Cyber, and Sunset palettes.
- Updated the RawTrampis branding text to “RawTrampis Pro | Version 4.3” and expanded the description.

## v4.2.0

- Repaired theme switching so it preserves the active renderer, layout, and tab navigation.
- Restored search across feature names, descriptions, and IDs; added search autofocus, Clear Search, and Reset Theme controls.
- Added higher-contrast palette options and enabled background blur in bundled themes where supported.
- Refined the RawTrampis home tab and corrected its localized title.

## v4.1.0

- Expanded the pro toolkit into Global, Level, Player, Bot, Creator, Labels, Shortcuts, Keybinds, Interface, and Internal Recorder categories.
- Added configurable presentation options, theme persistence, smoother panel animations, and further feature-specific settings.
- Continued fixes to the optional cheat indicator, hazard-focused Noclip, and in-level UI behavior.

## v4.0.0

- Rebranded the project as RawTrampis Pro and introduced the fourth-generation interface and feature organization.
- Reworked the menu around movable category panels, a RawTrampis home tab, theme selection, search, and the Ctrl+N shortcut.
- Kept Noclip hazard-focused so ordinary platforms remain solid; made the cheat indicator optional and disabled by default.

## v3.0.0

- Replaced the early compact menu with a multi-category interface influenced by the project’s Nova and Eclipse development work.
- Added theme support, animated transitions, an optional top-right cheat indicator, per-feature settings, and configurable keybinds.
- Improved collision handling so Noclip targets hazards rather than all level geometry.

## v2.0.0

- Expanded beyond the initial Noclip and cheat-indicator tools with additional practice, status, display, and interface features.
- Added settings panels and custom keybind support for compatible features.
- Reworked the interface, corrected default states so cheats start disabled, and improved the cheat indicator’s appearance and behavior.

## v1.0.0

- First RawTrampis release for Geode and Geometry Dash.
- Introduced hazard-focused Noclip and an optional cheat indicator, both controllable through mod settings.
- Added the initial RawTrampis identity, configuration, and distributable `.geode` package.
