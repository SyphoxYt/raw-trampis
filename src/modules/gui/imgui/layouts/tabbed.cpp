#include "tabbed.hpp"
#include <utils.hpp>
#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/base-component.hpp>
#include <modules/gui/imgui/imgui.hpp>
#include <modules/gui/theming/manager.hpp>
#include <Geode/loader/Mod.hpp>

namespace eclipse::gui::imgui {

    void TabbedLayout::init() {
        m_windows.clear();
        m_actions.clear();
        m_wasDraggingWindow = false;

        // Load tabs
        auto& tabs = Engine::get().getTabs();
        m_windows.reserve(tabs.size());
        for (auto& tab : tabs) {
            m_windows.emplace_back(tab.getTitle(), [tab = &tab] {
                for (auto& component : tab->getComponents()) {
                    if (component->getFlags() & ComponentFlags::DisableTabbed) continue;
                    ImGuiRenderer::get()->visitComponent(component.get());
                }
            });
        }

        // Load saved window states
        {
            auto windowStates = config::get("windows", std::vector<matjson::Value>());
            // Re-sort once for each installed mod version. This makes an update
            // pick up new panels and changed sizes using the same routine as the
            // user's Auto Sort button, while preserving manual moves afterward.
            auto const installedVersion = geode::Mod::get()->getVersion().toVString();
            constexpr std::string_view layoutRevision = "rawtrampis-v1-layout-2";
            m_needsInitialStack =
                config::get<std::string>("menu.lastAutoSortedVersion", "") != installedVersion ||
                config::get<std::string>("menu.lastAutoSortedLayoutRevision", "") != layoutRevision;
            for (auto &windowState: windowStates) {
                auto title = windowState["title"].as<std::string>().unwrapOrDefault();
                auto window = std::ranges::find_if(m_windows, [&title](Window const& w) {
                    return w.getTitle() == title;
                });
                if (window != m_windows.end()) {
                    window->applyJson(windowState);
                    window->setDrawPosition(window->getPosition());
                }
            }
        }

        // Even with window animations disabled, measure all panels once before
        // the first display so Auto Sort uses their real sizes on migration.
        m_preloadStep = (config::get("menu.animateWindows", true) || m_needsInitialStack) ? 0 : 2;
    }

    bool TabbedLayout::shouldRender() const {
        return Engine::get().isToggled() || wantStayVisible();
    }

    bool TabbedLayout::wantStayVisible() const {
        return !m_actions.empty() || m_preloadStep < 2;
    }

