# RawTrampis Pro v1.0.0

## Gameplay and end-screen polish
- Keep Deaths and Noclip accuracy below the Geometry Dash Time row, scaled to the game's UI.
- Add a gentle pulse to the Noclip accuracy row.
- Add optional Noclip activation at a chosen progress percentage, reset for each attempt.
- Add standalone Shadow Mode: hide level decoration, render objects and glow fully black, and set the background/ground to gray.

## Reliability and controls
- Preserve the native vertical design scale while applying stretched aspect presets across the full display.
- Restore the latest native design size and resolution policy when switching back to Default.
- Label Safe Mode popups as RawTrampis and use RawTrampis branding in label file dialogs while retaining the `.ecl` format.
- Make RAWTRAMPIS LIFE close through X, Escape, and Ctrl+N, including while minimized.
- Refresh extracted Qt runtime files whenever the mod version or bundled runtime archive changes.
- Automatically apply the standard tab layout once for this layout revision while retaining later manual panel placement.
- Apply particle category controls consistently, including uncategorized particle effects when every category is disabled.