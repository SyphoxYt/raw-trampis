#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/float-toggle.hpp>
#include <modules/gui/components/keybind.hpp>
#include <modules/hack/hack.hpp>
#include <modules/keybinds/manager.hpp>

#include <Geode/modify/PlayLayer.hpp>
#include <vector>

#ifdef GEODE_IS_WINDOWS
#include <windows.h>
#endif

namespace eclipse::hacks::Level {
    namespace {
        bool s_isDeafened = false;

        #ifdef GEODE_IS_WINDOWS
        WORD keyToVK(keybinds::Keys key) {
            using K = keybinds::Keys;
            if (key >= K::A && key <= K::Z) {
                return static_cast<WORD>('A' + (static_cast<int>(key) - static_cast<int>(K::A)));
            }
            if (key >= K::Num0 && key <= K::Num9) {
                return static_cast<WORD>('0' + (static_cast<int>(key) - static_cast<int>(K::Num0)));
            }
            if (key >= K::F1 && key <= K::F12) {
                return static_cast<WORD>(VK_F1 + (static_cast<int>(key) - static_cast<int>(K::F1)));
            }
            if (key >= K::NumPad0 && key <= K::NumPad9) {
                return static_cast<WORD>(VK_NUMPAD0 + (static_cast<int>(key) - static_cast<int>(K::NumPad0)));
            }
            switch (key) {
                case K::Space: return VK_SPACE;
                case K::Tab: return VK_TAB;
                case K::Enter: return VK_RETURN;
                case K::Backspace: return VK_BACK;
                case K::Insert: return VK_INSERT;
                case K::Delete: return VK_DELETE;
                case K::Home: return VK_HOME;
                case K::End: return VK_END;
                case K::PageUp: return VK_PRIOR;
                case K::PageDown: return VK_NEXT;
                case K::GraveAccent: return VK_OEM_3;
                case K::Minus: return VK_OEM_MINUS;
                case K::Equal: return VK_OEM_PLUS;
                default: return VK_F10;
            }
        }

        INPUT makeKeyInput(WORD vk, bool keyUp) {
            INPUT in{};
            in.type = INPUT_KEYBOARD;
            in.ki.wVk = vk;
            in.ki.wScan = static_cast<WORD>(MapVirtualKeyW(vk, MAPVK_VK_TO_VSC));
            in.ki.dwFlags = keyUp ? KEYEVENTF_KEYUP : 0;
            return in;
        }
        #endif

        void triggerDeafenShortcut() {
            #ifdef GEODE_IS_WINDOWS
            auto props = config::get<keybinds::KeybindProps>(
                "level.autodeafen.key",
                keybinds::KeybindProps{keybinds::Keys::F10}
            );
            if (props.key == keybinds::Keys::None) return;

            WORD vk = keyToVK(props.key);
            std::vector<INPUT> inputs;
            bool ctrl = static_cast<int>(props.mods & geode::KeyboardModifier::Control) != 0;
            bool shift = static_cast<int>(props.mods & geode::KeyboardModifier::Shift) != 0;
            bool alt = static_cast<int>(props.mods & geode::KeyboardModifier::Alt) != 0;

            if (ctrl) inputs.push_back(makeKeyInput(VK_CONTROL, false));
            if (shift) inputs.push_back(makeKeyInput(VK_SHIFT, false));
            if (alt) inputs.push_back(makeKeyInput(VK_MENU, false));

            inputs.push_back(makeKeyInput(vk, false));
            inputs.push_back(makeKeyInput(vk, true));

            if (alt) inputs.push_back(makeKeyInput(VK_MENU, true));
            if (shift) inputs.push_back(makeKeyInput(VK_SHIFT, true));
            if (ctrl) inputs.push_back(makeKeyInput(VK_CONTROL, true));

            SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
            #endif
        }
    }

    class $hack(AutoDeafen) {
        void init() override {
            config::setIfEmpty("level.autodeafen.toggle", false);
            config::setIfEmpty("level.autodeafen", 50.0);
            config::setIfEmpty<keybinds::KeybindProps>(
                "level.autodeafen.key",
                keybinds::KeybindProps{keybinds::Keys::F10}
            );

            auto tab = gui::MenuTab::find("tab.level");
            tab->addFloatToggle("level.autodeafen", 1.f, 99.f, "%.0f%%")
               ->handleKeybinds()
               ->setDescription();
            tab->addKeybind("Deafen Key", "level.autodeafen.key")
               ->setDefaultKey(keybinds::KeybindProps{keybinds::Keys::F10});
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
