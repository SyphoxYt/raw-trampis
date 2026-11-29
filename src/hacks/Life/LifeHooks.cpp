#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/button.hpp>
#include <modules/gui/components/keybind.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>
#include <modules/keybinds/manager.hpp>
#include <modules/life/LifeTracker.hpp>
#include <utils.hpp>

#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/PlayerObject.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/Notification.hpp>
#include <Geode/utils/file.hpp>

#include <filesystem>
#include <fstream>
#include <string>
#include <utility>

#ifdef GEODE_IS_WINDOWS
#include <windows.h>
#endif

namespace eclipse::hacks::Life {
    namespace {
        std::pair<std::string, int> resolveDifficulty(GJGameLevel* level) {
            if (!level) return {"N/A", 0};
            if (level->m_autoLevel) return {"Auto", 1};
            if (level->m_demon.value() > 0) {
                switch (level->m_demonDifficulty) {
                    case 3: return {"Easy Demon", 7};
                    case 4: return {"Medium Demon", 8};
                    case 0: return {"Hard Demon", 9};
                    case 5: return {"Insane Demon", 10};
                    case 6: return {"Extreme Demon", 11};
                    default: return {"Hard Demon", 9};
                }
            }
            if (level->m_ratingsSum > 0 && level->m_ratings > 0) {
                int avg = level->m_ratingsSum / level->m_ratings;
                switch (avg) {
                    case 1: return {"Easy", 2};
                    case 2: return {"Normal", 3};
                    case 3: return {"Hard", 4};
                    case 4: return {"Harder", 5};
                    case 5: return {"Insane", 6};
                    default: break;
                }
            }
            switch (static_cast<int>(level->m_difficulty)) {
                case 1: return {"Easy", 2};
                case 2: return {"Normal", 3};
                case 3: return {"Hard", 4};
                case 4: return {"Harder", 5};
                case 5: return {"Insane", 6};
                default: return {"N/A", 0};
            }
        }

        std::filesystem::path findLifeExecutable() {
            std::error_code ec;
            auto saveLifeDir = geode::Mod::get()->getSaveDir() / "life";
            auto saveExe = saveLifeDir / "RawTrampisLife.exe";
            auto resZip = geode::Mod::get()->getResourcesDir() / "RawTrampisLife.zip";

            if (std::filesystem::exists(resZip, ec)) {
                auto zipSize = std::filesystem::file_size(resZip, ec);
                auto stampFile = saveLifeDir / ".zip_size";
                uintmax_t recordedSize = 0;
                if (std::filesystem::exists(stampFile, ec)) {
                    std::ifstream in(stampFile);
                    in >> recordedSize;
                }
                if (!std::filesystem::exists(saveExe, ec) || recordedSize != zipSize) {
                    std::filesystem::create_directories(saveLifeDir, ec);
                    auto res = geode::utils::file::Unzip::intoDir(resZip, saveLifeDir, false);
                    if (res) {
                        std::ofstream out(stampFile, std::ios::trunc);
                        out << zipSize;
                    } else {
                        geode::log::warn("Failed to extract RawTrampisLife.zip: {}", res.unwrapErr());
                    }
                }
            }

            if (std::filesystem::exists(saveExe, ec)) return saveExe;

            auto resExe = geode::Mod::get()->getResourcesDir() / "life" / "RawTrampisLife.exe";
            if (std::filesystem::exists(resExe, ec)) return resExe;

            return {};
        }

        bool sendPipeCommand(std::string const& cmd) {
            #ifdef GEODE_IS_WINDOWS
            HANDLE pipe = CreateFileW(
                L"\\\\.\\pipe\\RawTrampisLife",
                GENERIC_WRITE,
                0,
                nullptr,
                OPEN_EXISTING,
                0,
                nullptr
            );
            if (pipe == INVALID_HANDLE_VALUE) return false;
            std::string payload = cmd + "\n";
            DWORD written = 0;
            BOOL ok = WriteFile(pipe, payload.data(), static_cast<DWORD>(payload.size()), &written, nullptr);
            CloseHandle(pipe);
            return ok != FALSE;
            #else
            (void)cmd;
            return false;
            #endif
        }

        void toggleLifeDashboard() {
            if (config::get<bool>("life.prevent-during-gameplay", true)) {
                if (auto* pl = PlayLayer::get()) {
                    if (!pl->m_isPaused && !pl->m_hasCompletedLevel && !(pl->m_player1 && pl->m_player1->m_isDead)) {
                        geode::Notification::create("Pause to open RawTrampis Life", geode::NotificationIcon::Info)->show();
                        return;
                    }
                }
            }

            life::LifeTracker::get().saveNow(false);

            if (sendPipeCommand("TOGGLE")) {
                return;
            }

            #ifdef GEODE_IS_WINDOWS
            auto exePath = findLifeExecutable();
            if (exePath.empty()) {
                geode::Notification::create("RawTrampisLife.exe not found", geode::NotificationIcon::Error)->show();
                return;
            }

            auto dataPath = life::LifeTracker::get().getDataPath();
            std::wstring cmdLine = L"\"" + exePath.wstring() + L"\" --data \"" + dataPath.wstring() + L"\" --show";

            STARTUPINFOW si{};
            si.cb = sizeof(si);
            PROCESS_INFORMATION pi{};
            if (CreateProcessW(
                exePath.wstring().c_str(),
                cmdLine.data(),
                nullptr,
                nullptr,
                FALSE,
                DETACHED_PROCESS,
                nullptr,
                exePath.parent_path().wstring().c_str(),
                &si,
                &pi
            )) {
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
            } else {
                geode::Notification::create("Failed to launch RawTrampis Life", geode::NotificationIcon::Error)->show();
            }
            #endif
        }
    }

