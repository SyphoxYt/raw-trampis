#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/button.hpp>
#include <modules/gui/components/float-toggle.hpp>
#include <modules/gui/components/input-text.hpp>
#include <modules/hack/hack.hpp>
#include <modules/keybinds/manager.hpp>

#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <string>
#include <unordered_set>
#include <vector>

#ifdef GEODE_IS_WINDOWS
#include <windows.h>
#endif

namespace eclipse::hacks::Level {
    namespace {
        constexpr std::string_view kChordConfig = "level.autodeafen.chord";
        constexpr std::string_view kChordInput = "level.autodeafen.chord-input";
        constexpr size_t kMaxChordKeys = 5;

        bool s_isDeafened = false;
        bool s_isCapturingChord = false;
        bool s_chordCaptureListenerAdded = false;
        std::vector<keybinds::Keys> s_recordedChord;
        gui::InputTextComponent* s_chordInputComponent = nullptr;

        std::string chordToString(std::vector<keybinds::Keys> const& keys) {
            std::string result;
            for (auto key : keys) {
                if (!result.empty()) result += " + ";
                result += keybinds::keyToString(keybinds::KeybindProps{key});
            }
            return result;
        }

        std::vector<keybinds::Keys> parseChord(std::string const& text) {
            std::vector<keybinds::Keys> result;
            size_t start = 0;
            while (start < text.size()) {
                auto end = text.find(" + ", start);
                auto token = text.substr(start, end == std::string::npos ? end : end - start);
                auto first = token.find_first_not_of(" \t");
                auto last = token.find_last_not_of(" \t");
                if (first == std::string::npos) return {};
                token = token.substr(first, last - first + 1);

                auto match = keybinds::Keys::Unknown;
                for (int i = 1; i < keybinds::KEY_COUNT; ++i) {
                    auto key = static_cast<keybinds::Keys>(i);
                    if (keybinds::keyToString(keybinds::KeybindProps{key}) == token) {
                        match = key;
                        break;
                    }
                }
                if (match == keybinds::Keys::Unknown ||
                    std::find(result.begin(), result.end(), match) != result.end() ||
                    result.size() >= kMaxChordKeys) {
                    return {};
                }
                result.push_back(match);
                if (end == std::string::npos) break;
                start = end + 3;
            }
            return result;
        }

#ifdef GEODE_IS_WINDOWS
        WORD keyToVK(keybinds::Keys key) {
            using K = keybinds::Keys;
            if (key >= K::A && key <= K::Z) {
                return static_cast<WORD>('A' + (static_cast<int>(key) - static_cast<int>(K::A)));
            }
            if (key >= K::Num0 && key <= K::Num9) {
                return static_cast<WORD>('0' + (static_cast<int>(key) - static_cast<int>(K::Num0)));
            }
            if (key >= K::F1 && key <= K::F25) {
                return static_cast<WORD>(VK_F1 + (static_cast<int>(key) - static_cast<int>(K::F1)));
            }
            if (key >= K::NumPad0 && key <= K::NumPad9) {
                return static_cast<WORD>(VK_NUMPAD0 + (static_cast<int>(key) - static_cast<int>(K::NumPad0)));
            }
            switch (key) {
                case K::Space: return VK_SPACE;
                case K::Apostrophe: return VK_OEM_7;
                case K::Comma: return VK_OEM_COMMA;
                case K::Period: return VK_OEM_PERIOD;
                case K::Slash: return VK_OEM_2;
                case K::Tab: return VK_TAB;
                case K::Enter: return VK_RETURN;
                case K::Backspace: return VK_BACK;
                case K::Insert: return VK_INSERT;
                case K::Delete: return VK_DELETE;
                case K::Home: return VK_HOME;
                case K::End: return VK_END;
                case K::PageUp: return VK_PRIOR;
                case K::PageDown: return VK_NEXT;
                case K::CapsLock: return VK_CAPITAL;
                case K::ScrollLock: return VK_SCROLL;
                case K::NumLock: return VK_NUMLOCK;
                case K::PrintScreen: return VK_SNAPSHOT;
                case K::Pause: return VK_PAUSE;
                case K::Up: return VK_UP;
                case K::Down: return VK_DOWN;
                case K::Left: return VK_LEFT;
                case K::Right: return VK_RIGHT;
                case K::LeftShift: return VK_LSHIFT;
                case K::RightShift: return VK_RSHIFT;
                case K::LeftControl: return VK_LCONTROL;
                case K::RightControl: return VK_RCONTROL;
                case K::LeftAlt: return VK_LMENU;
                case K::RightAlt: return VK_RMENU;
                case K::LeftSuper: return VK_LWIN;
                case K::RightSuper: return VK_RWIN;
                case K::NumPadDecimal: return VK_DECIMAL;
                case K::NumPadDivide: return VK_DIVIDE;
                case K::NumPadMultiply: return VK_MULTIPLY;
                case K::NumPadSubtract: return VK_SUBTRACT;
                case K::NumPadAdd: return VK_ADD;
                case K::NumPadEnter: return VK_RETURN;
                case K::NumPadEqual: return VK_OEM_PLUS;
                case K::GraveAccent: return VK_OEM_3;
                case K::Minus: return VK_OEM_MINUS;
                case K::Equal: return VK_OEM_PLUS;
                case K::Semicolon: return VK_OEM_1;
                case K::LeftBracket: return VK_OEM_4;
                case K::Backslash: return VK_OEM_5;
                case K::RightBracket: return VK_OEM_6;
                case K::Menu:
                case K::MenuKey: return VK_APPS;
                default: return 0;
            }
        }

