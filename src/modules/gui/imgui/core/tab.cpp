#include "tab.hpp"
#include <modules/config/config.hpp>

namespace eclipse::gui::imgui {

    Tab::Tab(std::string title, Function<void()>&& onDraw) {
        m_title = std::move(title);
        m_drawCallback = std::move(onDraw);
        m_isOpen = false;
    }

    void Tab::draw() {
        ImGui::Columns(1, nullptr, false);

        ImGui::PushStyleVar(7, 15.f);
        // Let ImGui route wheel input to the child under the pointer. The old
        // manual routing combined NoScrollWithMouse with a parent-window hover
        // check, which dropped wheel events when a tab was clipped, paused, or
        // overlapped by another menu window. Keep the scrollbar hidden while
        // retaining ImGui's native wheel scrolling.
        ImGui::BeginChild((m_title + "-tab").c_str(), ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y), false,
                          ImGuiWindowFlags_NoScrollbar);
        ImGui::PopStyleVar();

        m_drawCallback();

        ImGui::EndChild();
    }

    bool Tab::isOpen() const { return m_isOpen; }

    void Tab::setOpen(bool open) { m_isOpen = open; }

    std::string const& Tab::getTitle() const { return m_title; }

    void Tab::setTitle(std::string title) { m_title = std::move(title); }
}
