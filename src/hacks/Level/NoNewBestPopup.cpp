#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>

#include <Geode/modify/PlayLayer.hpp>

namespace eclipse::hacks::Level {
    class $hack(NoNewBestPopup) {
        void init() override {
            gui::MenuTab::find("tab.level")
                ->addToggle("level.nonewbest")
                ->handleKeybinds()
                ->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "No New Best Popup"; }
    };

    REGISTER_HACK(NoNewBestPopup)

    class $modify(NoNewBestPLHook, PlayLayer) {
        ALL_DELEGATES_AND_SAFE_PRIO("level.nonewbest")

        void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {}
    };
}