        INPUT makeKeyInput(WORD vk, bool keyUp) {
            INPUT in{};
            in.type = INPUT_KEYBOARD;
            in.ki.wVk = vk;
            in.ki.wScan = static_cast<WORD>(MapVirtualKeyW(vk, MAPVK_VK_TO_VSC));
            bool extended = vk == VK_LWIN || vk == VK_RWIN || vk == VK_UP || vk == VK_DOWN ||
                vk == VK_LEFT || vk == VK_RIGHT || vk == VK_INSERT || vk == VK_DELETE ||
                vk == VK_HOME || vk == VK_END || vk == VK_PRIOR || vk == VK_NEXT ||
                vk == VK_DIVIDE || vk == VK_NUMLOCK || vk == VK_APPS;
            in.ki.dwFlags = (keyUp ? KEYEVENTF_KEYUP : 0) | (extended ? KEYEVENTF_EXTENDEDKEY : 0);
            return in;
        }
#endif

        void saveCapturedChord() {
            if (s_recordedChord.empty()) {
                geode::Notification::create("No keys recorded", geode::NotificationIcon::Error)->show();
                return;
            }
            auto text = chordToString(s_recordedChord);
            config::set<std::string>(kChordConfig, text);
            if (s_chordInputComponent) s_chordInputComponent->setValue(text);
            s_isCapturingChord = false;
            geode::Notification::create(fmt::format("Deafen chord set: {}", text), geode::NotificationIcon::Info)->show();
        }

        void beginChordCapture() {
            s_recordedChord.clear();
            s_isCapturingChord = true;
            geode::Notification::create(
                "Record up to 5 keys one at a time, then press Enter to save. Escape cancels.",
                geode::NotificationIcon::Info
            )->show();
        }

