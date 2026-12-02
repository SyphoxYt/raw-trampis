# RawTrampis Pro v6.1.3

## Fixed
- StartPos switching takes priority over a colliding menu-toggle keybind, so the RawTrampis menu no longer opens unexpectedly during a switch.
- Long tabbed feature lists now show a scrollbar when content exceeds the window height. Cocos scroll handling initializes its input state, tracks touch movement correctly, and respects the wheel-scroll option.
- First-launch window measurement now constrains panel height to the available display area before arranging windows. Saved layouts with significant overlap are automatically repaired.
- Delayed StartPos changes replace earlier pending switches, clear stale per-level sequence state, and verify that the active level and StartPos are still valid before applying.
- Label scale controls no longer clamp to zero. Label/event scales, event timing/easing, and offsets use valid ranges, while label scale supports drag adjustment and exact Ctrl-click entry.

## Release validation
- README, About, mod description, changelog, release notes, package metadata, and the packaged DLL are checked against the same v6.1.3 release before publishing.
- The publisher script has not been run; this release has not been pushed or published.
