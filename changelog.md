# RawTrampis Pro — Release History

This changelog records the project’s user-visible changes from v1.0.0 through v6.2.1. Changes are grouped by category for quick scanning.

## v6.2.1 — ImGui Tab Scrolling

### Fixed
- **Direct tab wheel routing:** handle vertical and horizontal wheel movement inside the hovered ImGui tab child rather than relying on ImGui's global wheeling-window lock. This prevents a different tab/window from retaining scroll ownership across menu transitions and Auto Sort.
- **Modifier-safe scrolling:** keep tab content scrollable even when Ctrl is held or its state was left stale by a keybind capture. The ImGui menu does not use Ctrl+wheel for zoom.
- **Hidden scrollbar preserved:** retain wheel scrolling while keeping the tab scrollbar visually hidden.

### Release metadata
- Synced source, package, in-menu labels, Life bundle labels, description, README, About, release notes, and publisher staging to v6.2.1. Built and installed locally; not published.

## v6.2.0 — Layout, Scaling, and Theme Validation

### Fixed
- **First-boot sort:** measure all tabs expanded, including saved-collapsed and off-screen panels, before running the exact Auto Sort placement and save routine.
- **Collapsed panel dimensions:** retain expanded sizes when panels are collapsed to keep sorting and overlap checks accurate.
- **Settings-driven scaling:** update remembered collapsed dimensions after UI Scale changes and revalidate viewport bounds and overlaps.
- **Invalid themes:** validate schema before changing active theme state; clamp font size before applying imported values to ImGui.
- **Scroll after keybind changes:** remove the Cocos backend's per-frame modifier overwrite. Stale Control state after a captured key release could cause ImGui to ignore all mouse-wheel scrolling.

### Release metadata
- Sync source, package, Life labels, description, README, About, release notes, and publisher staging to v6.2.0. Built and installed locally; not published.

## v6.1.9 — Keybind Scrolling and UI Scaling

### Fixed
- **Modifier state after keybind changes:** update ImGui's Ctrl, Shift, and Alt state from actual key down/up state after RawTrampis processes keyboard events. This clears a Control modifier that could remain latched and interfere with scrolling until another key (often Tab) was pressed.
- **Stale input capture after closing:** clear ImGui mouse, keyboard, and text capture flags after the menu closes, so the initialized overlay does not keep consuming Geometry Dash input based on its previous frame.
- **Sidebar, Panel, and global scaling:** use a shared effective scale based on the 1280×720 layout reference and ImGui's 1920×1080 DPI reference. User UI Scale now affects the outer layouts as well as their controls, frames are constrained to the viewport, and pathological DPI/UI-scale combinations are capped at 2.5x.

### Changed
- **Legacy Wave Trail placement:** move the toggle into Level beside Legacy Trail and the other legacy controls. The underlying renderer continues to draw the player's HardStreak.

### Release metadata
- Updated source and Life versions, in-menu labels, description, README, About, release notes, and publisher staging to v6.1.9. Built and installed locally for testing; not published.

## v6.1.8 — Tab Layout, Scrolling, and Wave/CBF Options

### Added
- **Legacy Wave Trail renderer:** integrate the Wave Trail Draw Fix path geometry into RawTrampis. It now draws the legacy trail directly, fixes common path crossings, respects the current trail color/size/pulse, and needs no separate mod.
- **CBF Extrapolate toggle:** add a Global toggle beneath Frame Extrapolation when the optional `square3ang.cbfextrapolate` v2.4.0+ module is available. The control drives that module's own soft-toggle setting and uses its beta implementation.
- **Click Between Frames settings:** place Click Between Frames in Player and move Click Between Steps into its expandable settings; remove the standalone Global Click Between Steps entry.

### Fixed
- **First-launch tab layout:** on the first launch after upgrading, apply and save the same stack positions as Auto Sort even when prior-version positions appear valid. The one-time migration preserves later manual layouts.
- **First-launch layout correction:** invoke the exact same reset routine as the Auto Sort Tabs button, and use a new migration marker so existing v6.1.8 installs receive the corrected layout once.
- **Cheat Indicator default size:** set the default to 1.0; migrate a saved legacy default of 0.5 once and retain other custom sizes.
- **Tab wheel input:** use ImGui's native child scrolling while keeping the scrollbar hidden. This removes the manual parent-hover wheel routing that could lose scroll input in Level and other long tabs.

