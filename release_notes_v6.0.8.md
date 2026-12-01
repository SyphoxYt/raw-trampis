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
