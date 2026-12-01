# RawTrampis Pro v6.0.8

RawTrampis Pro is Trampis’s customizable Geometry Dash 2.2081 / Geode 5.11.2 toolkit combining practice, gameplay, audio, creator, and personal **RAWTRAMPIS LIFE** career tracking in one mod.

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