### Release metadata
- Updated mod and Life bundle version labels, description, README, About, detailed changelog, release notes, and publisher staging to v6.1.8. This is for local testing; it has not been published.

## v6.1.7 — Auto Deafen StartPos Safeguards

### Fixed
- **No normal threshold on StartPos attempts:** Auto Deafen detects an active StartPos and suppresses the regular level percentage trigger. This prevents a normal threshold such as 13% from firing immediately when the attempt starts from 24%.
- **Explicit StartPos opt-in:** the “Deafen at specific % when using StartPos” option enables StartPos-specific percentage rules. Only enabled rules matching the active StartPos can fire; unmatched StartPos runs do not fall back to the normal percentage.
- **Settings location:** moved the StartPos rule list and its eight configurable StartPos/deafen percentage pairs under Auto Deafen, alongside Death Limit and Include Practice. Smart StartPos no longer contains unrelated Auto Deafen controls.
- **Shorter StartPos control label:** the StartPos-specific percentage option is now labeled **StartPos Settings**.
- **Immediate undeafen on death:** the configured chord is restored when the failed attempt is registered, rather than waiting until the next attempt starts.

### Release metadata
- Updated source and Life versions, visible labels, package description, README, About, detailed changelog, release notes, and publisher staging to v6.1.7. Built and installed locally for testing; not published.

## v6.1.6 — Stable ImGui/Cocos Renderer Switching

### Fixed
- **Shortcuts alignment:** nudge the Shortcuts window left and down by a small DPI-scaled amount during automatic stacking, so it aligns with neighboring tabs on first launch and after Auto Sort Tabs.
- **Settings popup close animation:** module settings popups now track the movement of their parent window while the menu closes, matching the menu's existing close animation.
- **Deferred renderer changes:** switching menu style from the Cocos popup no longer destroys that popup inside its own setting callback. The requested renderer is applied on the main thread after the callback stack unwinds.
- **Deterministic renderer selection:** `Engine::setRenderer` now honors the requested renderer type instead of re-reading the setting, avoiding stale-setting races during rapid changes.
- **Clean Cocos teardown:** popup pointers are cleared before node removal, extra modal nodes are detached safely, and cursor state is restored during renderer shutdown.
- **Clean ImGui teardown:** pending ImGui popups and after-frame actions are discarded with the old context; the menu closes and input/cursor state returns to normal before another renderer is initialized.

### Release metadata
- Updated source and Life versions, visible Life labels, package description, README, About, changelog, release notes, and publisher staging to v6.1.6. Built and installed locally for testing; not published.

## v6.1.5 — Label Stability, Scrolling, and Layout Recovery

### Fixed
- **Label Settings assertion:** ImGui truncates style sizes during DPI scaling. At common scales this made `SeparatorSize` zero and caused an assertion when the Label Settings popup drew its separator. The theme now enforces a valid minimum separator thickness.
- **DPI edge case:** zero-sized/minimized display frames no longer replace the last valid DPI scale with zero, and computed global scale is constrained to a finite usable value.
- **Level tab scrolling:** wheel input now scrolls the hovered tab content directly while leaving the scrollbar hidden. A consistent pixel step avoids tiny fractional movement or wheel events being lost behind a neighboring floating window.

### Added
- **Auto Sort Tabs:** a RawTrampis-tab action restores the default automatically organized positions, cancels in-flight window animations, and saves the repaired positions to the user's layout.
- **Branding:** replace the package icon with the supplied gradient RT logo.

### Release and publisher
- Bumped source, package, and Life bundle metadata and labels to v6.1.5. Updated the description, README, About, release notes, and publisher staging. The release was built locally for testing; it was not published.

## v6.1.4 — Level Navigation, Smart StartPos, and Auto Deafen

