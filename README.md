# RawTrampis Pro v6.2.1

RawTrampis Pro is Trampis’s Geometry Dash 2.2081 / Geode 5.11.2 gameplay, creator, replay, customization, and career-tracking toolkit. It includes RAWTRAMPIS LIFE built with Qt 6.8.3 + QML, stretched-aspect modes, MegaHack-compatible settings import, Frame Extrapolation, and a configurable ImGui interface.

## v6.2.1 changes

### Fixed
- **ImGui tab scrolling:** route wheel input directly to the hovered tab content, independent of other open windows, stale wheel ownership, Ctrl modifier state, menu open/close transitions, and Auto Sort animations. Keep the scrollbar hidden.
- **Scrolling in gameplay and menus:** apply the same hovered-tab scroll behavior while playing, paused, opening/closing the overlay, and after tabs are auto-sorted.

### Release
- Updated source/package and RAWTRAMPIS LIFE versions, visible labels, description, README, About, detailed changelog, release notes, and publisher staging to v6.2.1. Built and installed locally for testing; not published.

## v6.2.0 changes

### Fixed
- **First-boot sort:** measure all tabs expanded and off-screen before invoking the same sort-and-save routine used by Auto Sort Tabs.
- **Collapsed panel sizing:** retain expanded dimensions when tabs are collapsed so layout calculations do not use title-bar-only sizes.
- **Scaling after settings changes:** update remembered collapsed-panel dimensions after UI Scale changes and revalidate bounds and overlaps.
- **Theme loading safety:** validate theme schema before mutating active theme state, and clamp imported font size before applying it to ImGui.
- **Scroll after rebinding:** stop copying stale Ctrl/Shift/Alt flags from Cocos into ImGui every frame. Modifier changes now remain driven by keyboard events, so a held/stale Control flag cannot disable wheel scrolling after changing a keybind.

### Release
- Synced source/package and RAWTRAMPIS LIFE versions, visible labels, description, README, About, detailed changelog, release notes, and publisher staging to v6.2.0. Built and installed locally for testing; not published.


## v6.1.9 changes

### Fixed
- **Keybind and scroll recovery:** synchronize ImGui modifier state from actual key press/release state after keybind events, preventing a stale Control modifier from turning wheel scrolling into window zoom until another key is pressed.
- **Closed-menu input capture:** clear stale ImGui mouse/keyboard capture after the menu closes so a menu hotkey change cannot leave Geometry Dash wheel input intercepted.
- **Responsive layout scaling:** make Sidebar and Panel frame sizes use the same effective scale as their contents, include the user's UI Scale setting, clamp frames to the visible game area, and cap extreme combined scaling at 2.5x.

### Changed
- **Legacy controls placement:** move Legacy Wave Trail into Level beside Legacy Trail and the other legacy options. Its rendering still targets the player wave trail.

### Release
- Updated source/package version, in-menu version label, Life version labels, description, README, About, changelog, release notes, and publisher staging to v6.1.9. Built and installed locally for testing; not published.

## v6.1.8 changes

### Added
- **Legacy Wave Trail:** render the classic 2.1 wave path directly inside RawTrampis using integrated offset-path geometry and crossing fixes; no separate mod is needed.
- **CBF Extrapolate control:** when `square3ang.cbfextrapolate` v2.4.0 or later is installed, a toggle appears directly below Frame Extrapolation and controls the supplied module.
- **Click Between Steps setting:** move the existing game option into Click Between Frames' expandable settings. Click Between Frames is now listed in Player with the other C entries.

### Fixed
- **First-launch tab organization:** run the same Auto Sort placement algorithm once after updating, even when an older saved layout contains valid-looking but unsorted positions. The layout is saved for later launches.
- **Layout migration correction:** first launch now calls the same reset routine as the Auto Sort Tabs button. Existing v6.1.8 installs receive this corrected one-time sort as well.
- **Cheat Indicator size:** use 1.0 as the default and migrate the old 0.5 default once, preserving other saved custom sizes.
- **Tab scrolling:** restore ImGui's native wheel routing for tab contents while keeping scrollbars hidden, so long Level lists remain scrollable during gameplay, pause, and menu screens.

