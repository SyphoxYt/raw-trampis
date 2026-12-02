# RawTrampis Pro v6.1.3

RawTrampis Pro is Trampis’s Geometry Dash 2.2081 / Geode 5.11.2 practice, gameplay, career-tracking, and interface toolkit. It includes **stretched-aspect modes** (Default, 1720×1080, 1440×1080, 1080×1080, 1280×960, and 1024×768) with separate menu-text and gameplay-text stretch controls. The selected aspect profile keeps Geometry Dash’s original vertical coordinate layout, fills the game’s drawable viewport with Exact Fit, and restores the original Cocos resolution policy when disabled. It also includes **RAWTRAMPIS LIFE (`Ctrl+N`)**, running in-game through **Qt 6.8.3 + QML** with a Liquid Glass style, draggable and resizable panel, seven themes, Insights, Vault collectibles, and backups. Other features include the **MegaHack v9 Purple** theme, Bypass/Creator/Level/Player/Global/Shortcut tools, pause-menu Icon Kit, Noclip run details and Death Map, Pitch Shift reverb controls, position-and-rotation Frame Extrapolation, and automatic update checks.

## v6.1.3 changes

### Fixed
- **StartPos hotkey conflict:** gameplay/module keybinds now take priority over a colliding menu-toggle chord, so switching start positions does not unexpectedly open the RawTrampis menu.
- **Long module pages:** tabbed windows now show a scrollbar when their contents exceed the visible area. The scroll layer also initializes its touch state and honors its wheel-scrolling setting.
- **First-launch window layout:** window heights are constrained to the visible screen before auto-stacking. Saved layouts with overlapping open windows are repaired on startup.
- **Delayed StartPos switching:** cancel an older pending switch before scheduling a new one, reset per-level sequence state, and validate the active PlayLayer before applying a delayed switch.
- **Label numeric settings:** fixed zero-width ImGui clamp ranges that forced label scales and event timing/easing values to stay at `0`; label scales now drag and accept exact Ctrl-click entry, while offsets and event values use valid ranges.

### Release files
- Synchronized the v6.1.3 metadata, README, About page, changelog, release notes, and package validation. The publisher now parses the release files and package metadata instead of relying on brittle `findstr` checks.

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