### Fixed
- **Level tab scrolling:** suppressed the visible scrollbar in the tab window and nested content child while preserving wheel-based scrolling.
- **RAWTRAMPIS LIFE close controls:** route X through the Geometry Dash key listener into Qt, and make Ctrl+N reverse the closing animation reliably.
- **Displayed version:** updated the menu and Life UI labels from the stale v6.1.1/v6.1.3 values to v6.1.4.

### Changed
- **Smart StartPos organization:** grouped Auto Deafen StartPos rule enablement and the eight individual rule settings under Smart StartPos options.
- **Readable StartPos controls:** rule settings now display translated “StartPos Percentage” and “Deafen At” labels instead of internal config-key names.
- **Auto Deafen settings:** kept only Death Limit and Include Practice in the Auto Deafen settings panel. The normal percentage control and deafen chord remain directly in the Level list, as before. Death Limit retains its own maximum-deaths and custom trigger-percent options.
- **Attempt accounting:** retained once-per-attempt counting, including Noclip collisions, for the death-limited trigger.

### Release and publisher
- Synchronized mod and Life project versions, package description, README, About, changelog, release notes, in-menu version label, and publisher staging on v6.1.4. Built locally and installed for testing; no GitHub publish was performed.

## v6.1.2 — Wave Trail, Timing, Audio, and Customization

### Added
- **Trail Cutting:** start a clean HardStreak segment when wave gravity changes, avoiding a long diagonal connection between wave directions.
- **Custom Background:** choose the Geometry Dash menu background color.
- **Load Audio to Memory:** optionally preload music when it is loaded; the setting warns that this keeps more audio in memory.
- **Lock Delta:** choose a fixed simulation rate from 30 to 1000 ticks per second. The optional Real Time mode runs multiple fixed steps as needed to catch up with frame time, with a bounded backlog.
- **Auto Music Sync:** compare the active song clock with the level clock every quarter second and correct drift above the selected threshold. Levels with song-trigger timelines are skipped to avoid seeking the wrong track.
- **Collision categories:** independently enable All Passable for solids, hazards, slopes, and other objects; disabling a category restores each object's original collision flag.
- **Player burst particles:** add a dedicated No Particles control for dash/swing bursts. Classic Particles hides newer bursts by visibility and leaves their systems running.
- **Fullscreen selector:** choose Windowed, Fullscreen, or Borderless Classic mode from Geode settings.

### Fixed
- Removed a recursive extra `HardStreak::updateStroke` call that advanced the first wave-trail update twice.
- Corrected new feature control descriptions and compiled the changed/new source units with the configured MSVC 2022 toolchain.

### Release files
- Updated the mod and Qt Life version to v6.1.2, rebuilt the Qt 6.8.3 Life bundle, and synchronized README, About, translations, package freshness checks, and detailed release notes. Fixed build-script packaging so it does not depend on a configured Geode install profile. The publisher remains unrun.

## v6.1.1 — Editor Controls, Exit Confirmation, and Particle Stability

### Added
- **Confirm Exit:** optional confirmation before leaving a level through the pause menu.
- **No Death X:** hides the playtest death marker in the editor.
- **No Playtest Zoom:** prevents editor zoom buttons from changing the camera during active playback/playtesting, independently from Editor Extension.
- **No Wave Trail:** hides HardStreak trails and restores the captured visibility state when the feature is turned off.
- **Replay Auto-save:** optionally writes a timestamped GDR2 recording when leaving a level. The replay tab also has a visible JSON/GDR/GDR2 import action; JSON is passed through the existing converter.
- **Cheat indicator ruleset:** add All Enabled Cheats and conservative Pointercrate Reference modes. Pointercrate mode distinguishes recognized gameplay-changing cheats (red) from active, unclassified options (amber). This is only a visual indicator, not an eligibility verdict or gameplay lockout.
- **Disable Cheats:** turn off recognized gameplay-cheat toggles and prevent those toggles from being re-enabled while the option remains on.
- **Particle categories:** split portal and player-burst particle hiding from the existing miscellaneous and level-authored controls.
- **Session/run labels:** expose cumulative Session Time, per-run Jumps, Replay State, and replay input count as built-in labels and script variables.
- **Auto Deafen conditions:** add an optional maximum-deaths filter for the configured progress threshold, with deaths counted across attempts in the current level session. Practice Mode support is separately configurable; Noclip does not suppress the trigger.
- **Hide Text Alerts:** add an option to suppress Geometry Dash's in-game text alert popups.