    class $hack(RawTrampisLife) {
        void init() override {
            life::LifeTracker::get().init(geode::Mod::get()->getSaveDir());

            config::setIfEmpty("life.prevent-during-gameplay", true);
            config::setIfEmpty<keybinds::KeybindProps>(
                "life.toggleKey",
                keybinds::KeybindProps{keybinds::Keys::N, geode::KeyboardModifier::Control}
            );

            auto tab = gui::MenuTab::find("tab.global");
            tab->addButton("life.open-dashboard")
               ->setDescription()
               ->callback([]() { toggleLifeDashboard(); });
            tab->addToggle("life.prevent-during-gameplay")
               ->setDescription();

            auto kbTab = gui::MenuTab::find("tab.keybinds");
            auto& toggleKeybind = keybinds::Manager::get()->registerKeybind(
                "life.toggle",
                "Open RawTrampis Life",
                [](keybinds::KeyEvent evt) {
                    if (!evt.down) return;
                    toggleLifeDashboard();
                }
            );
            auto initial = config::get<keybinds::KeybindProps>(
                "life.toggleKey",
                keybinds::KeybindProps{keybinds::Keys::N, geode::KeyboardModifier::Control}
            );
            auto menuKey = config::get<keybinds::KeybindProps>(
                "menu.toggleKey",
                keybinds::KeybindProps{keybinds::Keys::Tab}
            );
            if (initial == menuKey) {
                geode::log::warn("RawTrampis Life toggle keybind conflicts with menu.toggleKey");
            }
            toggleKeybind.setKey(initial);
            toggleKeybind.setInitialized(true);

            kbTab->addKeybind("life.toggleKeybind", "life.toggleKey")->callback(
                [](keybinds::KeybindProps key) {
                    if (auto kb = keybinds::Manager::get()->getKeybind("life.toggle"); kb.has_value()) {
                        kb->get().setKey(key);
                    }
                }
            )->setDefaultKey(keybinds::KeybindProps{keybinds::Keys::N, geode::KeyboardModifier::Control});
        }

        [[nodiscard]] const char* getId() const override { return "RawTrampis Life"; }
    };

    REGISTER_HACK(RawTrampisLife)

    class $modify(LifePlayLayerHook, PlayLayer) {
        bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
            if (!PlayLayer::init(level, useReplay, dontCreateObjects))
                return false;

            if (level) {
                auto [diffName, diffRank] = resolveDifficulty(level);
                bool isDemon = level->m_demon.value() > 0;
                life::LifeTracker::get().onLevelEnter(
                    level->m_levelID.value(),
                    level->m_levelName,
                    level->m_creatorName,
                    diffName,
                    diffRank,
                    isDemon,
                    level->isPlatformer()
                );
                life::LifeTracker::get().onAttemptStart(m_isPracticeMode);
            }
            return true;
        }

        void postUpdate(float dt) override {
            PlayLayer::postUpdate(dt);
            if (!m_isPaused && !m_hasCompletedLevel && m_player1 && !m_player1->m_isDead) {
                life::LifeTracker::get().onActiveGameplayTick(
                    static_cast<double>(dt),
                    static_cast<double>(this->getCurrentPercent()),
                    m_isPracticeMode
                );
            }
        }

        void destroyPlayer(PlayerObject* player, GameObject* object) override {
            bool wasDead = m_player1 && m_player1->m_isDead;
            PlayLayer::destroyPlayer(player, object);
            bool isDeadNow = m_player1 && m_player1->m_isDead;
            if (!wasDead && isDeadNow) {
                life::LifeTracker::get().onPlayerDeath(
                    static_cast<double>(this->getCurrentPercent()),
                    m_isPracticeMode
                );
            }
        }

        void resetLevel() override {
            PlayLayer::resetLevel();
            life::LifeTracker::get().onAttemptStart(m_isPracticeMode);
        }

        void levelComplete() {
            PlayLayer::levelComplete();
            life::LifeTracker::get().onLevelComplete(m_isPracticeMode);
        }

        void onQuit() {
            life::LifeTracker::get().onLevelExit();
            PlayLayer::onQuit();
        }
    };
}

$on_game(Exiting) {
    eclipse::life::LifeTracker::get().shutdown();
    #ifdef GEODE_IS_WINDOWS
    HANDLE pipe = CreateFileW(L"\\\\.\\pipe\\RawTrampisLife", GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe != INVALID_HANDLE_VALUE) {
        const char* quit = "QUIT\n";
        DWORD written = 0;
        WriteFile(pipe, quit, 5, &written, nullptr);
        CloseHandle(pipe);
    }
    #endif
}
