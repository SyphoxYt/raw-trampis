#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>

#include <Geode/modify/GJBaseGameLayer.hpp>

namespace eclipse::hacks::Level {
    class $hack(NoCameraZoom) {
        void init() override {
            gui::MenuTab::find("tab.level")
                ->addToggle("level.nocamerazoom")
                ->handleKeybinds()
                ->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "No Camera Zoom"; }
    };

    REGISTER_HACK(NoCameraZoom)

    class $modify(NoCameraZoomGJBGLHook, GJBaseGameLayer) {
        ALL_DELEGATES_AND_SAFE_PRIO("level.nocamerazoom")

        void updateCamera(float dt) {
            m_gameState.m_cameraZoom = 1.f;
            GJBaseGameLayer::updateCamera(dt);
        }
    };
}
