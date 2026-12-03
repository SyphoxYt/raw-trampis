# RawTrampis Pro v6.1.3

## Fixed
- Fixed the invalid mod manifest that prevented Geode from loading RawTrampis. The optional Globed dependency now uses the supported `>=2.1.4` version constraint instead of an unsupported comma-separated range.
- Fixed the reported startup scene-stack crash by applying the configured fullscreen/borderless mode only after the initial main menu is ready; default Windowed mode no longer causes an unnecessary reload.
- Enabled RTTI required by Geode event-filter type casts and retained AppDelegate safety guards for FPS Bypass and VSync callbacks.
- Kept Memory Practice allocation bounded and on-demand, and count Noclip Auto Deafen deaths at most once per attempt.
- StartPos switching takes priority over a colliding menu-toggle keybind, so the RawTrampis menu no longer opens unexpectedly during a switch.
- Long tabbed feature lists now show a scrollbar when content exceeds the window height. Cocos scroll handling initializes its input state, tracks touch movement correctly, and respects the wheel-scroll option.
- First-launch window measurement now constrains panel height to the available display area before arranging windows. Saved layouts with significant overlap are automatically repaired.
- Delayed StartPos changes replace earlier pending switches, clear stale per-level sequence state, and verify that the active level and StartPos are still valid before applying.
- Label scale controls no longer clamp to zero. Label/event scales, event timing/easing, and offsets use valid ranges, while label scale supports drag adjustment and exact Ctrl-click entry.

## Release validation
- Added eight independently enabled Auto Deafen StartPos rules with separate start and trigger percentages. README, About, mod description, changelog, release notes, package metadata, and the packaged DLL are checked against the same v6.1.3 release before publishing.
- The publisher script has not been run; this release has not been pushed or published.
