#include <Geode/loader/Setting.hpp>
#include <Geode/loader/Loader.hpp>
#include <Geode/utils/file.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/ui/PopupManager.hpp>
#include <algorithm>
#include <cctype>
#include <array>
#include <unordered_set>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <map>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

#include <imgui-cocos.hpp>
#include <modules/config/config.hpp>
#include <modules/hack/hack.hpp>
#include <modules/keybinds/manager.hpp>

#include <modules/gui/float-button.hpp>
#include <modules/gui/blur/blur.hpp>

#include <AdvancedLabel.hpp>
#include <modules/gui/cocos/cocos.hpp>
#include <modules/gui/theming/manager.hpp>

#include <modules/i18n/DownloadPopup.hpp>
#include <modules/i18n/translations.hpp>
#include <modules/updater/updater.hpp>

#include <modules/gui/components/button.hpp>
#include <modules/gui/components/color.hpp>
#include <modules/gui/components/combo.hpp>
#include <modules/gui/components/input-float.hpp>
#include <modules/gui/components/input-text.hpp>
#include <modules/gui/components/label.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/gui/imgui/animation/easing.hpp>

using namespace eclipse;

static bool s_isInitialized = false;
static bool s_settingsImportPromptQueued = false;

static std::string normalizeSearchText(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}

static bool applySearchToComponent(gui::Component* component, std::string const& query, bool inheritedMatch = false) {
    auto title = normalizeSearchText(i18n::get(component->getTitle()));
    auto description = normalizeSearchText(i18n::get(component->getDescription()));
    auto id = normalizeSearchText(component->getId());
    bool ownMatch = !query.empty() && (
        title.find(query) != std::string::npos ||
        description.find(query) != std::string::npos ||
        id.find(query) != std::string::npos ||
        utils::matchesStringFuzzy(title, query)
    );

    bool descendantMatch = false;
    if (component->getType() == gui::ComponentType::Toggle) {
        if (auto* options = static_cast<gui::ToggleComponent*>(component)->getOptions()) {
            for (auto const& child : options->getComponents()) {
                descendantMatch = applySearchToComponent(child.get(), query, inheritedMatch || ownMatch) || descendantMatch;
            }
        }
    }

    bool matched = inheritedMatch || ownMatch || descendantMatch;
    if (matched) component->addFlag(gui::ComponentFlags::SearchedFor);
    else component->removeFlag(gui::ComponentFlags::SearchedFor);
    return matched;
}

static std::string safeProfileName(std::string value) {
    std::string result;
    result.reserve(std::min<size_t>(value.size(), 48));
    for (unsigned char c : value) {
        if (result.size() >= 48) break;
        if (std::isalnum(c) || c == '-' || c == '_') result.push_back(static_cast<char>(c));
        else if (c == ' ' && !result.empty() && result.back() != '-') result.push_back('-');
    }
    while (!result.empty() && (result.back() == '-' || result.back() == '_')) result.pop_back();
    return result.empty() ? "My-Pro-Setup" : result;
}

struct MenuSettingsSource {
    std::string name;
    std::filesystem::path path;
    bool megaHack = false;
};

static size_t countCompatibleSettings(matjson::Value const& root) {
    auto const& current = config::getStorage();
    std::unordered_set<std::string> matches;
    std::function<void(matjson::Value const&, size_t)> visit = [&](matjson::Value const& node, size_t depth) {
        if (depth > 12) return;
        if (node.isObject()) {
            for (auto const& entry : node) {
                auto key = entry.getKey();
                if (key && current.contains(*key) && current[*key].type() == entry.type()) {
                    matches.emplace(*key);
                } else if (entry.isObject() || entry.isArray()) {
                    visit(entry, depth + 1);
                }
            }
        } else if (node.isArray()) {
            for (auto const& entry : node) visit(entry, depth + 1);
        }
    };
    visit(root, 0);
    return matches.size();
}