        void triggerDeafenShortcut() {
#ifdef GEODE_IS_WINDOWS
            auto chord = parseChord(config::get<std::string>(kChordConfig, "F10"));
            if (chord.empty()) {
                geode::log::warn("Auto Deafen has an invalid or empty key combination");
                return;
            }

            std::vector<WORD> keys;
            keys.reserve(chord.size());
            for (auto key : chord) {
                auto vk = keyToVK(key);
                if (vk == 0) {
                    geode::log::warn("Auto Deafen cannot synthesize key {}", keybinds::keyToString(keybinds::KeybindProps{key}));
                    return;
                }
                keys.push_back(vk);
            }

            std::vector<INPUT> inputs;
            inputs.reserve(keys.size() * 2);
            for (auto vk : keys) inputs.push_back(makeKeyInput(vk, false));
            for (auto it = keys.rbegin(); it != keys.rend(); ++it) inputs.push_back(makeKeyInput(*it, true));
            if (SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT)) != inputs.size()) {
                // Release every key even if Windows only accepted a prefix of the chord.
                std::vector<INPUT> releases;
                releases.reserve(keys.size());
                for (auto it = keys.rbegin(); it != keys.rend(); ++it) releases.push_back(makeKeyInput(*it, true));
                SendInput(static_cast<UINT>(releases.size()), releases.data(), sizeof(INPUT));
                geode::log::warn("Auto Deafen could not send the configured key combination");
            }
#endif
        }
    }

    class $hack(AutoDeafen) {
        void init() override {
            config::setIfEmpty("level.autodeafen.toggle", false);
            config::setIfEmpty("level.autodeafen", 50.0);

            if (!config::has(kChordConfig)) {
                auto legacy = config::get<keybinds::KeybindProps>(
                    "level.autodeafen.key", keybinds::KeybindProps{keybinds::Keys::F10}
                );
                std::vector<keybinds::Keys> migrated;
                auto mods = static_cast<uint8_t>(legacy.mods);
                if (mods & geode::KeyboardModifier::Control) migrated.push_back(keybinds::Keys::LeftControl);
                if (mods & geode::KeyboardModifier::Shift) migrated.push_back(keybinds::Keys::LeftShift);
                if (mods & geode::KeyboardModifier::Alt) migrated.push_back(keybinds::Keys::LeftAlt);
                if (mods & geode::KeyboardModifier::Super) migrated.push_back(keybinds::Keys::LeftSuper);
                if (legacy.key != keybinds::Keys::None) migrated.push_back(legacy.key);
                if (migrated.empty()) migrated.push_back(keybinds::Keys::F10);
                config::set<std::string>(kChordConfig, chordToString(migrated));
            }

            auto tab = gui::MenuTab::find("tab.level");
            tab->addFloatToggle("level.autodeafen", 1.f, 99.f, "%.0f%%")
               ->handleKeybinds()
               ->setDescription();
            s_chordInputComponent = tab->addInputText("level.autodeafen.chord", kChordInput.data())
                ->setDescription(
                    "Edit the chord using key names separated by +, for example: Shift + ' + 0. "
                    "Use Record Deafen Keys to capture keys by pressing them one at a time."
                );
            s_chordInputComponent->setValue(config::get<std::string>(kChordConfig, "F10"));
            s_chordInputComponent->callback([](std::string value) {
                auto chord = parseChord(value);
                if (!chord.empty()) {
                    auto normalized = chordToString(chord);
                    config::set<std::string>(kChordConfig, normalized);
                    if (s_chordInputComponent) s_chordInputComponent->setValue(normalized);
                } else if (s_chordInputComponent) {
                    s_chordInputComponent->setValue(config::get<std::string>(kChordConfig, "F10"));
                    geode::Notification::create(
                        "Invalid Deafen Chord: use up to 5 distinct supported key names separated by +.",
                        geode::NotificationIcon::Error
                    )->show();
                }
            });
            tab->addButton("level.autodeafen.capture")
               ->setDescription(
                   "Starts chord recording. Press up to five keys, then Enter to save; Escape cancels."
               )
               ->callback([] { beginChordCapture(); });

            if (!s_chordCaptureListenerAdded) {
                s_chordCaptureListenerAdded = true;
                keybinds::Manager::get()->registerGlobalListener([](keybinds::KeyEvent event) {
                    if (!s_isCapturingChord) return false;
                    if (event.props.key == keybinds::Keys::Escape) {
                        if (event.down) {
                            s_isCapturingChord = false;
                            s_recordedChord.clear();
                            geode::Notification::create("Chord recording cancelled", geode::NotificationIcon::Info)->show();
                        }
                        return true;
                    }
                    if (!event.down) return true;
                    if (event.props.key == keybinds::Keys::Enter || event.props.key == keybinds::Keys::NumPadEnter) {
                        saveCapturedChord();
                        return true;
                    }
                    if (event.props.key == keybinds::Keys::MouseLeft ||
                        event.props.key == keybinds::Keys::MouseRight ||
                        event.props.key == keybinds::Keys::MouseMiddle ||
                        event.props.key == keybinds::Keys::MouseButton4 ||
                        event.props.key == keybinds::Keys::MouseButton5 ||
                        event.props.key == keybinds::Keys::Unknown ||
                        event.props.key == keybinds::Keys::None) {
                        return true;
                    }
                    if (keyToVK(event.props.key) == 0) return true;
                    if (std::find(s_recordedChord.begin(), s_recordedChord.end(), event.props.key) == s_recordedChord.end()) {
                        if (s_recordedChord.size() >= kMaxChordKeys) {
                            geode::Notification::create("Chord is full. Press Enter to save the first five keys.", geode::NotificationIcon::Error)->show();
                        } else {
                            s_recordedChord.push_back(event.props.key);
                        }
                    }
                    return true;
                });
            }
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
