# RawTrampis v1.0.0

RawTrampis is a Geometry Dash mod that brings gameplay and practice tools, level and creator utilities, replay recording, interface customization, and the RAWTRAMPIS LIFE activity dashboard into one menu. It supports Geometry Dash 2.2081 with Geode 5.11.2.

Website: [rawtrampis.pages.dev](https://rawtrampis.pages.dev)

Bug reports: message **@tramp1s** on Discord.

## Features

- **Gameplay and practice:** Auto Deafen, Smart StartPos, optional Noclip activation by progress, death and accuracy limits, speed and timing tools, hitboxes, trajectories, player visuals, and cheat safety controls.
- **Level and creator tools:** Layout Mode, standalone Shadow Mode, editor helpers, trigger/object utilities, playtest controls, music synchronization, and level presentation options.
- **Replay and run information:** input recording and playback, GDR-family files, session statistics, configurable labels, and run state displays.
- **Interface:** ImGui and Cocos layouts, search, themes, automatic tab sorting after updates, settings import/export, numeric drag controls, and stretched-resolution modes.
- **RAWTRAMPIS LIFE:** an in-game dashboard for playtime, levels, streaks, activity, records, themes, and local backups. Its Qt 6.8.3/QML runtime is bundled for Windows.

Gameplay-altering settings are optional. Check the rules of any leaderboard or event before submitting a run.

## Getting started

Press **Tab** to open the menu. Search for a feature by name or use **Auto Sort Tabs** to restore the default panel layout. Numeric fields support horizontal dragging and exact entry through Ctrl-click.

Open RAWTRAMPIS LIFE with **Ctrl+N** by default. Its close button, **X**, **Escape**, or **Ctrl+N** closes the dashboard. The Life shortcut can be changed in Keybinds.

Noclip’s **Enable Noclip at Progress** option is off by default. Turn it on and set a percentage to keep normal collisions until that progress point on each attempt. Shadow Mode is a separate Level feature for reducing level decoration and simplifying the visual presentation.

For Auto Deafen, set the deafen percentage and chord in its settings. Settings import and export are in the RawTrampis tab.

## Compatibility

- Geometry Dash **2.2081**
- Geode **5.11.2**
- Optional integrations: FFmpeg API, Globed, and CBF Extrapolate. Related features require a compatible version of the integration.
- RAWTRAMPIS LIFE currently runs on Windows.

## Credits and notices

RawTrampis contains code derived from [Eclipse Menu by the Eclipse Team](https://github.com/EclipseMenu/EclipseMenu), under the Eclipse Public License 2.0. It also includes modified legacy wave-trail code derived from [Wave Trail Draw Fix by NyteLyte](https://github.com/nytelytee/geode-wave-trail-draw-fix), under GPL-3.0, and SimplePatchLoader code by ConfiG under MIT. Their license texts and Qt 6.8.3 notices are included in `resources/Licenses/`. RawTrampis adds its own gameplay and creator modules, integrations, interface options, and RAWTRAMPIS LIFE dashboard; it is a modified project, not an unmodified repack. Each component remains under its applicable license, with source notices retained alongside the implementation.

See [changelog.md](changelog.md) for the v1 release changes.

## Development disclosure

AI tools were used only to assist productivity during development.