static std::vector<MenuSettingsSource> findMenuSettingsSources() {
    std::unordered_set<std::string> seenPaths;
    std::set<std::string> detectedMenus;
    std::map<std::string, std::pair<MenuSettingsSource, size_t>> bestSources;

    // Keep migration discovery limited to the menus shown in the import UI.
    // Match their actual IDs/names instead of broad words such as "menu" or
    // "hack", which caused unrelated mods and every one of their JSON files
    // to show up as repeated entries.
    auto identifyMenu = [](std::string const& id, std::string const& name, std::string const& version) -> std::string {
        auto compact = [](std::string value) {
            value = normalizeSearchText(std::move(value));
            value.erase(std::remove_if(value.begin(), value.end(), [](unsigned char c) {
                return !std::isalnum(c);
            }), value.end());
            return value;
        };
        auto const compactId = compact(id);
        auto const compactName = compact(name);
        auto const compactIdentity = compact(id + " " + name);

        if (compactIdentity.find("megahack") != std::string::npos) {
            auto const compactVersion = compact(version);
            for (auto versionNumber : {"9", "8", "7", "6"}) {
                if (compactVersion.find(std::string("v") + versionNumber) != std::string::npos ||
                    compactName.find(std::string("v") + versionNumber) != std::string::npos ||
                    compactId.find(std::string("v") + versionNumber) != std::string::npos) {
                    return std::string("Mega Hack v") + versionNumber;
                }
            }
            return "Mega Hack";
        }
        if (compactIdentity.find("qolmod") != std::string::npos) return "QOLMod";
        if (compactIdentity.find("eclipsemenu") != std::string::npos || compactName == "eclipse" ||
            compactId == "eclipse" || compactId.ends_with(".eclipse")) return "Eclipse";
        if (compactIdentity.find("icreate") != std::string::npos) return "iCreate";
        if (compactIdentity.find("prismmenu") != std::string::npos || compactName == "prism") return "Prism Menu";
        if (compactName == "gdhm" || compactId.ends_with(".gdhm") || compactId == "gdhm") return "GDHM";
        if (compactName == "gdh" || compactId.ends_with(".gdh") || compactId == "gdh") return "GDH";
        return {};
    };

    // Scan both Geode's per-mod config folder and the mod's save folder. Many
    // menus keep exported profiles below version/profile subfolders rather than
    // at a fixed config.json path. Bound depth, count, and file size so a broken
    // or unrelated mod cannot make startup discovery expensive.
    for (auto* installed : geode::Loader::get()->getAllMods()) {
        if (!installed) continue;
        auto id = std::string(installed->getID());
        auto name = std::string(installed->getMetadata().getName());
        auto const displayName = name.empty() ? id : name;
        auto const menuName = identifyMenu(id, name, installed->getVersion().toVString());
        if (menuName.empty()) continue;
        bool const megaHack = menuName.starts_with("Mega Hack");
        detectedMenus.emplace(menuName);

        size_t examined = 0;
        auto inspectDirectory = [&](std::filesystem::path const& root) {
            if (root.empty() || examined >= 24) return;
            std::error_code ec;
            if (!std::filesystem::is_directory(root, ec)) return;
            auto options = std::filesystem::directory_options::skip_permission_denied;
            std::filesystem::recursive_directory_iterator it(root, options, ec), end;
            for (; it != end && examined < 24; it.increment(ec)) {
                if (ec) { ec.clear(); continue; }
                auto depth = it.depth();
                if (it->is_directory(ec) && depth >= 3) it.disable_recursion_pending();
                if (ec || !it->is_regular_file(ec) || it->path().extension() != ".json") continue;
                ++examined;
                auto fileSize = it->file_size(ec);
                if (ec || fileSize == 0 || fileSize > 4 * 1024 * 1024) { ec.clear(); continue; }
                auto parsed = geode::utils::file::readJson(it->path());
                if (parsed.isErr() || !parsed.unwrap().isObject()) continue;

                auto const& json = parsed.unwrap();
                bool const megaFormat = megaHack &&
                    (json["PROFILES"].isObject() || json["V_DECIMAL"].isObject() || json["V_BOOL"].isObject());
                auto compatibleCount = countCompatibleSettings(json);
                // Ignore unrelated/unrecognized configs. Keep only a real
                // Mega Hack profile or a file with compatible settings.
                if (!megaFormat && compatibleCount == 0) continue;
                auto normalizedPath = it->path().lexically_normal().string();
                if (!seenPaths.emplace(normalizedPath).second) continue;
                size_t const score = compatibleCount + (megaFormat ? 1000000 : 0);
                auto candidate = MenuSettingsSource{menuName, it->path(), megaFormat};
                auto existing = bestSources.find(menuName);
                if (existing == bestSources.end() || score > existing->second.second) {
                    bestSources[menuName] = {std::move(candidate), score};
                }
            }
        };

        inspectDirectory(installed->getSaveDir());
        inspectDirectory(installed->getConfigDir(false));
    }

#ifdef GEODE_IS_WINDOWS
    // Also cover standalone Mega Hack installations that are not registered as
    // Geode mods. Its v9 data has a stable filename but may be in either user
    // data root depending on the installer.
    if (auto* localAppData = std::getenv("LOCALAPPDATA")) {
        auto root = std::filesystem::path(localAppData) / "GeometryDash";
        for (auto const& path : {
            root / "geode" / "mods" / "absolllute.megahack" / "v9" / "hackpro.json",
            root / "Mega Hack" / "v9" / "hackpro.json",
            root / "MegaHack" / "v9" / "hackpro.json"
        }) {
            std::error_code ec;
            if (!std::filesystem::is_regular_file(path, ec)) continue;
            auto parsed = geode::utils::file::readJson(path);
            if (parsed.isErr() || !parsed.unwrap().isObject()) continue;
            auto const& json = parsed.unwrap();
            if (!json["PROFILES"].isObject() && !json["V_DECIMAL"].isObject() && !json["V_BOOL"].isObject()) continue;
            auto normalizedPath = path.lexically_normal().string();
            if (seenPaths.emplace(normalizedPath).second) {
                auto const menuName = identifyMenu("absolllute.megahack", "Mega Hack", "v9");
                detectedMenus.emplace(menuName);
                bestSources[menuName] = {MenuSettingsSource{menuName, path, true}, 1000000};
            }
        }
    }
#endif

    // Add each recognized menu once, even if it has no saved settings file or
    // keeps several profile JSON files. Prefer the most compatible candidate.
    std::vector<MenuSettingsSource> sources;
    sources.reserve(detectedMenus.size());
    for (auto const& name : detectedMenus) {
        auto source = bestSources.find(name);
        if (source != bestSources.end()) sources.push_back(std::move(source->second.first));
        else sources.push_back({name, {}, false});
    }
    return sources;
}

