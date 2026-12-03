# RawTrampis Pro v6.1.7

## Fixed
- Suppress the ordinary Auto Deafen percentage trigger on StartPos attempts so level-relative progress cannot immediately trigger from the starting point.
- Add an explicit “Deafen at specific % when using StartPos” opt-in. Percentage Auto Deafen only uses enabled rules matching the active StartPos; unmatched StartPos runs do not fall back to the normal trigger.
- Move all StartPos-specific Auto Deafen rules under Auto Deafen settings next to Death Limit and Include Practice. Smart StartPos contains only its own settings.
- Shorten the StartPos rule toggle to **StartPos Settings** and restore the deafen chord immediately when a failed attempt is detected.

## Release metadata
- Synchronize source and Life versions, visible labels, package description, README, About, detailed changelog, release notes, and publisher staging to v6.1.7. Build and install locally for testing; do not publish.

