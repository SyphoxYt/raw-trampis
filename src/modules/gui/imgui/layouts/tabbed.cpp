#include "tabbed.hpp"
#include <utils.hpp>
#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/base-component.hpp>
#include <modules/gui/imgui/imgui.hpp>
#include <modules/gui/theming/manager.hpp>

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
            // Versioned one-time layout migration: first launch after this
            // update uses the exact same placement algorithm as Auto Sort,
            // even when an older release left apparently-valid positions.
            // Use a fresh migration key so installs that already ran the
            // original v6.1.8 layout migration get the corrected Auto Sort
            // behavior once as well.
            m_needsInitialStack = !config::get<bool>("menu.initialAutoSort.v618-fix1", false);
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
                        bool const completedInitialSort = m_needsInitialStack;
                        // Call the exact same operation as the Auto Sort Tabs
                        // button so first launch cannot drift from its layout.
                        resetWindowPositions();
                        if (completedInitialSort) {
                            config::set("menu.initialAutoSort.v618-fix1", true);
                            config::save();
                        }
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
                return;
            default:
                break;
        }

        // Run move actions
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
            resetWindowPositions();
            config::set("menu.initialAutoSort.v618-fix1", true);
            config::save();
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

        float windowWidth = Window::MIN_SIZE.x * scale;
        auto columns = std::max(1, static_cast<int>((screenSize.x - margin) / (windowWidth + margin)));
        bool const lockBuiltInColumn = firstColumnLock && columns > 1;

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
            *min += window.getSize().y + margin;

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
            auto const alignmentNudge = 8.f * scale;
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

    void TabbedLayout::resetWindowPositions() {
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
        config::save();
        m_needsInitialStack = false;
    }
}