    void TabbedLayout::draw() {
        switch (m_preloadStep) {
            case 0:
                // Render windows once, to get the correct size
                ImGui::GetStyle().Alpha = 0.f;
                ImGui::GetStyle().WindowShadowSize = 0.f;
                for (auto &window: m_windows) {
                    // Measure every panel expanded, including panels saved as
                    // collapsed. Auto Sort needs the expanded dimensions.
                    window.setOpen(true);
                    window.draw(true);
                }
                // Load saved window states
                {
                    auto screenSize = ImGui::GetIO().DisplaySize;
                    bool hasCorruptedPosition = false;
                    bool hasOverlappingWindows = false;
                    auto windowStates = config::get("windows", std::vector<matjson::Value>());
                    for (auto& windowState: windowStates) {
                        auto title = windowState["title"].as<std::string>().unwrapOrDefault();
                        auto window = std::ranges::find_if(m_windows, [&title](Window const& window) {
                            return window.getTitle() == title;
                        });
                        if (window != m_windows.end()) {
                            window->applyJson(windowState);
                            auto pos = window->getPosition();
                            auto size = window->getSize();
                            if (screenSize.x > 0.f && screenSize.y > 0.f &&
                                (pos.x + size.x < 20.f || pos.y + size.y < 20.f ||
                                 pos.x > screenSize.x - 20.f || pos.y > screenSize.y - 20.f)) {
                                hasCorruptedPosition = true;
                            }
                            window->setDrawPosition(window->getPosition());
                        }
                    }
                    // Existing configs can contain saved positions from an
                    // earlier first-run pass where all panels were measured
                    // at their default origin. Detect substantial intersections
                    // and repair that layout once instead of preserving the
                    // pile-up forever.
                    for (size_t i = 0; i < m_windows.size() && !hasOverlappingWindows; ++i) {
                        auto const& a = m_windows[i];
                        if (!a.isOpen()) continue;
                        for (size_t j = i + 1; j < m_windows.size(); ++j) {
                            auto const& b = m_windows[j];
                            if (!b.isOpen()) continue;
                            auto const& aPos = a.getPosition();
                            auto const& bPos = b.getPosition();
                            auto overlapX = std::min(aPos.x + a.getSize().x, bPos.x + b.getSize().x) - std::max(aPos.x, bPos.x);
                            auto overlapY = std::min(aPos.y + a.getSize().y, bPos.y + b.getSize().y) - std::max(aPos.y, bPos.y);
                            if (overlapX > 12.f && overlapY > 12.f) {
                                hasOverlappingWindows = true;
                                break;
                            }
                        }
                    }
                    if (screenSize.x > 0.f && screenSize.y > 0.f &&
                        (hasCorruptedPosition || hasOverlappingWindows || m_needsInitialStack)) {
                        // Call the exact same operation as the Auto Sort Tabs
                        // button so first launch cannot drift from its layout.
                        resetWindowPositions();
                    }
                }
                m_preloadStep = 1;
                return;
            case 1:
                // Move windows outside the screen to prepare for animation
                for (auto& window : m_windows) {
                    window.draw(true);
                    window.setDrawPosition(randomWindowPosition(window));
                }
                ImGui::GetStyle().Alpha = 1.f;
                m_preloadStep = 2;

                // If the menu was already toggled open during preload, start the
                // open animation cleanly from the off-screen positions.
                m_actions.clear();
                if (Engine::get().isToggled() && config::get<bool>("menu.animateWindows", true)) {
                    double duration = config::get("menu.animationDuration", 0.3);
                    auto easingType = config::get("menu.animationEasingType", animation::Easing::Quadratic);
                    auto easingMode = config::get("menu.animationEasingMode", animation::EasingMode::EaseInOut);
                    auto easing = animation::getEasingFunction(easingType, easingMode);
                    for (auto& window : m_windows) {
                        m_actions.push_back(window.animateTo(window.getPosition(), duration, easing));
                    }
                }
                m_lastDisplaySize = ImGui::GetIO().DisplaySize;
                m_lastGlobalScale = ThemeManager::get()->getGlobalScale();
                m_hasLayoutMetrics = m_lastDisplaySize.x > 0.f && m_lastDisplaySize.y > 0.f;
                return;
            default:
                break;
        }

        // Run move actions
        auto const displaySize = ImGui::GetIO().DisplaySize;
        auto const globalScale = ThemeManager::get()->getGlobalScale();
        if (displaySize.x > 0.f && displaySize.y > 0.f) {
            if (m_hasLayoutMetrics &&
                (std::abs(displaySize.x - m_lastDisplaySize.x) > 1.f ||
                 std::abs(displaySize.y - m_lastDisplaySize.y) > 1.f ||
                 std::abs(globalScale - m_lastGlobalScale) > 0.01f)) {
                if (std::abs(globalScale - m_lastGlobalScale) > 0.01f && m_lastGlobalScale > 0.f) {
                    auto const scaleRatio = globalScale / m_lastGlobalScale;
                    for (auto& window : m_windows) {
                        if (!window.isOpen()) window.scaleRememberedSize(scaleRatio);
                    }
                }
                m_validateLayoutAfterMetricChange = true;
            }
            m_lastDisplaySize = displaySize;
            m_lastGlobalScale = globalScale;
            m_hasLayoutMetrics = true;
        }
        bool hadActions = !m_actions.empty();
        auto deltaTime = ImGui::GetIO().DeltaTime;
        for (auto const& action : m_actions)
            action->update(deltaTime);

        // Remove finished actions
        std::erase_if(m_actions, [](auto& action) {
            return action->isFinished();
        });

        if (!shouldRender()) return;

        // Render windows
        for (auto& window : m_windows) {
            window.draw(hadActions);
        }

        // Arrange panels once for a fresh layout. Re-stacking every frame makes
        // manually dragged windows snap back as soon as the mouse is released.
        auto isDragging = config::getTemp<"draggingWindow">(false);
        if (m_needsInitialStack && m_actions.empty() && !isDragging) {
            // Fallback for a display size that was unavailable during the
            // hidden measurement pass. Still share the button's exact path.
            if (resetWindowPositions()) {
                // resetWindowPositions persists the current version marker.
            }
        }

        // A resolution, DPI, or UI Scale change can make previously valid
        // positions overlap after ImGui recomputes each panel's size. Keep the
        // user's arrangement when it still fits; re-run the shared Auto Sort
        // algorithm only if the changed dimensions make it invalid.
        if (m_validateLayoutAfterMetricChange && m_actions.empty() && !isDragging) {
            auto const screen = ImGui::GetIO().DisplaySize;
            bool invalid = false;
            for (size_t i = 0; i < m_windows.size() && !invalid; ++i) {
                auto const& a = m_windows[i];
                auto const& ap = a.getPosition();
                auto const& as = a.getSize();
                if (ap.x < 0.f || ap.y < 0.f || ap.x + as.x > screen.x || ap.y + as.y > screen.y) {
                    invalid = true;
                    break;
                }
                for (size_t j = i + 1; j < m_windows.size(); ++j) {
                    auto const& b = m_windows[j];
                    auto const& bp = b.getPosition();
                    auto const& bs = b.getSize();
                    if (std::min(ap.x + as.x, bp.x + bs.x) - std::max(ap.x, bp.x) > 12.f &&
                        std::min(ap.y + as.y, bp.y + bs.y) - std::max(ap.y, bp.y) > 12.f) {
                        invalid = true;
                        break;
                    }
                }
            }
            if (invalid) resetWindowPositions();
            m_validateLayoutAfterMetricChange = false;
        }

        // Persist a completed move immediately, not only when the menu closes.
        if (m_wasDraggingWindow && !isDragging) {
            std::vector<matjson::Value> windowStates;
            windowStates.reserve(m_windows.size());
            for (auto& window : m_windows) windowStates.push_back(window);
            config::set("windows", std::move(windowStates));
            config::save();
        }
        m_wasDraggingWindow = isDragging;

        // Reset dragging state
        config::setTemp("draggingWindow", false);

        if (m_actions.empty()) {
            m_canForceKeyboardFocus = false;
        }
    }

