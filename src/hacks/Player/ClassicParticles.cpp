#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>

#include <Geode/modify/PlayerObject.hpp>

namespace eclipse::hacks::Player {
    class $hack(ClassicParticles) {
        void init() override {
            gui::MenuTab::find("tab.player")
                ->addToggle("player.classicparticles")
                ->handleKeybinds()
                ->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "Classic Particles"; }
    };

    REGISTER_HACK(ClassicParticles)

    class $modify(ClassicParticlesPOHook, PlayerObject) {
        ALL_DELEGATES_AND_SAFE_PRIO("player.classicparticles")

        void update(float dt) override {
            PlayerObject::update(dt);
            if (m_dashParticles) m_dashParticles->stopSystem();
            if (m_swingBurstParticles1) m_swingBurstParticles1->stopSystem();
            if (m_swingBurstParticles2) m_swingBurstParticles2->stopSystem();
        }
    };
}
