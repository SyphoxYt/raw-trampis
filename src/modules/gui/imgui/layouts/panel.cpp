#include "panel.hpp"
#include <algorithm>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/base-component.hpp>
#include <modules/gui/imgui/imgui.hpp>
#include <modules/gui/theming/manager.hpp>
#include <modules/i18n/translations.hpp>

namespace eclipse::gui::imgui {

    void PanelLayout::init() {
        m_tabs.clear();

        auto& tabs = Engine::get().getTabs();
        m_tabs.reserve(tabs.size());
        for (auto& tab : tabs) {
            m_tabs.emplace_back(tab.getTitle(), [tab = &tab] {
                for (auto& component : tab->getComponents()) {
                    if (component->getFlags() & ComponentFlags::DisablePanel) continue;
                    ImGuiRenderer::get()->visitComponent(component.get());
                }
            });
        }
    }

    void PanelLayout::recalculateSize() {
        auto screenSize = ImGui::GetIO().DisplaySize;
        if (screenSize.x <= 0.f || screenSize.y <= 0.f) return;

        auto const scale = ThemeManager::get()->getGlobalScale();
        // Keep the 1280x720 layout dimensions in sync with the global scale's
        // 1920x1080 reference and the user-selected interface scale.
        auto const layoutScale = scale * 1.5f;
        auto const scaledSize = ImVec2(
            std::min(800.f * layoutScale, screenSize.x * 0.94f),
            std::min(600.f * layoutScale, screenSize.y * 0.94f)
        );
        ImGui::SetWindowSize(scaledSize);
        ImGui::SetWindowPos(ImVec2(screenSize.x / 2 - scaledSize.x / 2, screenSize.y / 2 - scaledSize.y / 2));
    }

    void PanelLayout::draw() {
        if (!Engine::get().isToggled()) return;

        auto tm = ThemeManager::get();
        auto scale = tm->getGlobalScale();
        ImGuiStyle* style = &ImGui::GetStyle();
        style->WindowRounding = 15.f * scale;

        // window beginning

        ImGui::Begin(" ", nullptr,
                     ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove);
        recalculateSize();

        ImGui::Columns(2);
        ImGui::SetColumnOffset(1, 183 * scale);

        style->Colors[ImGuiCol_WindowShadow] = ImVec4(0.f, 0.f, 0.f, 1.f);
        style->WindowShadowSize = 50.f;

        // Logo (not really)

        ImGui::BeginGroup(); {
            ImGui::BeginChild("Logo", ImVec2(188 * scale, 50 * scale));
            ImGui::SameLine();

            ImGui::SetCursorPosY(11 * scale);
            ImGui::TextUnformatted("RawTrampis Pro");

            ImGui::EndChild();

            if (ImGui::IsItemClicked(true)) {}

            ImGui::EndGroup();
        }

        ImGui::Spacing();

        // tab buttons

        ImGui::PushStyleColor(ImGuiCol_ChildBg, {0,0,0,0});
        ImGui::BeginChild("tabs");
        ImGui::PopStyleColor();

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10 * scale);

        auto& currentTabs = Engine::get().getTabs();

        for (int i = 0; i < currentTabs.size(); i++) {
            std::string it = i18n::get_(currentTabs[i].getTitle());
            ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.5, 0.5));
            ImGui::PushStyleColor(ImGuiCol_Button, m_selectedTab == i ? style->Colors[ImGuiCol_Button] : ImVec4(0, 0, 0, 0));
            ImGui::PushStyleColor(ImGuiCol_Text, currentTabs[i].isSearchedFor() ? static_cast<ImVec4>(tm->getSearchedColor()) : style->Colors[ImGuiCol_Text]);
            if (ImGui::Button(it.c_str(), ImVec2(160 * scale, 40 * scale))) {
                m_selectedTab = i;
            }
            ImGui::PopStyleColor(2);
            ImGui::PopStyleVar();
        }

        ImGui::PopStyleVar();

        ImGui::EndChild();

        // user thing

        ImGui::Dummy(ImVec2(0.0f, ImGui::GetContentRegionAvail().y - 80 * scale - style->ItemSpacing.y));
        ImGui::BeginChild("User", ImVec2(188 * scale, 80 * scale));

        ImGui::EndChild();

        // right column

        ImGui::NextColumn();
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
        ImGui::BeginChild("modules-wrapper", ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y), false);
        ImGui::PopStyleColor();

        if (!m_tabs.empty()) {
            if (m_selectedTab >= static_cast<int>(m_tabs.size())) m_selectedTab = 0;
            m_tabs[m_selectedTab].draw();
        }

        ImGui::EndChild();

        ImGui::End();
    }

    void PanelLayout::toggle(bool state) {

    }
}

