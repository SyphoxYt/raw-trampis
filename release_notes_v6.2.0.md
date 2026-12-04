# RawTrampis Pro v6.2.0

## Fixed
- Measure all panels expanded and off-screen during first boot before sorting. The first-launch layout now uses and saves the same placement routine as Auto Sort Tabs.
- Preserve expanded panel dimensions when a window is collapsed so Auto Sort and overlap checks do not use title-bar-only dimensions.
- Update remembered collapsed panel sizes when UI Scale changes and revalidate layout against current display bounds and overlaps.
- Validate a theme's schema before changing active theme state, and clamp imported font size before applying it to ImGui.
- Keep scrolling functional after keybind changes by removing the Cocos backend's stale per-frame modifier overwrite.

## Release
- Versioned the source, package metadata, RAWTRAMPIS LIFE labels, README, About, detailed changelog, release notes, and publisher staging as v6.2.0.
- Built and installed locally for testing. Not published to GitHub.