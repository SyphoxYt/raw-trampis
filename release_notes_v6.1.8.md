# RawTrampis Pro v6.1.8

## Added
- Legacy Wave Trail now integrates the Wave Trail Draw Fix path algorithm into RawTrampis, drawing the classic 2.1-style trail with path crossing fixes and no separate mod dependency.
- Optional CBF Extrapolate control appears below Frame Extrapolation when `square3ang.cbfextrapolate` v2.4.0+ is installed.
- Click Between Frames is in Player, with Click Between Steps in its expandable settings.

## Fixed
- First launch after updating now uses the same saved panel arrangement as Auto Sort.
- Existing v6.1.8 installs run the corrected Auto Sort routine once on first launch after this rebuild.
- Cheat Indicator defaults to 1.0; a saved legacy 0.5 default is migrated once, while other custom sizes are retained.
- ImGui tabs use native mouse-wheel scrolling while their scrollbars remain hidden.

## Testing
- Build and install locally for testing. This release has not been published to GitHub.
