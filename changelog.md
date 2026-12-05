# RawTrampis — Changelog

## v1.0.0 — Production release

### Gameplay and practice
- Auto Deafen, Smart StartPos, configurable start-position rules, practice helpers, and Noclip with optional per-attempt progress activation and death limits.
- Timing and input tools including Click Between Frames, frame stepping, autoclicker, click teleport, and speed/tick controls.
- Player and gameplay visual tools including hitboxes, trajectories, icon options, wave trails, trail controls, and particle controls.

### Level and creator tools
- Level presentation options including Layout Mode, Shadow Mode, background/ground controls, camera and transition settings, and effects visibility controls.
- Start-position, checkpoint, practice, coin, trigger, and level-state utilities.
- Creator tools for editor limits, object placement and copying, trail previews, trigger visibility, save behavior, and editor interface controls.

### Global, display, and audio
- FPS/TPS bypass, speed and timing controls, frame extrapolation integrations, vertical sync, cursor and thread options.
- Stretched-resolution presets with menu/game text options, custom backgrounds, transition settings, and menu presentation controls.
- Audio speed and pitch controls, level audio options, audio loading, and Discord Rich Presence.

### Progression and quality of life
- Optional unlock and bypass tools for icons, main levels, shops, vaults, paths, music, chests, and other menu actions.
- Searchable tabs, shortcuts, keybinds, themes, automatic tab sorting, settings import/export, and numeric drag controls.
- Safe Mode, Auto-Safe Mode, configurable labels, and run/session statistics.

### Replay and RAWTRAMPIS LIFE
- Record, play, manage, and export gameplay input recordings, with replay input controls and GDR-family file support.
- RAWTRAMPIS LIFE activity dashboard for playtime, levels, streaks, records, themes, and local backups.

### Fixes and refinements
- Shadow Mode avoids repeated full-object scans during color updates and preserves the native visibility and color of gameplay orbs and portals, including speed portals; it does not change level timing or player speed.
- Stretched resolution now stays off in menus by default, with an opt-in menu setting. In levels it reapplies twice after a short delay following setup, start, resume, or restart to overcome Geometry Dash's viewport reset.
- Release packaging verifies that the staged `.geode` file matches the completed build before replacing the project package.
- Safe Mode branding, label dialogs, dashboard closing and runtime updates, automatic tab sorting, end-screen statistics scaling, and particle-category handling were refined for the production release.
