#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>

#include <Geode/modify/PlayerObject.hpp>

namespace eclipse::hacks::Player {
    class $hack(NoGhostTrail) {
        void init() override {
            gui::MenuTab::find("tab.player")
                ->addToggle("player.noghosttrail")
                ->handleKeybinds()
                ->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "No Ghost Trail"; }
    };

    REGISTER_HACK(NoGhostTrail)

    class $modify(NoGhostTrailPOHook, PlayerObject) {
        ALL_DELEGATES_AND_SAFE_PRIO("player.noghosttrail")

        void toggleGhostEffect(GhostType type) {}
    };
}
