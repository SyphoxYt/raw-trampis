#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/float-toggle.hpp>
#include <modules/gui/components/keybind.hpp>
#include <modules/hack/hack.hpp>
#include <modules/keybinds/manager.hpp>

#include <Geode/modify/PlayLayer.hpp>

#ifdef GEODE_IS_WINDOWS
#include <windows.h>
#endif

namespace eclipse::hacks::Level {
    namespace {
        bool s_isDeafened = false;

        void triggerDeafenShortcut() {
            #ifdef GEODE_IS_WINDOWS
            auto key = static_cast<keybinds::Keys>(config::get<int>("level.autodeafen.key", static_cast<int>(keybinds::Keys::F10)));
            WORD vk = VK_F10;
            if (key >= keybinds::Keys::F1 && key <= keybinds::Keys::F12) {
                vk = static_cast<WORD>(VK_F1 + (static_cast<int>(key) - static_cast<int>(keybinds::Keys::F1)));
            } else if (key >= keybinds::Keys::A && key <= keybinds::Keys::Z) {
                vk = static_cast<WORD>('A' + (static_cast<int>(key) - static_cast<int>(keybinds::Keys::A)));
            }
            INPUT inputs[2]{};
            inputs[0].type = INPUT_KEYBOARD;
            inputs[0].ki.wVk = vk;
            inputs[1].type = INPUT_KEYBOARD;
            inputs[1].ki.wVk = vk;
            inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(2, inputs, sizeof(INPUT));
            #endif
        }
    }

    class $hack(AutoDeafen) {
        void init() override {
            config::setIfEmpty("level.autodeafen.toggle", false);
            config::setIfEmpty("level.autodeafen", 50.0);
            config::setIfEmpty("level.autodeafen.key", static_cast<int>(keybinds::Keys::F10));

            auto tab = gui::MenuTab::find("tab.level");
            tab->addFloatToggle("level.autodeafen", 1.f, 99.f, "%.0f%%")
               ->handleKeybinds()
               ->setDescription();
            tab->addKeybind("Deafen Key", "level.autodeafen.key");
        }

        [[nodiscard]] const char* getId() const override { return "Auto Deafen"; }
    };

    REGISTER_HACK(AutoDeafen)

    class $modify(AutoDeafenPLHook, PlayLayer) {
        ALL_DELEGATES_AND_SAFE_PRIO("level.autodeafen.toggle")

        void postUpdate(float dt) override {
            PlayLayer::postUpdate(dt);
            if (!s_isDeafened && !m_isPracticeMode && !m_hasCompletedLevel) {
                double threshold = config::get<double>("level.autodeafen", 50.0);
                if (this->getCurrentPercent() >= threshold) {
                    s_isDeafened = true;
                    triggerDeafenShortcut();
                }
            }
        }

        void resetLevel() override {
            if (s_isDeafened) {
                s_isDeafened = false;
                triggerDeafenShortcut();
            }
            PlayLayer::resetLevel();
        }

        void onQuit() {
            if (s_isDeafened) {
                s_isDeafened = false;
                triggerDeafenShortcut();
            }
            PlayLayer::onQuit();
        }
    };
}