    void TabbedLayout::toggle(bool state) {
        m_canForceKeyboardFocus = state;

        if (!state && m_preloadStep >= 2) {
            // Save window states
            std::vector<matjson::Value> windowStates;
            for (auto& window : m_windows) {
                windowStates.push_back(window);
            }
            config::set("windows", windowStates);
        }

        // Cancel any in-flight open/close animations so rapid toggling doesn't
        // leave competing MoveActions mutating m_drawPosition simultaneously.
        m_actions.clear();

        if (config::get<bool>("menu.animateWindows", true)) {
            double duration = config::get("menu.animationDuration", 0.3);
            auto easingType = config::get("menu.animationEasingType", animation::Easing::Quadratic);
            auto easingMode = config::get("menu.animationEasingMode", animation::EasingMode::EaseInOut);
            auto easing = animation::getEasingFunction(easingType, easingMode);

            for (auto& window : m_windows) {
                auto target = state ? window.getPosition() : randomWindowPosition(window);
                m_actions.push_back(window.animateTo(target, duration, easing));
            }
        } else {
            for (auto& window : m_windows) {
                window.setDrawPosition(window.getPosition());
                window.restorePositionOnNextDraw();
            }
        }
    }

    void TabbedLayout::restoreWindowPositions() {
        for (auto& window : m_windows)
            window.restorePositionOnNextDraw();
    }

    /// @brief Calculate a random window position outside the screen.
    ImVec2 TabbedLayout::randomWindowPosition(Window const& window) {
        // Calculate target position randomly to be outside the screen
        auto screenSize = ImGui::GetIO().DisplaySize;
        auto windowSize = window.getSize();
        ImVec2 target;

        // Pick a random side of the screen
        switch (utils::random(3)) {
            case 0:
                target = ImVec2(utils::random(screenSize.x - windowSize.x), -windowSize.y);
                break;
            case 1:
                target = ImVec2(utils::random(screenSize.x - windowSize.x), screenSize.y);
                break;
            case 2:
                target = ImVec2(-windowSize.x, utils::random(screenSize.y - windowSize.y));
                break;
            default:
                target = ImVec2(screenSize.x, utils::random(screenSize.y - windowSize.y));
                break;
        }

        return target;
    }