static size_t importMenuSettings(MenuSettingsSource const& source) {
    if (source.path.empty()) return 0;
    auto result = geode::utils::file::readJson(source.path);
    if (result.isErr() || !result.unwrap().isObject()) return 0;
    auto const& json = result.unwrap();
    size_t imported = 0;

    if (!source.megaHack) {
        auto& current = config::getStorage();
        std::function<void(matjson::Value const&)> visit = [&](matjson::Value const& node) {
            if (!node.isObject()) return;
            for (auto const& entry : node) {
                auto key = entry.getKey();
                if (key && current.contains(*key) && current[*key].type() == entry.type()) {
                    current.set(*key, entry);
                    config::executeCallbacks(*key);
                    ++imported;
                } else if (entry.isObject()) visit(entry);
            }
        };
        visit(json);
        return imported;
    }

    // Mega Hack v9 separates its values by type and stores enabled features in
    // the DEFAULT profile. Map only features with a clear RawTrampis equivalent.
    static constexpr std::array<std::pair<std::string_view, std::string_view>, 6> numericMap = {{
        {"DISPLAY/FPS/SPINNER", "global.fpsbypass"},
        {"DISPLAY/PHYSICS_BYPASS/SPINNER", "global.tpsbypass"},
        {"SPEEDHACK/LAYOUT/SPINNER", "global.speedhack"},
        {"LEVEL/AUTO_DEAFEN/DROPDOWN/DEAFEN_AT", "level.autodeafen"},
        {"STATUS/COSMETIC/SCALE", "labels.cheat-indicator.scale"},
        {"STATUS/COSMETIC/OPACITY", "labels.cheat-indicator.opacity"}
    }};
    auto apply = [&](std::string_view target, matjson::Value value) {
        auto& storage = config::getStorage();
        if (!storage.contains(target)) return false;
        auto key = std::string(target);
        storage.set(key, std::move(value));
        config::executeCallbacks(key);
        ++imported;
        return true;
    };

    auto const& decimals = json["V_DECIMAL"];
    if (decimals.isObject()) for (auto const& entry : decimals) {
        auto key = entry.getKey();
        if (!key || entry.type() != matjson::Type::Number) continue;
        auto mapped = std::find_if(numericMap.begin(), numericMap.end(), [&](auto const& item) { return item.first == *key; });
        if (mapped == numericMap.end()) continue;
        auto value = entry.as<double>();
        if (value.isErr()) continue;
        auto number = std::clamp(value.unwrap(), 0.0, 100000.0);
        if (mapped->second == "global.speedhack") number = std::clamp(number / 100.0, 0.0001, 1000.0);
        else if (mapped->second == "level.autodeafen") number = std::clamp(number, 1.0, 99.0);
        else if (mapped->second == "labels.cheat-indicator.scale") number = std::clamp(number, 0.1, 2.0);
        else if (mapped->second == "labels.cheat-indicator.opacity") number = std::clamp(number, 0.0, 1.0);
        apply(mapped->second, matjson::Value(number));
    }

    static constexpr std::array<std::pair<std::string_view, std::string_view>, 16> profileMap = {{
        {"COSMETIC/HACK_NO_END_SHAKE", "level.noendshake"},
        {"COSMETIC/HACK_WAVE_TRAIL_ON_DEATH", "player.wavetrailondeath"},
        {"COSMETIC/HACK_NO_WAVE_TRAIL_BEHIND", "player.nowavetrailbehind"},
        {"BYPASS/HACK_UNLOCK_ICONS", "bypass.unlockicons"},
        {"BYPASS/HACK_UNLOCK_SHOPS", "bypass.unlockshops"},
        {"BYPASS/HACK_UNLOCK_VAULTS", "bypass.unlockvaults"},
        {"COSMETIC/HACK_NO_DEATH_EFFECT", "player.nodeatheffect"},
        {"COSMETIC/HACK_NO_PULSE", "level.nopulse"},
        {"COSMETIC/HACK_NO_SHAKE", "level.noshake"},
        {"COSMETIC/HACK_SOLID_WAVE_TRAIL", "player.solidwavetrail"},
        {"DISPLAY/HACK_FRAME_EXTRAPOLATION", "global.frame-extrapolation"},
        {"LEVEL/SMART_STARTPOS/HACK_SMART_STARTPOS", "level.smartstartpos"},
        {"LEVEL/RANDOM_SEED/DROPDOWN/HACK_LOCK_VARIANCE", "level.randomseed.constantseed"},
        {"LEVEL/SHOW_HITBOXES_ON_DEATH/HACK_SHOW_HITBOXES_ON_DEATH", "level.showhitboxes.ondeath"},
        {"LEVEL/STARTPOS_SWITCHER/HACK_STARTPOS_SWITCHER", "level.startpos_switcher"},
        {"UNIVERSAL/HACK_FAST_CHESTS", "bypass.fastchests"}
    }};
    auto const& profile = json["PROFILES"]["DEFAULT"];
    std::unordered_set<std::string> enabled;
    if (profile.isArray()) for (auto const& value : profile) {
        auto path = value.asString();
        if (path.isOk()) enabled.emplace(path.unwrap());
    }
    for (auto const& [path, target] : profileMap) {
        if (!enabled.contains(std::string(path))) continue;
        if (target == "level.randomseed.constantseed") apply("level.randomseed", matjson::Value(true));
        apply(target, matjson::Value(true));
    }

    // Import explicit boolean options when the local config has the same key.
    static constexpr std::array<std::pair<std::string_view, std::string_view>, 3> booleanMap = {{
        {"LEVEL/NOCLIP/DROPDOWN/PLAYER_1", "player.noclip.p1"},
        {"LEVEL/NOCLIP/DROPDOWN/PLAYER_2", "player.noclip.p2"},
        {"LEVEL/NOCLIP/DROPDOWN/TINT/CHECKBOX", "player.noclip.tint"}
    }};
    auto const& booleans = json["V_BOOL"];
    if (booleans.isObject()) for (auto const& entry : booleans) {
        auto key = entry.getKey();
        if (!key || entry.type() != matjson::Type::Bool) continue;
        auto mapped = std::find_if(booleanMap.begin(), booleanMap.end(), [&](auto const& item) { return item.first == *key; });
        if (mapped != booleanMap.end()) apply(mapped->second, entry);
    }
    return imported;
}