### Release
- Updated source, package, Life labels, description, README, About, changelog, release notes, and publisher staging to v6.1.8. Build locally for testing; do not publish yet.

## v6.1.7 changes

### Fixed
- **StartPos Auto Deafen safety:** ordinary Auto Deafen percentage thresholds no longer trigger immediately from a StartPos run. StartPos percentage deafen is opt-in and only fires when an enabled rule matches the selected StartPos; unmatched StartPos runs do not fall back to the normal threshold.
- **StartPos settings label:** shortened the Auto Deafen option label to **StartPos Settings**.
- **Immediate undeafen on death:** restore the configured deafen chord as soon as a failed attempt is detected instead of waiting for the next attempt to start.
- **Auto Deafen settings organization:** moved all StartPos rule controls into Auto Deafen settings alongside Death Limit and Include Practice. Smart StartPos now contains only its own gameplay behavior.

### Release consistency
- Updated package, source, Life UI version labels, description, README, About, detailed changelog, release notes, and publisher staging to v6.1.7. Built for local testing; not published.

## v6.1.6 changes

### Fixed
- **Shortcut window alignment:** adjust its default position slightly left and down so it lines up with neighboring windows after Auto Sort Tabs and on first launch.
- **Settings popup closing:** open module-settings popups now follow their parent window during the menu's close animation instead of appearing to vanish abruptly.
- **Renderer switching:** defer renderer changes until the active setting callback finishes, and fully destroy the previous renderer before creating the next one. This prevents duplicate or stale UI after switching between ImGui and Cocos.
- **Cocos popup cleanup:** detach popup references before removing their nodes, preventing teardown callbacks from re-entering cleanup with stale pointers.
- **ImGui state cleanup:** clear pending popups and deferred actions, close the menu, restore default input handling, and reset cursor state when ImGui shuts down.

### Release consistency
- Updated package, source, Life UI version labels, description, README, About, detailed changelog, release notes, and publisher staging to v6.1.6. Built for local testing; not published.

## v6.1.5 changes

### Fixed
- **Label settings crash:** keep ImGui separator thickness valid after DPI scaling, preventing the assertion when opening label settings. Zero-sized display updates no longer overwrite the last valid DPI scale.
- **Level and long-tab scrolling:** route mouse-wheel input directly to the hovered tab content while keeping the scrollbar hidden. Scrolling no longer depends on the scrollbar thumb or a fractional wheel event reaching the correct overlapping window.

### Added
- **Auto Sort Tabs:** restore all tab windows to the default organized layout from the RawTrampis tab. The action saves the restored positions for the next launch.
- **New RawTrampis logo:** use the supplied gradient RT logo as the mod icon.

### Release consistency
- Synchronized the mod and Life bundle, version labels, description, README, About, detailed changelog, release notes, and publisher staging to v6.1.5. Nothing was published.

## v6.1.2 changes

### Added
- **Trail Cutting:** cut the existing wave trail at gravity changes to prevent long diagonal joins between wave directions.
- **Custom Background:** set a custom color for the Geometry Dash menu background.
- **Load Audio to Memory:** optionally preload music assets so playback can use the in-memory sound; this uses additional memory.
- **Lock Delta and Real Time:** select a fixed simulation step rate, with an optional multi-step mode that catches up to elapsed frame time.
- **Auto Music Sync:** correct music drift against the level clock in single-song levels, with a configurable drift threshold.
- **Collision categories:** All Passable now has independent solid, hazard, slope, and other-object switches and restores original passability when categories are disabled.
- **More particle control:** No Particles has a separate player-burst category; Classic Particles hides newer dash/swing bursts without stopping their systems.
- **Display mode selector:** choose Windowed, Fullscreen, or Borderless Classic from Geode settings.

### Fixed
- Removed a recursive second wave-trail update that caused the first wave trail to advance twice.
- Kept new feature controls within the existing Global, Level, and Player tabs and added English labels/descriptions.