    /// @brief Auto-stacks windows on screen.
    std::vector<std::pair<Window*, ImVec2>> TabbedLayout::getStackedPositions() {
        auto firstColumnLock = config::get<"menu.lockFirstColumn", bool>(false);
        constexpr std::array<std::string_view, 2> BuiltInWindows = {"Interface", "Keybinds"};

        auto tm = ThemeManager::get();
        auto const scale = tm->getGlobalScale();
        auto margin = tm->getWindowMargin() * scale;
        ImVec2 screenSize = ImGui::GetIO().DisplaySize;

        float windowWidth = Window::MAX_SIZE.x * scale;
        auto columns = std::max(1, static_cast<int>((screenSize.x - margin) / (windowWidth + margin)));
        float builtInColumnHeight = margin;
        for (auto title : BuiltInWindows) {
            auto it = std::ranges::find_if(m_windows, [&title](Window const& window) {
                return window.getTitle() == title;
            });
            if (it != m_windows.end()) builtInColumnHeight += it->getSize().y + margin;
        }
        // Lock Interface and Keybinds only when both expanded windows fit.
        // Otherwise they would push the lower one past the screen at large UI
        // scales and leave it unreachable after Auto Sort/first launch.
        bool const lockBuiltInColumn = firstColumnLock && columns > 1 &&
            builtInColumnHeight <= screenSize.y;

        float freeSpace = margin;
        if (config::get<"menu.horizontallyCenter", bool>(true)) {
            freeSpace += (screenSize.x - margin - (columns * (windowWidth + margin))) * 0.5f;
        }

        std::vector<std::pair<Window*, ImVec2>> positions;
        positions.reserve(m_windows.size());

        // Built-ins go into first column
        float x = freeSpace;
        float y = margin;
        if (lockBuiltInColumn) {
            for (auto title : BuiltInWindows) {
                auto it = std::ranges::find_if(m_windows, [&title](Window const& window) {
                    return window.getTitle() == title;
                });

                if (it != m_windows.end()) {
                    positions.emplace_back(&(*it), ImVec2(x, y));
                    y += it->getSize().y + margin;
                }
            }
        }

        // Rest are stacked to take as little space as possible
        auto columnCount = std::max(1, columns - (lockBuiltInColumn ? 1 : 0));
        std::vector<float> heights(columnCount, margin);
        for (auto& window : m_windows) {
            // Skip built-in windows when they are locked to the first column
            if (lockBuiltInColumn && std::ranges::find(BuiltInWindows, window.getTitle()) != BuiltInWindows.end())
                continue;

            // Find the column with the smallest height
            auto min = std::ranges::min_element(heights);
            auto index = std::distance(heights.begin(), min);

            // Set the position
            auto windowColumn = lockBuiltInColumn ? index + 1 : index;
            positions.emplace_back(&window, ImVec2(static_cast<float>(windowColumn) * (windowWidth + margin) + freeSpace, *min));
            auto const shortcutsNudge = window.getTitle() == "tab.shortcuts"
                ? std::min(8.f * scale, margin * 0.5f) : 0.f;
            *min += window.getSize().y + margin + shortcutsNudge;

            // Update the height
            heights[index] = *min;
        }

        // The Shortcuts window has a compact height and is commonly assigned
        // to a lower-height column. Nudge its default slot onto the same visual
        // rhythm as the neighboring windows; this runs for both first-launch
        // stacking and the user's Auto Sort Tabs action.
        auto shortcuts = std::ranges::find_if(positions, [](auto const& entry) {
            return entry.first->getTitle() == "tab.shortcuts";
        });
        if (shortcuts != positions.end()) {
            auto const alignmentNudge = std::min(8.f * scale, margin * 0.5f);
            shortcuts->second.x = std::max(margin, shortcuts->second.x - alignmentNudge);
            shortcuts->second.y += alignmentNudge;
        }

        return positions;
    }

    void TabbedLayout::stackWindows() {
        double duration = config::get<"menu.animationDuration", double>(0.3);
        auto easingType = config::get<"menu.animationEasingType", animation::Easing>(animation::Easing::Quadratic);
        auto easingMode = config::get<"menu.animationEasingMode", animation::EasingMode>(animation::EasingMode::EaseInOut);
        auto easing = animation::getEasingFunction(easingType, easingMode);

        for (auto& [window, target] : getStackedPositions()) {
            // Check if the window is already in the correct position
            if (window->getPosition().x == target.x && window->getPosition().y == target.y)
                continue;

            m_actions.push_back(window->animateTo(target, duration, easing, true));
        }
    }

    bool TabbedLayout::resetWindowPositions() {
        auto const screenSize = ImGui::GetIO().DisplaySize;
        if (screenSize.x <= 0.f || screenSize.y <= 0.f || m_windows.empty()) return false;

        m_actions.clear();
        for (auto& [window, target] : getStackedPositions()) {
            window->setPosition(target);
            window->setDrawPosition(target);
            window->restorePositionOnNextDraw();
        }

        std::vector<matjson::Value> windowStates;
        windowStates.reserve(m_windows.size());
        for (auto& window : m_windows) windowStates.push_back(window);
        config::set("windows", std::move(windowStates));
        config::set("menu.lastAutoSortedVersion", geode::Mod::get()->getVersion().toVString());
        config::set("menu.lastAutoSortedLayoutRevision", "rawtrampis-v1-layout-2");
        config::save();
        m_needsInitialStack = false;
        return true;
    }
}