static void promptForMenuSettingsImport() {
    constexpr std::string_view marker = "migration.settings-import-v6.1.1";
    if (config::get<bool>(marker, false) || s_settingsImportPromptQueued) return;

    auto sources = findMenuSettingsSources();
    if (sources.empty()) {
        geode::log::info("Settings import check: no compatible menu settings file found; will retry on the next menu entry");
        return;
    }

    geode::log::info("Queueing first-run settings import prompt for {} source(s)", sources.size());
    std::string names;
    for (auto const& source : sources) {
        geode::log::info("Settings import source detected: {} ({})", source.name, source.path.string());
        if (!names.empty()) names += ", ";
        names += source.name;
    }

    auto popup = geode::PopupManager::get().quickPopup(
        "Import Settings",
        fmt::format("Detected {}. RawTrampis will copy matching settings, including supported Mega Hack profile toggles and values. Other menu settings are matched against compatible RawTrampis options. Only matched settings will change.", names),
        "Skip", "Copy Settings",
        [sources = std::move(sources)](auto*, bool copySettings) {
            if (copySettings) {
                size_t total = 0;
                bool hasFile = false;
                for (auto const& source : sources) total += importMenuSettings(source);
                for (auto const& source : sources) hasFile = hasFile || !source.path.empty();
                if (!hasFile) {
                    geode::Notification::create("Menu detected, but no saved settings file was found", geode::NotificationIcon::Warning)->show();
                } else {
                    geode::log::info("Imported {} compatible settings from detected mod menus", total);
                    geode::Notification::create(fmt::format("Imported {} compatible settings", total), geode::NotificationIcon::Info)->show();
                }
            }
            config::set("migration.settings-import-v6.1.1", true);
            config::save();
        }
    );
    popup.setPriority();
    popup.showQueue();
    s_settingsImportPromptQueued = true;
}

static void toggleMenu(keybinds::KeyEvent evt = {}) {
    // Floating-button calls have no key event; the keyboard binding is dispatched
    // only on key-down. Ignore releases in case a caller ever forwards them here.
    if (evt.props.key != keybinds::Keys::None && !evt.down) return;

    auto& engine = gui::Engine::get();
    // Reconcile from actual renderer state so an interrupted window animation or
    // a renderer transition cannot make the hotkey open a second time instead
    // of closing the existing menu.
    engine.toggle();
    config::save();
    gui::ThemeManager::get()->saveTheme();
}

class $modify(ClearCacheGMHook, GameManager) {
    void reloadAllStep5() {
        GameManager::reloadAllStep5();
        utils::purgeAllSingletons();
        gui::blur::cleanup();
        #ifdef ECLIPSE_USE_FLOATING_BUTTON
        gui::FloatingButton::get()->reloadSprite();
        #endif
    }
};

