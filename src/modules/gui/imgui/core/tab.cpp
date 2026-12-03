#include "tab.hpp"
#include <algorithm>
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
        ImGui::BeginChild((m_title + "-tab").c_str(), ImVec2(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y), false,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PopStyleVar();

        // Keep the scrollbar hidden while routing wheel input directly to
        // this tab. The Cocos bridge's fractional wheel deltas can otherwise
        // get swallowed by an overlapping floating window or barely move a
        // long Level list.
        auto& io = ImGui::GetIO();
        if (io.MouseWheel != 0.f && ImGui::IsWindowHovered()) {
            float const wheelPixels = std::clamp(io.MouseWheel * 600.f, -600.f, 600.f);
            ImGui::SetScrollY(ImGui::GetScrollY() - wheelPixels);
        }

        m_drawCallback();

        ImGui::EndChild();
    }

    bool Tab::isOpen() const { return m_isOpen; }

    void Tab::setOpen(bool open) { m_isOpen = open; }

    std::string const& Tab::getTitle() const { return m_title; }

    void Tab::setTitle(std::string title) { m_title = std::move(title); }
}