### Fixed
- **Classic Particles:** hide the added dash/swing burst emitters without stopping their systems. Geometry Dash can reuse them normally, and the original visibility state returns when the setting is disabled.
- **No Particles restore:** the parent toggle now restores particle visibility when turned off; portal effects no longer share the misc-particle visibility setting.
- **Editor zoom controls:** custom zoom limits now apply only while Editor Extension is enabled; disabling it routes zoom back through the original Geometry Dash handler.
- **Settings import:** new v6.1.1 marker lets existing installations retry the first-launch compatibility prompt.
- **Auto Deafen state:** release the synthetic shortcut when a new level replaces the current scene, preventing a stale deafened state across direct level transitions. Keep the key-capture listener portable on non-Windows builds.
- **Trail safety:** constrain Legacy Trail point counts to the supported control range, reject malformed short polygons before indexing them in Custom Wave Trail, and avoid allocating a temporary sprite per polygon draw.

### Updated
- Bumped mod and Qt Life version metadata, UI labels, descriptions, README, About, release notes, and publisher checks to v6.1.1.
- Keep the optional Globed integration within its Geode 5.11-compatible 2.1.4–2.2.x API range.
- Publisher script was updated only; it was not run and no GitHub release was created.

## v6.1.0 — Stretch Layout, Import Discovery, and Frame Extrapolation

### Fixed
- Preserve Geometry Dash's original vertical logical scale while applying the selected stretched aspect ratio. The design width is derived from the preset aspect, so menu grids and gameplay keep their expected coordinate scale instead of being laid out on a 1000–1700 point canvas.
- Route both applying a stretch profile and restoring Default through Cocos' design-resolution setter. This lets Cocos recalculate scale factors, viewport rectangle, director window size, and GL state together; the old manual scale-field overwrite that could leave stale projection/viewport state is removed.
- Frame Extrapolation now predicts player rotation as well as position, handles angle wraparound, restores true transforms before the next simulation update, and clears both linear/angular history on disable, reset, invalid timing, or large position discontinuities.
- Validate non-finite TPS values before deriving an extrapolation step.

### Added
- Search installed Geode menu mods whether or not they are currently loaded, scanning both per-mod save folders and per-mod config folders for JSON settings/profile files up to a bounded depth, file count, and size.
- Match nested compatible settings by key and JSON type; detect Mega Hack profile exports from their versioned `PROFILES`, `V_DECIMAL`, and `V_BOOL` structure. Retain the explicit Mega Hack v9 setting mappings for supported numeric values and profile toggles.
- Add a v6.1.0 settings-import marker so existing installs can receive the compatibility prompt again. If a menu is detected but has no readable profile, tell the user rather than claiming settings were imported.

### Release
- Bump the mod and Qt Life runtime to v6.1.0, update descriptions and version labels, and prepare the v6.1.0 release notes/publisher checks. The publisher script is updated but has not been run and nothing has been published to GitHub.
- Mega Hack's public feature list highlights Smart StartPos, hitboxes, Frame Extrapolation, Replay, and Geode/standalone support. RawTrampis already has corresponding Smart StartPos/StartPos, hitbox, Frame Extrapolation, and bot/replay tools; this release improves the extrapolation path without claiming compatibility with every proprietary Mega Hack setting.

## v6.0.9 — Stretched Viewport and Resolution Fix

### Fixed
- Reapply the selected Exact Fit design resolution whenever Geometry Dash resets Cocos viewport dimensions, preventing the render area from reverting to a smaller boxed-in view.
- Keep camera/design sizing in sync by letting Cocos update its director window size through the normal resolution setter instead of assigning it separately.

### Added
- Added 1280×960 and 1024×768 to the existing Default, 1720×1080, 1440×1080, and 1080×1080 modes.

### Updated
- Updated release metadata, translations, README, About page, and publisher checks to v6.0.9.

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