class $modify(EclipseButtonMLHook, MenuLayer) {
    bool init() override {
        if (!MenuLayer::init()) return false;
        // Queue the import prompt during layer initialization. PopupManager waits
        // until the scene transition and any existing dialogs have finished.
        promptForMenuSettingsImport();

        // #ifdef ECLIPSE_DEBUG_BUILD
        // {
        //     auto menu = this->getChildByID("bottom-menu");
        //     auto rendererSwitchButton = CCMenuItemSpriteExtra::create(
        //         cocos2d::CCSprite::createWithSpriteFrameName("GJ_editModeBtn_001.png"),
        //         this, menu_selector(EclipseButtonMLHook::onToggleRenderer)
        //     );
        //     rendererSwitchButton->setID("render-switch"_spr);
        //     menu->addChild(rendererSwitchButton);
        //     menu->updateLayout();
        // }
        // #endif

        if (s_isInitialized) {
            updater::checkForUpdates();
            return true;
        }

        // Compile blur shader
        gui::blur::init();

        // Initialize the GUI engine.
        gui::Engine::get().init();

        #ifdef ECLIPSE_USE_FLOATING_BUTTON
        // This will create the floating button and keep it across scenes
        gui::FloatingButton::get()->setCallback([]{ toggleMenu(); });
        #endif

        // Register the keybind
        auto& key = keybinds::Manager::get()->registerKeybind("menu.toggle", "Toggle UI", toggleMenu);
        config::setIfEmpty<keybinds::KeybindProps>("menu.toggleKey", keybinds::KeybindProps{keybinds::Keys::Tab});
        key.setKey(config::get<keybinds::KeybindProps>("menu.toggleKey", keybinds::KeybindProps{keybinds::Keys::Tab}));
        key.setInitialized(true);
        hack::lateInitializeHacks();

        s_isInitialized = true;
        updater::checkForUpdates();

        return true;
    }

    // void onToggleRenderer(CCObject* sender) {
    //     auto type = gui::Engine::getRendererType() == gui::RendererType::ImGui
    //                     ? gui::RendererType::Cocos2d
    //                     : gui::RendererType::ImGui;
    //     gui::ThemeManager::get()->setRenderer(type);
    // }
};

class HackUpdater : public cocos2d::CCObject {
public:
    static HackUpdater* create() {
        auto ret = new HackUpdater();
        ret->autorelease();
        return ret;
    }

    void update(float dt) override {
        for (const auto& hack : hack::getUpdatedHacks())
            hack->update();

        keybinds::Manager::get()->update();
        gui::blur::update(dt);
    }
};