### Release files
- Updated version metadata, the Qt Life bundle, README, About page, detailed changelog, and publisher version/freshness checks to v6.1.2. The build script packages without requiring a Geode install profile. The publisher script has not been run, and nothing has been published.

## v6.1.1 changes

- **Confirm Exit:** adds an optional confirmation before quitting a level from the pause menu; confirming routes through Geometry Dash's existing quit handler.
- **Editor safety controls:** No Playtest Zoom now works independently of Editor Extension and blocks editor camera zoom while playback/playtesting is active. No Death X hides the editor's playtest death marker.
- **Classic Particles:** suppresses 2.2 dash/swing burst emitters by visibility while keeping their systems alive for reuse.
- **No Wave Trail:** hides HardStreak trails while active and restores each streak's captured visibility when disabled.
- **Replay workflow:** optional automatic timestamped GDR2 save when leaving a level while recording, plus a visible JSON/GDR/GDR2 import action that uses the existing JSON-to-GDR converter. The label system now exposes live replay state and input count.
- **Cheat indicator ruleset:** choose the original all-cheats color behavior or a conservative Pointercrate reference. The latter uses red for recognized gameplay-changing cheats and amber for active features it cannot classify. This only changes indicator color; it does not restrict play or decide record eligibility. Pointercrate's sheet says unlisted mods carry uncertainty.
- **Disable Cheats:** turns off recognized gameplay-cheat toggles and blocks them from being re-enabled until this switch is turned off.
- **More particle categories:** No Particles now has separate portal and player-burst options in addition to misc and level-authored particles. Turning the parent setting off restores visibility.
- **Auto Deafen run conditions:** optionally set a maximum number of deaths for the progress trigger (for example, deafen at 23% with zero deaths, or at 54% with at most two deaths). Deaths are tracked across retries in the current level session, so it remains usable with Noclip. Practice Mode triggering is separately configurable.
- **Hide Text Alerts:** suppresses Geometry Dash text alert popups through a Global tab toggle.
- **Live run labels:** added per-run Jumps, cumulative Session Time, and Replay State/input count defaults and variables.
- **Trail safety fixes:** bound Legacy Trail's configurable point count and guard malformed short wave polygons before vertex indexing/division.
- **Settings migration:** advances the one-time import marker so eligible installs can retry the other-menu settings prompt with the broader v6.1.0 discovery logic.
- **Release maintenance:** updates the mod, Qt Life runtime, descriptions, translations, documentation, and publisher validation to v6.1.1. Publisher is not run; nothing is published.

## v6.1.0 changes

- **Stretch layout fix:** preserve Geometry Dash’s original vertical coordinate scale and derive the design width from the selected aspect ratio. Cocos Exact Fit fills the drawable frame, and the original size/policy is restored through Cocos when switching back to Default.
- **Settings import discovery:** inspect installed menu mods whether loaded or not, and search both Geode save and per-mod config directories for bounded JSON profiles. Mega Hack profiles are detected by their schema; compatible Geode settings are matched by key and value type. A fresh v6.1.0 marker prompts eligible existing installs again.
- **Frame Extrapolation:** apply predicted angular motion as well as position, restore both before physics updates and when disabling the feature, and clear rotational history on reset/teleport.
- **Release maintenance:** updated metadata, README, About, changelog, translations, Life version labels, and the release publisher for v6.1.0. The publisher was updated but not run.

## v6.0.9 changes

- Added 1280×960 and 1024×768 stretch-aspect choices.
- Reapplied the selected view policy after Geometry Dash or a display change reset the Cocos design resolution.

## v6.0.8 changes

- **Stretched resolution:** choose Default, 1720×1080, 1440×1080, or 1080×1080 from Interface settings. Stretched modes use Exact Fit to fill the game window without letterbox bars.
- **Text controls:** choose whether menu labels and in-level labels stretch horizontally with the rest of the game. Turn either option off to keep that text’s proportions.
- **Release maintenance:** refreshed the release metadata and publisher checks for v6.0.8, and reviewed the resolution, text rendering, RAWTRAMPIS LIFE, settings import, and release paths.

