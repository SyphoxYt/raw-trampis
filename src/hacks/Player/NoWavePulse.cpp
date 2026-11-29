#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>

#include <Geode/modify/HardStreak.hpp>

namespace eclipse::hacks::Player {
    class $hack(NoWavePulse) {
        void init() override {
            gui::MenuTab::find("tab.player")
                ->addToggle("player.nowavepulse")
                ->handleKeybinds()
                ->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "No Wave Pulse"; }
    };

    REGISTER_HACK(NoWavePulse)

    class $modify(NoWavePulseHook, HardStreak) {
        ALL_DELEGATES_AND_SAFE_PRIO("player.nowavepulse")

        void updateStroke(float dt) {
            m_pulseSize = 1.0f;
            HardStreak::updateStroke(dt);
        }
    };
}