$on_mod(Loaded) {
    // Allow user to change disable VBO (resolves issues on older hardware)
    auto* mod = geode::Mod::get();
    ImGuiCocos::get().setForceLegacy(mod->getSettingValue<bool>("legacy-render"));
    geode::listenForSettingChanges<bool>("legacy-render", [](bool value) {
        ImGuiCocos::get().setForceLegacy(value);
    });

    // Load the configuration file.
    config::load();
    config::setIfEmpty("menu.animateWindows", true);
    config::setIfEmpty("menu.animationDuration", 0.42);

    // Load language files
    i18n::init();

    // Initialize the hacks.
    hack::initializeHacks();

    // Load keybinds
    keybinds::Manager::get()->init();

    gui::ThemeManager::get();

    // Add bitmap fonts to texture search path
    auto bmfontPath = geode::Mod::get()->getConfigDir() / "bmfonts";
    std::error_code ec;
    std::filesystem::create_directories(bmfontPath / GEODE_MOD_ID, ec);
    if (ec) {
        geode::log::warn("Failed to create bitmap fonts directory {}: {}", bmfontPath, ec.message());
    }

    utils::get<cocos2d::CCFileUtils>()->addSearchPath(geode::utils::string::pathToString(bmfontPath).c_str());
    geode::log::info("Added bitmap fonts to search path: {}", bmfontPath);

    // Keep branding, theme selection, and search together in the RawTrampis tab.
    {
        using namespace gui;
        auto tab = MenuTab::find("tab.rawtrampis");
        tab->addLabel("rawtrampis.pro-label");
        auto availableThemes = ThemeManager::listAvailableThemes();
        std::vector<std::string> themeNames = {};
        for (auto const& theme : availableThemes) {
            themeNames.push_back(theme.name);
        }
        if (!themeNames.empty()) {
            auto selectedTheme = std::clamp(config::get<int>("themeIndex", 0), 0, static_cast<int>(themeNames.size()) - 1);
            auto currentTheme = ThemeManager::get()->getThemeName();
            auto currentThemeIt = std::ranges::find(themeNames, currentTheme);
            if (currentThemeIt != themeNames.end()) {
                selectedTheme = static_cast<int>(std::distance(themeNames.begin(), currentThemeIt));
                config::set("themeIndex", selectedTheme);
            }
            auto themeCombo = tab->addCombo("interface.theme", "themeIndex", themeNames, selectedTheme);
            themeCombo->callback([availableThemes](int value) {
                if (value < 0 || value >= static_cast<int>(availableThemes.size())) return;
                if (!ThemeManager::get()->loadTheme(availableThemes[value].path)) return;
                config::set("themeIndex", value);
                ThemeManager::get()->setUIScale(config::getTemp<float>("uiScale", 1.f));
                ThemeManager::get()->saveTheme();
            });
        }

        auto autoFocus = config::get<bool>("interface.search-auto-focus", false);
        auto searchInput = tab->addInputText("interface.search", "search");
        searchInput->callback([](std::string input) {
            auto query = normalizeSearchText(std::move(input));
            config::setTemp("search.active", !query.empty());
            for (auto& currentTab : Engine::get().getTabs()) {
                bool hasFoundComponent = false;
                for (auto& component : currentTab.getComponents()) {
                    hasFoundComponent = applySearchToComponent(component.get(), query) || hasFoundComponent;
                }
                currentTab.setSearchedFor(!query.empty() && hasFoundComponent);
            }
        })->disableSaving()
          ->setFlags(autoFocus ? ComponentFlags::StartWithKeyboardFocus : ComponentFlags::None);
        tab->addToggle("interface.search-auto-focus")
            ->setDescription()->callback([searchInput](bool value) {
                searchInput->setFlags(value ? ComponentFlags::StartWithKeyboardFocus : ComponentFlags::None);
            });
        tab->addButton("rawtrampis.clear-search")->callback([searchInput] {
            searchInput->setValue("");
            searchInput->triggerCallback("");
        })->setDescription();
        tab->addButton("rawtrampis.reset-theme")->callback([availableThemes = ThemeManager::listAvailableThemes()] {
            auto it = std::ranges::find_if(availableThemes, [](ThemeMeta const& theme) {
                return theme.path.filename() == "rawtrampis-blue.json";
            });
            if (it == availableThemes.end()) return;
            auto index = static_cast<int>(std::distance(availableThemes.begin(), it));
            if (!ThemeManager::get()->loadTheme(it->path)) return;
            config::set("themeIndex", index);
            ThemeManager::get()->saveTheme();
        })->setDescription();

        auto profileName = tab->addInputText("rawtrampis.profile-name", "profileName");
        profileName->setValue(config::get<std::string>("rawtrampis.profile-name", "My Pro Setup"));
        profileName->callback([](std::string value) { config::set("rawtrampis.profile-name", value); });
        tab->addButton("rawtrampis.save-profile")->callback([profileName] {
            auto name = safeProfileName(profileName->getValue());
            config::saveProfile(name);
            config::save();
        })->setDescription();
        tab->addButton("rawtrampis.load-profile")->callback([profileName] {
            auto name = safeProfileName(profileName->getValue());
            auto availableProfiles = config::getProfiles();
            if (std::ranges::find(availableProfiles, name) != availableProfiles.end()) config::loadProfile(name);
        })->setDescription();

        auto settingsFilter = geode::utils::file::FilePickOptions::Filter{
            "RawTrampis Settings (*.json)", {"*.json"}
        };
        tab->addButton("rawtrampis.export-settings")->callback([settingsFilter] {
            geode::async::spawn(
                geode::utils::file::pick(geode::utils::file::PickMode::SaveFile,
                    {geode::Mod::get()->getSaveDir(), {settingsFilter}}),
                [](geode::utils::file::PickResult result) {
                    if (!result) return;
                    auto path = std::move(result).unwrap();
                    if (!path) return;
                    auto output = *path;
                    if (output.extension() != ".json") output.replace_extension(".json");
                    gui::ThemeManager::get()->saveTheme();
                    matjson::Value bundle = matjson::Value::object();
                    bundle.set("format", "rawtrampis.settings");
                    bundle.set("version", 1);
                    bundle.set("config", config::getStorage());
                    auto themePath = geode::Mod::get()->getSaveDir() / "theme.json";
                    auto theme = geode::utils::file::readJson(themePath);
                    if (theme.isOk() && theme.unwrap().isObject()) bundle.set("theme", theme.unwrap());
                    auto written = geode::utils::file::writeStringSafe(output, bundle.dump(2));
                    if (written.isErr()) {
                        geode::Notification::create("Settings export failed", geode::NotificationIcon::Error)->show();
                        geode::log::error("Failed to export RawTrampis settings: {}", written.unwrapErr());
                        return;
                    }
                    geode::Notification::create("RawTrampis settings exported", geode::NotificationIcon::Info)->show();
                }
            );
        })->setDescription();
        tab->addButton("rawtrampis.import-settings")->callback([settingsFilter] {
            auto importSettingsFrom = [settingsFilter] {
                geode::async::spawn(
                    geode::utils::file::pick(geode::utils::file::PickMode::OpenFile,
                        {geode::Mod::get()->getSaveDir(), {settingsFilter}}),
                    [](geode::utils::file::PickResult result) {
                        if (!result) return;
                        auto path = std::move(result).unwrap();
                        if (!path) return;
                        gui::Engine::queueAfterDrawing([path = *path] {
                            auto parsed = geode::utils::file::readJson(path);
                            if (parsed.isErr() || !parsed.unwrap().isObject()) {
                                geode::Notification::create("Invalid RawTrampis settings file", geode::NotificationIcon::Error)->show();
                                return;
                            }
                            auto const& root = parsed.unwrap();
                            auto format = root["format"].as<std::string>();
                            bool isBundle = format.isOk() && format.unwrap() == "rawtrampis.settings";
                            auto const& values = isBundle ? root["config"] : root;
                            if (!values.isObject()) {
                                geode::Notification::create("Settings file has no valid config object", geode::NotificationIcon::Error)->show();
                                return;
                            }
                            auto& current = config::getStorage();
                            size_t imported = 0;
                            for (auto const& entry : values) {
                                auto key = entry.getKey();
                                if (!key || !current.contains(*key) || current[*key].type() != entry.type()) continue;
                                current.set(*key, entry);
                                config::executeCallbacks(*key);
                                ++imported;
                            }
                            bool themeImported = false;
                            if (isBundle && root["theme"].isObject()) {
                                auto temporaryTheme = geode::Mod::get()->getSaveDir() / "theme-import.json";
                                auto savedTheme = geode::utils::file::writeStringSafe(temporaryTheme, root["theme"].dump(2));
                                if (savedTheme.isOk() && gui::ThemeManager::get()->loadTheme(temporaryTheme)) {
                                    gui::ThemeManager::get()->saveTheme();
                                    themeImported = true;
                                }
                                std::error_code ec;
                                std::filesystem::remove(temporaryTheme, ec);
                            }
                            config::save();
                            geode::Notification::create(fmt::format("Imported {} compatible settings{}", imported,
                                themeImported ? " and the selected theme" : ""), geode::NotificationIcon::Info)->show();
                        });
                    }
                );
            };
            geode::createQuickPopup("Import RawTrampis Settings",
                "Matching settings in this file will replace their current values. Continue?",
                "Cancel", "Choose File", [importSettingsFrom](auto*, bool confirmed) {
                    if (confirmed) importSettingsFrom();
                });
        })->setDescription();
    }

    // Add the appearance, accessibility, and animation controls to Interface.
    {
        using namespace gui;
        auto tab = MenuTab::find("tab.interface");
        tab->addInputFloat("interface.ui-scale", "uiScale", 0.75f, 2.f, "x%.3f")
           ->callback([](float value) {
               ThemeManager::get()->setUIScale(value);
           })->disableSaving()->setFlags(ComponentFlags::DisableCocos);
        config::setIfEmpty("interface.dpi-scaling", true);
        tab->addToggle("interface.dpi-scaling")
           ->setDescription()
           ->setFlags(ComponentFlags::DisableCocos);

        auto fontCombo = tab->addCombo("interface.font", "fontIndex", ThemeManager::getFontNames(), 0);
        fontCombo->callback([](int value) {
            ThemeManager::get()->setSelectedFont(value);
        })->disableSaving()->setFlags(ComponentFlags::DisableCocos);
        tab->addInputFloat("interface.font-size", "fontSize", 10.f, 64.f)
           ->callback([](float value) {
               if (value >= 10.f) ThemeManager::get()->setFontSize(value);
           })->disableSaving()->setFlags(ComponentFlags::DisableCocos);
        tab->addButton("interface.reload-fonts")->callback([fontCombo] {
            ImGuiCocos::get().reload();
            fontCombo->setItems(ThemeManager::getFontNames());
        })->setFlags(ComponentFlags::DisableCocos);

        tab->addCombo("interface.layout-type", "layout", {"Tabbed", "Panel", "Sidebar"}, 0)
           ->callback([](int value) {
               ThemeManager::get()->setLayoutMode(static_cast<imgui::LayoutMode>(value));
           })->disableSaving()->setFlags(ComponentFlags::DisableCocos);

        tab->addCombo("interface.style", "style", imgui::THEME_NAMES, 0)
           ->callback([](int value) {
               ThemeManager::get()->setComponentTheme(static_cast<imgui::ComponentTheme>(value));
           })->disableSaving()->setFlags(ComponentFlags::DisableCocos);

        auto blurToggle = tab->addToggle("interface.enable-blur", "blurEnabled")
                             ->callback([](bool value) { ThemeManager::get()->setBlurEnabled(value); });
        blurToggle->addOptions([](auto opt) {
            opt->addInputFloat("interface.blur-speed", "blurSpeed", 0.f, 10.f, "%.3f s")
               ->callback([](float value) { ThemeManager::get()->setBlurSpeed(value); })
               ->disableSaving();
        });
        blurToggle->disableSaving();
        blurToggle->setFlags(ComponentFlags::DisableCocos);

        config::setIfEmpty<bool>("menu.animateWindows", true);
        config::setIfEmpty("menu.animationDuration", 0.3);
        config::setIfEmpty("menu.animationEasingType", animation::Easing::Quadratic);
        config::setIfEmpty("menu.animationEasingMode", animation::EasingMode::EaseInOut);
        auto animateToggle = tab->addToggle("menu.animateWindows")->setDescription();
        animateToggle->addOptions([](auto opt) {
            opt->addInputFloat("menu.animationDuration", 0.f, 10.f, "%.3f s");
            opt->addCombo("menu.animationEasingType", {
                i18n::get_("menu.animationEasingType.0"),
                i18n::get_("menu.animationEasingType.1"),
                i18n::get_("menu.animationEasingType.2"),
                i18n::get_("menu.animationEasingType.3"),
                i18n::get_("menu.animationEasingType.4"),
                i18n::get_("menu.animationEasingType.5"),
                i18n::get_("menu.animationEasingType.6"),
                i18n::get_("menu.animationEasingType.7"),
                i18n::get_("menu.animationEasingType.8"),
                i18n::get_("menu.animationEasingType.9"),
                i18n::get_("menu.animationEasingType.10"),
            }, 2);
            opt->addCombo("menu.animationEasingMode", {
                i18n::get_("menu.animationEasingMode.0"),
                i18n::get_("menu.animationEasingMode.1"),
                i18n::get_("menu.animationEasingMode.2"),
            }, 2);
        });
        animateToggle->setFlags(ComponentFlags::OnlyTabbed);

        config::setIfEmpty<bool>("menu.horizontallyCenter", true);
        tab->addToggle("menu.horizontallyCenter")->setFlags(ComponentFlags::OnlyTabbed);

    #ifdef ECLIPSE_USE_FLOATING_BUTTON

        config::setIfEmpty<float>("float-btn.max-opacity", 1.f);
        config::setIfEmpty<float>("float-btn.min-opacity", 0.5f);
        config::setIfEmpty<bool>("float-btn.show-in-level", false);
        config::setIfEmpty<bool>("float-btn.show-in-editor", true);
        config::setIfEmpty<float>("float-btn.scale", 0.25f);
        tab->addLabel("float-btn.title")->setFlags(ComponentFlags::DisableImGui);
        tab->addInputFloat("float-btn.max-opacity", 0.1f, 1.f)->setFlags(ComponentFlags::DisableImGui);
        tab->addInputFloat("float-btn.min-opacity", 0.1f, 1.f)->setFlags(ComponentFlags::DisableImGui);
        tab->addToggle("float-btn.show-in-level")->setFlags(ComponentFlags::DisableImGui);
        tab->addToggle("float-btn.show-in-editor")->setFlags(ComponentFlags::DisableImGui);
        tab->addInputFloat("float-btn.scale", 0.15f, 1.f)->setFlags(ComponentFlags::DisableImGui);

    #endif

        auto accentColor = tab->addColorComponent("interface.accent-color", "accent", true);
        accentColor->callback([](const Color& color) {
            ThemeManager::get()->applyAccentColor(color);
        })->disableSaving();

        auto backgroundColor = tab->addColorComponent("interface.background-color", "background", true);
        backgroundColor->callback([](const Color& color) {
            ThemeManager::get()->applyBackgroundColor(color);
        })->disableSaving();

        auto languageCombo = tab->addCombo(
            "interface.language", "language.index",
            i18n::getAvailableLanguages(), i18n::getLanguageIndex()
        );
        languageCombo->callback([languageCombo](int value) {
            if (Engine::getRendererType() == RendererType::Cocos2d) {
                auto meta = i18n::fetchAvailableLanguages()[value];
                if (i18n::hasBitmapFont(meta.charset)) {
                    i18n::setLanguage(i18n::fetchAvailableLanguages()[value].code);
                    config::set("language", i18n::getCurrentLanguage());
                    languageCombo->setItems(i18n::getAvailableLanguages());
                } else {
                    auto oldIndex = i18n::getLanguageIndex();
                    config::setTemp("language.index", oldIndex);
                    Popup::create(
                        i18n::get_("common.warning"),
                        i18n::get_("interface.font-not-found"),
                        i18n::get_("common.yes"),
                        i18n::get_("common.no"),
                        [charset = std::move(meta.charset)](bool yes) {
                            if (!yes) return;
                            i18n::DownloadPopup::create(charset)->show();
                        }
                    );
                }
            } else {
                i18n::setLanguage(i18n::fetchAvailableLanguages()[value].code);
                config::set("language", i18n::getCurrentLanguage());

                languageCombo->setItems(i18n::getAvailableLanguages());

                // Reload fonts if in ImGui mode
                ImGuiCocos::get().reload();
            }
        })->disableSaving();

    }

    // Schedule hack updates
    cocos2d::CCScheduler::get()->scheduleSelector(
        schedule_selector(HackUpdater::update),
        HackUpdater::create(), 0.f, false
    );

    geode::listenForSettingChanges<std::string>("menu-style", [](std::string const& style) {
        gui::Engine::get().setRenderer(
            style == "ImGui" ? gui::RendererType::ImGui : gui::RendererType::Cocos2d
        );
    });

    auto applyDisplayMode = [](std::string const& mode) {
        auto* manager = GameManager::sharedState();
        if (!manager) return;
        if (mode == "Fullscreen") {
            manager->switchScreenMode(true, false, true, false);
        } else if (mode == "Borderless Classic") {
            manager->switchScreenMode(false, true, true, false);
        } else {
            manager->switchScreenMode(false, false, true, false);
        }
    };
    applyDisplayMode(mod->getSettingValue<std::string>("display-mode"));
    geode::listenForSettingChanges<std::string>("display-mode", applyDisplayMode);
}