## Previous release highlights (v6.0.7)

- **Settings import:** detects Mega Hack, Eclipse Menu, OpenHack, BetterEdit, QOLMod, Nova, and other installed Geode menus when a readable settings file is available. The first-launch prompt names detected menus. Mega Hack v9 imports supported active-profile toggles and compatible numeric settings; Geode config matching also searches nested settings objects.
- **RAWTRAMPIS LIFE:** Escape and X close the panel. X is ignored when a text field is focused.
- **FPS/TPS controls:** display whole-number values, such as `320 FPS` and `320 TPS`.
- **Frame Extrapolation:** visual remainder tracking follows the capped time-warp step used by TPS Bypass and clears stale extrapolation state when disabled.

The prompt is shown once per installed version when a compatible source is found. If no settings source is available, RawTrampis retries the check on a later menu entry.

## Open and arrange the menu

On first launch when a compatible settings source is present, RawTrampis checks known menus (including Mega Hack, Eclipse Menu, OpenHack, BetterEdit, QOLMod, and Nova) and other installed Geode menus with readable settings files. The prompt names detected menus and asks before copying. Compatible Geode config keys are matched recursively; Mega Hack v9 imports supported numeric settings and enabled features from its active profile. Unsupported options are skipped.

Press **Tab** to open or close the menu; change the shortcut in **Keybinds**. In the tabbed layout, drag a panel by its title bar to move it. The new position is saved when the drag ends and restored after theme or font refreshes and at the next launch. RawTrampis Life also remembers its position and size after closing and across game launches. Panels have independent scroll areas. Use each supported feature’s settings arrow for its detailed options.

Search across feature titles, descriptions, and IDs. Matches are highlighted while other controls are dimmed. Clear Search returns to the full view.

Auto Deafen captures up to five actual keys in one chord. Click **Record Deafen Keys**, hold the key combination together (for example, Shift + apostrophe + 0), then release all keys to save. Escape cancels capture.

Use **Export Settings** and **Import Settings** in the RawTrampis tab to move compatible feature settings and the active theme between installs. Importing asks before applying and only updates settings RawTrampis recognizes. Numeric fields accelerate when dragged quickly; slow drags stay precise. Ctrl-click a field to type an exact value.

## Themes and appearance

Choose a theme from the RawTrampis tab. The scrollable theme picker shows both main and accent colors. Theme changes preserve the current layout and panel positions; after a font-rendering context refresh, the menu restores each panel instead of stacking them together. Interface options include font, scale, spacing, panel animations, and background blur. Blur is supported by the desktop ImGui renderer; other renderer and platform combinations disable it safely.

## Categories

The menu organizes tools into Global, Level, Bypass, Player, Bot, Creator, Labels, Shortcuts, Keybinds, Interface, and Recorder. Categories group gameplay and audio controls, practice helpers, player tools, editor workflows, on-screen status, shortcuts, keybinds, and presentation settings.

**Noclip** is disabled by default and keeps ordinary platforms solid while handling hazards. The **cheat indicator** is independently configurable and opt-in. Supported features expose relevant controls such as keybinds, thresholds, modes, and display behavior. Saved configuration profiles let you keep separate practice or recording setups.

## Compatibility and use

The package targets Geometry Dash **2.2081** and Geode **5.11.2**. Optional integrations include Globed **2.1.4–2.2.x** and the FFmpeg API for recording; Globed 2.3.x targets a newer Geode SDK. Gameplay tools can change movement, timing, or progression; use them where permitted and do not assume assisted attempts qualify for records or leaderboards.

The Windows shortcut for loading an arbitrary DLL is intentionally omitted because it would execute external code inside the game process.

## License notices

The RawTrampis License applies to project-owned original contributions and branding materials. Eclipse-derived source remains under EPL-2.0, and other third-party components remain under their own licenses. See [LICENSE.md](LICENSE.md), [LICENSE-EPL-2.0.md](LICENSE-EPL-2.0.md), and `resources/Licenses/`.
