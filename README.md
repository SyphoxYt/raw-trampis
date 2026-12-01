# RawTrampis Pro v6.0.8

RawTrampis Pro is Trampis’s Geometry Dash 2.2081 / Geode 5.11.2 practice, gameplay, career-tracking, and interface toolkit. It includes **stretched-resolution modes** (Default, 1720×1080, 1440×1080, and 1080×1080) that fill the window without black bars, with separate menu-text and gameplay-text stretch controls. It also includes **RAWTRAMPIS LIFE (`Ctrl+N`)**, running in-game through **Qt 6.8.3 + QML** with a Liquid Glass style, draggable and resizable panel, seven themes, Insights, Vault collectibles, and backups. Other features include the **MegaHack v9 Purple** theme, Bypass/Creator/Level/Player/Global/Shortcut tools, pause-menu Icon Kit, Noclip run details and Death Map, Pitch Shift reverb controls, Frame Extrapolation, and automatic update checks.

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

The package targets Geometry Dash **2.2081** and Geode **5.11.2**. Optional integrations include Globed and the FFmpeg API for recording. Gameplay tools can change movement, timing, or progression; use them where permitted and do not assume assisted attempts qualify for records or leaderboards.

The Windows shortcut for loading an arbitrary DLL is intentionally omitted because it would execute external code inside the game process.

## License notices

The RawTrampis License applies to project-owned original contributions and branding materials. Eclipse-derived source remains under EPL-2.0, and other third-party components remain under their own licenses. See [LICENSE.md](LICENSE.md), [LICENSE-EPL-2.0.md](LICENSE-EPL-2.0.md), and `resources/Licenses/`.
