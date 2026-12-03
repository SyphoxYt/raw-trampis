# RawTrampis Pro v6.1.6

## Fixed
- Align the Shortcuts tab slightly left and down during automatic stacking so it matches neighboring windows on first launch and after Auto Sort Tabs.
- Animate open module-settings popups alongside their parent windows when closing the menu.
- Defer renderer changes until the active settings callback finishes, preventing the Cocos popup from being destroyed during its own interaction.
- Honor the renderer type requested by the setting listener rather than re-reading potentially stale setting state.
- Clean up Cocos popup and modal references before removing their nodes to avoid reentrant teardown.
- Clear transient ImGui popup/action queues and restore input/cursor state when shutting down the renderer.

## Release metadata
- Update source and Life versions, visible labels, package description, README, About, detailed changelog, release notes, and publisher staging to v6.1.6. Built for local testing; not published.

