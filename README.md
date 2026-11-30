# RawTrampis Pro v6.0.2

RawTrampis Pro is Trampis’s Geometry Dash 2.2081 / Geode 5.11.2 practice, gameplay, career-tracking, and interface toolkit. Now featuring **RAWTRAMPIS LIFE (`Ctrl+N`)** running **directly inside Geometry Dash** via **Qt 6 + QML iOS 27 Liquid Glass** (draggable, resizable, minimizable in-game panel, 7 complete themes with live previews, Insights analytics, RawTrampis Vault with `Secret` tier collectibles, and snapshot backups) — alongside the **MegaHack v9 Purple** theme, minimalist geometric logo, expanded Bypass/Creator/Level/Player/Global/Shortcut tools, native pause-menu Icon Kit, Noclip run details & death map, Pitch Shift **Remove Song Reverb**, Frame Extrapolation, and automatic GitHub update checks.

## Open and arrange the menu

Press **Tab** to open or close the menu; change the shortcut in **Keybinds**. In the tabbed layout, drag a panel by its title bar to move it. The new position is saved when the drag ends and restored after theme or font refreshes and at the next launch. Panels have independent scroll areas. Use each supported feature’s settings arrow for its detailed options.

Search across feature titles, descriptions, and IDs. Matches are highlighted while other controls are dimmed. Clear Search returns to the full view.

Auto Deafen can record up to five actual keys in one chord. Press **Record Deafen Keys**, tap each key you want (for example, Shift, apostrophe, and 0), then press **Enter** to save. You can also edit the chord as key names separated by ` + `.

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
