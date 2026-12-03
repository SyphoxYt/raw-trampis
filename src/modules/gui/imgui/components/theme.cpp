#include "theme.hpp"

#include <imgui-cocos.hpp>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>
#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/theming/manager.hpp>
#include <modules/i18n/translations.hpp>
#include <modules/labels/setting.hpp>
#include <modules/labels/variables.hpp>
#include <unordered_map>

#include <modules/gui/components/button.hpp>
#include <modules/gui/components/color.hpp>
#include <modules/gui/components/combo.hpp>
#include <modules/gui/components/filesystem-combo.hpp>
#include <modules/gui/components/float-toggle.hpp>
#include <modules/gui/components/input-float.hpp>
#include <modules/gui/components/input-int.hpp>
#include <modules/gui/components/input-text.hpp>
#include <modules/gui/components/int-toggle.hpp>
#include <modules/gui/components/keybind.hpp>
#include <modules/gui/components/label-settings.hpp>
#include <modules/gui/components/label.hpp>
#include <modules/gui/components/radio.hpp>
#include <modules/gui/components/slider.hpp>
#include <modules/gui/components/toggle.hpp>

std::pair<std::optional<std::string>, float> truncateString(std::string_view str, float availWidth, bool canDelete = false) {
    auto labelMaxWidth = availWidth * (canDelete ? 0.5f : 0.6f);
    auto labelSize = ImGui::CalcTextSize(str.data());

    if (labelSize.x > labelMaxWidth) {
        auto labelEnd = 0;

        while (labelEnd != str.size()) {
            auto labelStr = fmt::format("{}...", str.substr(0, labelEnd));
            auto newSize = ImGui::CalcTextSize(labelStr.c_str());

            if (newSize.x > labelMaxWidth - 20)
                break;

            labelEnd++;
        }

        return {
            fmt::format("{}...", str.substr(0, labelEnd)),
            labelMaxWidth
        };
    }

    return { std::nullopt, labelMaxWidth };
}

namespace eclipse::gui::imgui {

    namespace {
        struct SettingsPopupPosition {
            ImVec2 ownerPosition{};
            ImVec2 popupPosition{};
            bool active = false;
        };

        std::unordered_map<ImGuiID, SettingsPopupPosition> s_settingsPopupPositions;
    }

    bool beginAnimatedSettingsPopup(std::string const& popupName) {
        auto* renderer = ImGuiRenderer::get();
        auto const id = ImGui::GetID(popupName.c_str());
        auto const ownerPosition = ImGui::GetWindowPos();
        auto& state = s_settingsPopupPositions[id];
        auto isOpen = ImGui::IsPopupOpen(popupName.c_str());

        if (renderer && renderer->isClosing() && isOpen && state.active) {
            auto const delta = ImVec2(ownerPosition.x - state.ownerPosition.x,
                                      ownerPosition.y - state.ownerPosition.y);
            ImGui::SetNextWindowPos(ImVec2(state.popupPosition.x + delta.x,
                                           state.popupPosition.y + delta.y), ImGuiCond_Always);
        }

        auto begun = ImGui::BeginPopup(popupName.c_str());
        if (begun) {
            state.ownerPosition = ownerPosition;
            state.popupPosition = ImGui::GetWindowPos();
            state.active = true;
        } else if (!ImGui::IsPopupOpen(popupName.c_str())) {
            s_settingsPopupPositions.erase(id);
        }
        return begun;
    }

    void resetAnimatedSettingsPopups() {
        s_settingsPopupPositions.clear();
    }

    static std::string s_pendingKeybindCapture;

    static float acceleratedDragSpeed(float baseSpeed) {
        auto const& io = ImGui::GetIO();
        if (!ImGui::IsMouseDragging(ImGuiMouseButton_Left) || io.DeltaTime <= 0.f) return baseSpeed;
        // Scale per-pixel drag speed with cursor velocity so a quick sweep changes
        // large ranges faster, while slow movement remains precise. Cap at 8x.
        auto pixelsPerSecond = std::abs(io.MouseDelta.x) / io.DeltaTime;
        auto factor = 1.f + std::min(pixelsPerSecond / 1200.f, 7.f);
        return baseSpeed * factor;
    }

    std::vector<std::string> THEME_NAMES = {
        "ImGui", "MegaHack", "MegaOverlay", "Gruvbox", "OpenHack"
    };

    void Theme::visit(Component* component) const {

#define CASE(x) case ComponentType::x: \
    this->visit##x(static_cast<x##Component*>(component)); break

        bool dimForSearch = config::getTemp<bool>("search.active", false) &&
            !(component->getFlags() & ComponentFlags::SearchedFor) &&
            component->getId() != "search";
        if (dimForSearch) ImGui::PushStyleVar(ImGuiStyleVar_Alpha, 0.34f);
        ImGui::PushID(component->getId().c_str());
        switch (component->getType()) {
            default: break;
            CASE(Label); CASE(Toggle);
            CASE(RadioButton); CASE(Combo);
            CASE(Slider); CASE(InputFloat);
            CASE(InputInt); CASE(FloatToggle);
            CASE(InputText); CASE(Color);
            CASE(Button); CASE(Keybind);
            CASE(LabelSettings); CASE(FilesystemCombo);
            CASE(IntToggle);
        }
        ImGui::PopID();
        if (dimForSearch) ImGui::PopStyleVar();

#undef CASE
    }

    void Theme::handleTooltip(std::string const& text) {
        if (text.empty()) return;
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
            ImVec2 pos = ImGui::GetMousePos();

            auto tm = ThemeManager::get();
            auto size = ImGui::CalcTextSize(text.c_str());
            size.x /= tm->getGlobalScale();
            auto screenSize = ImGui::GetIO().DisplaySize;

            constexpr float padding = 10.f;
            pos.x += padding;
            pos.y += padding;

            if (pos.x + size.x > screenSize.x)
                pos.x = screenSize.x - size.x - padding;
            if (pos.y + size.y > screenSize.y)
                pos.y = screenSize.y - size.y - padding;

            ImGui::SetNextWindowPos(pos);
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(tm->getForegroundColor()));
            ImGui::SetTooltip("%s", i18n::get(text).data());
            ImGui::PopStyleColor();
        }
    }

    void Theme::handleKeybindMenu(std::string_view id) {
        auto popupId = fmt::format("##context-menu-{}", id);
        if (
            ImGui::IsItemClicked(1) ||
            (ImGui::IsItemClicked(0) && (keybinds::getCurrentModifiers() & geode::KeyboardModifier::Shift))
        ) {
            ImGui::OpenPopup(popupId.c_str());
        }

        if (ImGui::BeginPopup(popupId.c_str())) {
            auto keybinds = keybinds::Manager::get();
            auto keybind = keybinds->getKeybind(id);

            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 1, 1, 1));

            if (keybind.has_value()) {
                auto& keybindRef = keybind->get();
                auto settingKey = fmt::format("keybind.{}.key", id);
                auto current = keybinds::keyToString(config::get<keybinds::KeybindProps>(settingKey, keybinds::Keys::None));
                if (keybindRef.isInitialized()) {
                    auto currentLabel = fmt::format("Current: {}", current);
                    ImGui::MenuItem(currentLabel.c_str(), nullptr, false, false);
                    if (ImGui::MenuItem("Change Keybind...")) {
                        s_pendingKeybindCapture = settingKey;
                        auto emptyKey = keybinds::KeybindProps(keybinds::Keys::None);
                        config::set<keybinds::KeybindProps>(settingKey, emptyKey);
                        keybindRef.setKey(emptyKey);
                    }
                    if (ImGui::MenuItem(i18n::get("keybinds.remove").data())) {
                        keybinds->setKeybindState(id, false);
                    }
                } else if (ImGui::MenuItem(i18n::get("keybinds.add").data())) {
                    keybinds->setKeybindState(id, true);
                    s_pendingKeybindCapture = settingKey;
                }
            }
            ImGui::PopStyleColor();

            ImGui::EndPopup();
        }
    }

    void Theme::init() const {
        auto& style = ImGui::GetStyle();
        style.WindowMenuButtonPosition = ImGuiDir_Left;
        style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    }

    void Theme::update() const {
        auto tm = ThemeManager::get();
        auto &style = ImGui::GetStyle();

        ImGui::GetIO().FontGlobalScale = tm->getGlobalScale() * INV_DEFAULT_SCALE;

        style = ImGuiStyle();
        ImGui::StyleColorsDark(&style);

        style.WindowMenuButtonPosition = ImGuiDir_Left;
        style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
        style.DisplaySafeAreaPadding = ImVec2(0, 0);

        // Sizes
        style.WindowPadding = ImVec2(tm->getWindowPadding(), tm->getWindowPadding());
        style.WindowRounding = tm->getWindowRounding();
        style.FramePadding = ImVec2(tm->getFramePadding(), tm->getFramePadding());
        style.FrameRounding = tm->getFrameRounding();
        style.PopupRounding = tm->getFrameRounding();
        style.ItemSpacing = ImVec2(tm->getHorizontalSpacing(), tm->getVerticalSpacing());
        style.ItemInnerSpacing = ImVec2(tm->getHorizontalInnerSpacing(), tm->getVerticalInnerSpacing());
        style.IndentSpacing = tm->getIndentSpacing();
        style.ScrollbarSize = 15.0f;
        style.ScrollbarRounding = 9.0f;
        style.GrabMinSize = 5.0f;
        style.GrabRounding = 3.0f;
        style.WindowBorderSize = tm->getBorderSize();
        style.WindowMinSize = ImVec2(32, 32);
        style.DisplayWindowPadding = ImVec2(0, 0);
        style.ScaleAllSizes(tm->getGlobalScale());
        // ImGui's ScaleAllSizes truncates sub-pixel values. At common DPI
        // scales this turns SeparatorSize into zero, and opening Label
        // Settings then asserts on its first Separator().
        style.SeparatorSize = std::max(1.f, style.SeparatorSize);
        style.SeparatorTextBorderSize = std::max(1.f, style.SeparatorTextBorderSize);

        // Base colors
        auto& colors = style.Colors;
        colors[ImGuiCol_WindowBg] = tm->getBackgroundColor();
        colors[ImGuiCol_PopupBg] = tm->getBackgroundColor();
        colors[ImGuiCol_Button] = tm->getButtonBackgroundColor();
        colors[ImGuiCol_ButtonHovered] = tm->getButtonHoveredBackground();
        colors[ImGuiCol_ButtonActive] = tm->getButtonHoveredBackground();
        colors[ImGuiCol_Border] = tm->getBorderColor();
        colors[ImGuiCol_Text] = tm->getForegroundColor();
        colors[ImGuiCol_TitleBg] = tm->getTitleBackgroundColor();
        colors[ImGuiCol_TitleBgActive] = tm->getTitleBackgroundColor();
        colors[ImGuiCol_TitleBgCollapsed] = tm->getTitleBackgroundColor();
        colors[ImGuiCol_CheckMark] = tm->getCheckboxCheckmarkColor();
        colors[ImGuiCol_FrameBg] = tm->getFrameBackground();
        colors[ImGuiCol_FrameBgHovered] = tm->getFrameBackground();
        colors[ImGuiCol_FrameBgActive] = tm->getFrameBackground();
    }

    bool Theme::beginWindow(std::string const& title) const {
        ImGuiWindowFlags flags = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar;
        auto tm = ThemeManager::get();
        ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(tm->getTitleForegroundColor()));
        ImGui::PushFont(ImGuiRenderer::get()->getFontManager().getFont().get());
        bool open = ImGui::Begin(i18n::get(title).data(), nullptr, flags);
        ImGui::PopStyleColor();

        return open;
    }

    void Theme::endWindow() const {
        ImGui::PopFont();
        ImGui::End();
    }

    void Theme::visitLabel(LabelComponent* label) const {
        if (label->getTitle().empty()) return; // skip empty labels
        if (label->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));
        else
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getForegroundColor()));
        ImGui::TextWrapped("%s", i18n::get(label->getTitle()).data());
        ImGui::PopStyleColor();
    }

    void Theme::visitToggle(ToggleComponent* toggle) const {
        bool toggled = false;
        bool value = toggle->getValue();
        auto title = i18n::get_(toggle->getTitle());

        if (auto options = toggle->getOptions()) {
            toggled = this->checkboxWithSettings(title, value, toggle->getFlags() & ComponentFlags::SearchedFor, [this, options] {
                for (auto& comp : options->getComponents())
                    this->visit(comp.get());
            }, [toggle] {
                handleTooltip(toggle->getDescription());
                if (toggle->hasKeybind())
                    handleKeybindMenu(toggle->getId());
            });
        } else {
            toggled = this->checkbox(title, value, toggle->getFlags() & ComponentFlags::SearchedFor, [toggle] {
                handleTooltip(toggle->getDescription());
                if (toggle->hasKeybind())
                    handleKeybindMenu(toggle->getId());
            });
        }

        if (toggled) {
            toggle->setValue(value);
            toggle->triggerCallback(value);
        }
    }

    void Theme::visitRadioButton(RadioButtonComponent* radio) const {
        int value = radio->getValue();

        if (radio->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        ImGui::PushStyleColor(ImGuiCol_CheckMark, static_cast<ImVec4>(ThemeManager::get()->getCheckboxCheckmarkColor()));
        if (ImGui::RadioButton(i18n::get(radio->getTitle()).data(), &value, radio->getChoice())) {
            radio->setValue(value);
            radio->triggerCallback(value);
        }
        ImGui::PopStyleColor();

        if (radio->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();

        handleTooltip(radio->getDescription());
        if (radio->hasKeybind())
            handleKeybindMenu(fmt::format("{}-{}", radio->getId(), radio->getChoice()));
    }

    void Theme::visitCombo(ComboComponent* combo) const {
        auto& items = combo->getItems();
        int value = combo->getValue();
        auto title = i18n::get(combo->getTitle());

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * (title.empty() ? .9f : .5f));
        if (value >= items.size()) value = std::clamp(value, 0, static_cast<int>(items.size() - 1));
        auto preview = value < items.size() ? items[value] : "";
        bool themePicker = combo->getId() == "themeIndex";
        auto uiScale = ThemeManager::get()->getGlobalScale();
        if (themePicker) {
            // Theme rows are deliberately scaled with the selected interface
            // scale; fixed pixel constraints made the popup tiny on HiDPI.
            ImGui::SetNextWindowSizeConstraints(
                ImVec2(250.f * uiScale, 180.f * uiScale), ImVec2(380.f * uiScale, 440.f * uiScale)
            );
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.f * uiScale, 7.f * uiScale));
        }
        auto comboFlags = themePicker ? ImGuiComboFlags_HeightLarge : ImGuiComboFlags_None;
        if (ImGui::BeginCombo(fmt::format("##{}", title).c_str(), preview.c_str(), comboFlags)) {
            static const std::vector<ThemeMeta> themePreviews = ThemeManager::listAvailableThemes();
            for (int n = 0; n < items.size(); n++) {
                bool const is_selected = (value == n);
                bool clicked = false;
                if (themePicker) {
                    auto rowStart = ImGui::GetCursorScreenPos();
                    auto rowHeight = ImGui::GetTextLineHeight() + 12.f * uiScale;
                    auto rowWidth = ImGui::GetContentRegionAvail().x;
                    clicked = ImGui::Selectable(fmt::format("##theme-row-{}", n).c_str(), is_selected, 0, ImVec2(rowWidth, rowHeight));
                    auto* draw = ImGui::GetWindowDrawList();
                    auto main = n < static_cast<int>(themePreviews.size()) ? static_cast<ImU32>(themePreviews[n].mainColor) : IM_COL32(17, 27, 48, 255);
                    auto accent = n < static_cast<int>(themePreviews.size()) ? static_cast<ImU32>(themePreviews[n].accentColor) : IM_COL32(70, 170, 255, 255);
                    auto scale = uiScale;
                    auto swatchSize = 14.f * scale;
                    auto swatchGap = 4.f * scale;
                    auto right = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x - 8.f * scale;
                    auto swatchY = rowStart.y + (rowHeight - swatchSize) * 0.5f;
                    auto first = ImVec2(right - swatchSize * 2.f - swatchGap, swatchY);
                    auto second = ImVec2(right - swatchSize, swatchY);
                    auto frame = IM_COL32(255, 255, 255, 190);
                    draw->AddRectFilled(first, ImVec2(first.x + swatchSize, first.y + swatchSize), main, 3.f * scale);
                    draw->AddRectFilled(second, ImVec2(second.x + swatchSize, second.y + swatchSize), accent, 3.f * scale);
                    draw->AddRect(first, ImVec2(first.x + swatchSize, first.y + swatchSize), frame, 3.f * scale);
                    draw->AddRect(second, ImVec2(second.x + swatchSize, second.y + swatchSize), frame, 3.f * scale);
                    auto textY = rowStart.y + (rowHeight - ImGui::GetTextLineHeight()) * 0.5f;
                    draw->AddText(ImVec2(rowStart.x + 8.f * scale, textY), ImGui::GetColorU32(ImGuiCol_Text), items[n].c_str());
                } else {
                    clicked = ImGui::Selectable(items[n].c_str(), is_selected);
                }
                if (clicked) {
                    combo->setValue(n);
                    combo->triggerCallback(n);
                }

                if (is_selected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        if (themePicker) ImGui::PopStyleVar();
        ImGui::PopItemWidth();

        ImGui::SetNextItemWidth(5.f);
        ImGui::SameLine();

        if (combo->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        ImGui::TextWrapped("%s", title.data());

        if (combo->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();

        handleTooltip(combo->getDescription());
    }

    void Theme::visitFilesystemCombo(FilesystemComboComponent* combo) const {
        auto& items = combo->getItems();
        std::filesystem::path value = combo->getValue();
        auto title = i18n::get(combo->getTitle());

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * (title.empty() ? .9f : .5f));
        if (ImGui::BeginCombo(fmt::format("##{}", title).c_str(), value.empty() ? "None" : geode::utils::string::pathToString(value.filename().stem()).c_str())) {
            ImGui::InputText("##search", combo->getSearchBuffer());
            for (int n = 0; n < items.size(); n++) {
                std::string option = geode::utils::string::pathToString(items[n].filename().stem());
                if(geode::utils::string::toLower(option).find(geode::utils::string::toLower(*combo->getSearchBuffer())) != std::string::npos) {
                    bool const is_selected = (value == items[n]);
                    if (ImGui::Selectable(option.c_str(), is_selected)) {
                        combo->setValue(n);
                        combo->triggerCallback(n);
                    }

                    if (is_selected) ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
        ImGui::PopItemWidth();

        ImGui::SetNextItemWidth(5.f);
        ImGui::SameLine();

        if (combo->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        ImGui::TextWrapped("%s", title.data());

        if (combo->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();
    }

    void Theme::visitSlider(SliderComponent* slider) const {
        auto value = slider->getValue();

        if (slider->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.35f);
        if (ImGui::DragFloat(i18n::get(slider->getTitle()).data(), &value, acceleratedDragSpeed(0.01f), slider->getMin(), slider->getMax(), slider->getFormat().c_str(), ImGuiSliderFlags_AlwaysClamp)) {
            slider->setValue(value);
            slider->triggerCallback(value);
        }

        if (slider->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();

        auto description = slider->getDescription();
        handleTooltip(description.empty()
            ? "Drag horizontally; move faster for larger changes. Ctrl-click to type an exact value."
            : description + "\nDrag faster for larger changes; Ctrl-click to type an exact value.");
        ImGui::PopItemWidth();
    }

    void Theme::visitInputFloat(InputFloatComponent* inputFloat) const {
        auto value = inputFloat->getValue();
        auto title = i18n::get(inputFloat->getTitle());

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.35f);
        if (ImGui::DragFloat(fmt::format("##{}", title).c_str(), &value, acceleratedDragSpeed(0.01f),
                inputFloat->getMin(), inputFloat->getMax(), inputFloat->getFormat().c_str(), ImGuiSliderFlags_AlwaysClamp)) {
            value = std::clamp(value, inputFloat->getMin(), inputFloat->getMax());
            inputFloat->setValue(value);
            inputFloat->triggerCallback(value);
        }

        ImGui::SameLine();

        if (inputFloat->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        ImGui::TextWrapped("%s", title.data());

        if (inputFloat->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();

        auto description = inputFloat->getDescription();
        handleTooltip(description.empty()
            ? "Drag horizontally; move faster for larger changes. Ctrl-click to type an exact value."
            : description + "\nDrag faster for larger changes; Ctrl-click to type an exact value.");
        ImGui::PopItemWidth();
    }

    void Theme::visitInputInt(InputIntComponent* inputInt) const {
        auto value = inputInt->getValue();
        auto title = i18n::get(inputInt->getTitle());

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.35f);
        if (ImGui::DragInt(fmt::format("##{}", title).c_str(), &value, acceleratedDragSpeed(1.f),
                inputInt->getMin(), inputInt->getMax(), "%d", ImGuiSliderFlags_AlwaysClamp)) {
            value = std::clamp(value, inputInt->getMin(), inputInt->getMax());
            inputInt->setValue(value);
            inputInt->triggerCallback(value);
        }

        ImGui::SameLine();

        if (inputInt->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        ImGui::TextWrapped("%s", title.data());

        if (inputInt->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();

        auto description = inputInt->getDescription();
        handleTooltip(description.empty()
            ? "Drag horizontally; move faster for larger changes. Ctrl-click to type an exact value."
            : description + "\nDrag faster for larger changes; Ctrl-click to type an exact value.");
        ImGui::PopItemWidth();
    }

    void Theme::visitIntToggle(IntToggleComponent* intToggle) const {
        auto value = intToggle->getValue();
        auto state = intToggle->getState();
        auto title = i18n::get_(intToggle->getTitle());

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.35f);
        if (ImGui::DragInt(fmt::format("##{}", title).c_str(), &value, acceleratedDragSpeed(1.f),
                intToggle->getMin(), intToggle->getMax(), "%d", ImGuiSliderFlags_AlwaysClamp)) {
            value = std::clamp(value, intToggle->getMin(), intToggle->getMax());
            intToggle->setValue(value);
            intToggle->triggerCallback(value);
        }
        ImGui::PopItemWidth();

        ImGui::SameLine(0, 1);

        auto description = intToggle->getDescription();
        handleTooltip(description.empty()
            ? "Drag horizontally; move faster for larger changes. Ctrl-click to type an exact value."
            : description + "\nDrag faster for larger changes; Ctrl-click to type an exact value.");

        if (this->checkbox(title, state, intToggle->getFlags() & ComponentFlags::SearchedFor, [intToggle] {
            handleTooltip(intToggle->getDescription());
            if (intToggle->hasKeybind())
                handleKeybindMenu(intToggle->getId());
        })) {
            intToggle->setState(state);
            intToggle->triggerCallback(value);
        }
    }

    void Theme::visitFloatToggle(FloatToggleComponent* floatToggle) const {
        auto value = floatToggle->getValue();
        auto state = floatToggle->getState();
        auto title = i18n::get_(floatToggle->getTitle());

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.35f);
        if (ImGui::DragFloat(fmt::format("##{}", title).c_str(), &value, acceleratedDragSpeed(0.01f),
                floatToggle->getMin(), floatToggle->getMax(), floatToggle->getFormat().c_str(), ImGuiSliderFlags_AlwaysClamp)) {
            value = std::clamp(value, floatToggle->getMin(), floatToggle->getMax());
            floatToggle->setValue(value);
            floatToggle->triggerCallback(value);
        }
        ImGui::PopItemWidth();

        auto description = floatToggle->getDescription();
        handleTooltip(description.empty()
            ? "Drag horizontally; move faster for larger changes. Ctrl-click to type an exact value."
            : description + "\nDrag faster for larger changes; Ctrl-click to type an exact value.");

        ImGui::SameLine(0, 1);

        auto postDraw = [floatToggle] {
            handleTooltip(floatToggle->getDescription());
            if (floatToggle->hasKeybind())
                handleKeybindMenu(floatToggle->getId());
        };
        bool toggled = false;
        if (auto options = floatToggle->getOptions()) {
            toggled = this->checkboxWithSettings(title, state, floatToggle->getFlags() & ComponentFlags::SearchedFor, [this, options] {
                for (auto& comp : options->getComponents())
                    this->visit(comp.get());
            }, postDraw);
        } else {
            toggled = this->checkbox(title, state, floatToggle->getFlags() & ComponentFlags::SearchedFor, postDraw);
        }
        if (toggled) {
            floatToggle->setState(state);
            floatToggle->triggerCallback(value);
        }
    }

    void Theme::visitInputText(InputTextComponent* inputText) const {
        auto value = inputText->getValue();
        auto title = i18n::get(inputText->getTitle());

        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.5f);
        if (ImGui::InputText(fmt::format("##{}", inputText->getTitle()).c_str(), &value)) {
            inputText->setValue(value);
            inputText->triggerCallback(value);
        }
        ImGui::PopItemWidth();

        if (inputText->getFlags() & ComponentFlags::StartWithKeyboardFocus && ImGuiRenderer::get()->getLayout()->canForceKeyboardFocus())
            ImGui::SetKeyboardFocusHere(-1);

        ImGui::SameLine();

        if (inputText->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        // ImGui::PushTextWrapPos(0.0f);
        ImGui::Text("%s", title.data());
        // ImGui::PopTextWrapPos();

        if (inputText->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();

        handleTooltip(inputText->getDescription());
    }

    void Theme::visitColor(ColorComponent* color) const {
        auto value = color->getValue();
        bool changed = false;
        auto title = i18n::get(color->getTitle());

        if (color->hasOpacity()) {
            changed = ImGui::ColorEdit4(fmt::format("##{}", title).c_str(), value.data(), ImGuiColorEditFlags_NoInputs);
        } else {
            changed = ImGui::ColorEdit3(fmt::format("##{}", title).c_str(), value.data(), ImGuiColorEditFlags_NoInputs);
        }

        ImGui::SameLine();

        if (color->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        ImGui::TextWrapped("%s", title.data());

        if (color->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PopStyleColor();

        if (changed) {
            color->setValue(value);
            color->triggerCallback(value);
        }
        handleTooltip(color->getDescription());
    }

    void Theme::visitButton(ButtonComponent* button) const {
        if (this->button(i18n::get_(button->getTitle()), button->getFlags() & ComponentFlags::SearchedFor)) {
            button->triggerCallback();
        }

        handleTooltip(button->getDescription());
        if (button->hasKeybind())
            handleKeybindMenu(fmt::format("button.{}", button->getId()));
    }

    void Theme::visitKeybind(KeybindComponent* keybind) const {
        static std::string recentlySetId;
        static std::string recentlySetName;
        static double recentlySetAt = 0.0;
        auto title = i18n::get(keybind->getTitle());
        auto canDelete = keybind->canDelete();

        ImGui::PushID(title.c_str());
        ImGui::PushItemWidth(-1);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 2));
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.0f, 0.5f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0));

        if (keybind->getFlags() & ComponentFlags::SearchedFor)
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(ThemeManager::get()->getSearchedColor()));

        auto availWidth = ImGui::GetContentRegionAvail().x;

        // truncate title if it's too long
        auto const& [truncatedLabel, maxWidth] = truncateString(title, availWidth, canDelete);
        if (!truncatedLabel.has_value()) {
            ImGui::Button(title.c_str(), ImVec2(maxWidth, 0));
        } else {
            ImGui::Button(truncatedLabel.value().c_str(), ImVec2(maxWidth, 0));
            handleTooltip(title);
        }

        ImGui::SameLine(0, 2);

        ImGui::PopStyleColor(keybind->getFlags() & ComponentFlags::SearchedFor ? 4 : 3);
        ImGui::PopStyleVar(2);
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.5f, 0.5f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0.25f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.07f, 0.07f, 0.07f, 0.5f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.04f, 0.04f, 0.04f, 0.5f));

        auto key = config::get<keybinds::KeybindProps>(keybind->getId(), keybinds::Keys::None);
        auto keyName = keybinds::keyToString(key);
        bool changed = ImGui::Button(keyName.c_str(), ImVec2(availWidth * 0.38f, 0));
        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar();

        auto popupName = fmt::format("##{}-popup", keybind->getId());
        if (s_pendingKeybindCapture == keybind->getId()) {
            ImGui::OpenPopup(popupName.c_str());
            s_pendingKeybindCapture.clear();
        }
        if (changed) ImGui::OpenPopup(popupName.c_str());

        static std::string activeKeybindId;
        static keybinds::KeybindProps capturedKey;
        static bool hasCaptured = false;
        static bool listenerRegistered = false;

        if (ImGui::BeginPopup(popupName.c_str())) {
            ImGuiCocos::get().setInputMode(ImGuiCocos::InputMode::Blocking);
            ImGui::Text("Current: %s", keyName.c_str());
            ImGui::Separator();
            ImGui::Text("%s", i18n::get("keybinds.press-key").c_str());
            ImGui::Separator();

            ImGui::Text("%s", i18n::get("keybinds.press-esc").c_str());

            if (!listenerRegistered) {
                listenerRegistered = true;
                keybinds::Manager::get()->registerGlobalListener([](keybinds::KeyEvent event) {
                    if (activeKeybindId.empty()) return false;
                    if (event.props.key == keybinds::Keys::MouseLeft) return false; // ignore mouse clicks
                    if (event.props.key == keybinds::Keys::Escape) return true;

                    auto k = event.props.key;
                    bool isModifier = k == keybinds::Keys::LeftShift || k == keybinds::Keys::RightShift ||
                                      k == keybinds::Keys::LeftControl || k == keybinds::Keys::RightControl ||
                                      k == keybinds::Keys::LeftAlt || k == keybinds::Keys::RightAlt ||
                                      k == keybinds::Keys::LeftSuper || k == keybinds::Keys::RightSuper;

                    if (event.down && !isModifier) {
                        capturedKey = event.props;
                        hasCaptured = true;
                    } else if (!event.down && isModifier && !hasCaptured) {
                        capturedKey = event.props;
                        hasCaptured = true;
                    }

                    return true;
                });
            }

            if (activeKeybindId != keybind->getId()) {
                activeKeybindId = keybind->getId();
                capturedKey = {};
                hasCaptured = false;
            }

            if (keybinds::isKeyDown(keybinds::Keys::Escape)) {
                ImGui::CloseCurrentPopup();
                activeKeybindId.clear();
                capturedKey = {};
                hasCaptured = false;
            } else if (hasCaptured && capturedKey.key != keybinds::Keys::None) {
                config::set<keybinds::KeybindProps>(keybind->getId(), capturedKey);
                keybind->triggerCallback(capturedKey);
                recentlySetId = keybind->getId();
                recentlySetName = keybinds::keyToString(capturedKey);
                recentlySetAt = ImGui::GetTime();
                ImGui::CloseCurrentPopup();
                capturedKey = {};
                hasCaptured = false;
                activeKeybindId.clear();
            }

            ImGui::EndPopup();
        } else if (activeKeybindId == keybind->getId()) {
            // Popup was closed externally (e.g., clicking outside); release input capture
            activeKeybindId.clear();
            capturedKey = {};
            hasCaptured = false;
        }

        if (recentlySetId == keybind->getId() && ImGui::GetTime() - recentlySetAt < 2.0) {
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(0.35f, 0.9f, 0.65f, 1.f), "Set: %s", recentlySetName.c_str());
        }

        if (canDelete) {
            ImGui::SameLine(0, 0);
            ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.5f, 0.5f));
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.07f, 0.07f, 0.07f, 0.5f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.04f, 0.04f, 0.04f, 0.5f));
            bool deleteClicked = ImGui::Button("X", ImVec2(availWidth * 0.1f, 0));
            ImGui::PopStyleColor(3);
            ImGui::PopStyleVar();
            if (deleteClicked) {
                config::set<keybinds::KeybindProps>(keybind->getId(), keybinds::Keys::None);
                keybind->triggerCallback(keybinds::Keys::None);
                ImGui::CloseCurrentPopup();
            }
        }

        ImGui::PopItemWidth();
        ImGui::PopID();
    }

    void Theme::visitLabelSettings(LabelSettingsComponent* labelSettings) const {
        auto* settings = labelSettings->getSettings();

        if (this->checkboxWithSettings(settings->name, settings->visible, labelSettings->getFlags() & ComponentFlags::SearchedFor, [this, settings, labelSettings] {
            auto& name = settings->name;
            if (ImGui::InputText(i18n::get("labels.name").data(), &name)) {
                settings->name = name;
                labelSettings->triggerEditCallback();
            }

            // auto& text = settings->text;
            // if (ImGui::InputText(i18n::get("labels.text").data(), &text)) {
            //     settings->text = text;
            //     labelSettings->triggerEditCallback();
            // }

            ImGui::Text("%s", i18n::get("labels.text").data());
            if (ImGui::InputTextMultiline("##code-editor", &settings->text, ImVec2(0, 0), ImGuiInputTextFlags_AllowTabInput)) {
                labelSettings->triggerEditCallback();
            }

            if (ImGui::CollapsingHeader(i18n::get("labels.preview").data())) {
                auto res = rift::format(settings->text, labels::VariableManager::get().getVariables());
                if (res.isOk()) {
                    ImGui::TextWrapped("%s", res.unwrap().c_str());
                } else {
                    ImGui::TextWrapped("%s", res.unwrapErr().prettyPrint().c_str());
                }
            }

            ImGui::Separator();

            int32_t currentFont = labels::getFontIndex(settings->font);
            if (ImGui::Combo(i18n::get("labels.font").data(), &currentFont, labels::fontNames.data(), labels::fontNames.size())) {
                settings->font = labels::fontFiles[currentFont];
                labelSettings->triggerEditCallback();
            }

            auto labelScale = settings->scale;
            if (ImGui::DragFloat(i18n::get("labels.scale").data(), &labelScale, acceleratedDragSpeed(0.01f), 0.f, 10.f, "%.2f", ImGuiSliderFlags_AlwaysClamp)) {
                settings->scale = std::clamp(labelScale, 0.0f, 10.0f);
                labelSettings->triggerEditCallback();
            }

            auto& color = settings->color;
            if (ImGui::ColorEdit3(i18n::get("labels.color").data(), color.data(), ImGuiColorEditFlags_NoInputs)) {
                settings->color = color;
                labelSettings->triggerEditCallback();
            }

            auto opacity = settings->color.a;
            if (ImGui::DragFloat(i18n::get("labels.opacity").data(), &opacity, acceleratedDragSpeed(0.01f), 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp)) {
                settings->color.a = opacity;
                labelSettings->triggerEditCallback();
            }

            auto alignment = settings->alignment;
            if (ImGui::Combo(i18n::get("labels.alignment").data(), reinterpret_cast<int*>(&alignment), labels::alignmentNames.data(), labels::alignmentNames.size())) {
                settings->alignment = alignment;
                labelSettings->triggerEditCallback();
            }

            auto fontAlignment = settings->fontAlignment;
            if (ImGui::Combo(i18n::get("labels.font-alignment").data(), reinterpret_cast<int*>(&fontAlignment), labels::fontAlignmentNames.data(), labels::fontAlignmentNames.size())) {
                settings->fontAlignment = fontAlignment;
                labelSettings->triggerEditCallback();
            }

            auto absolute = settings->absolutePosition;
            if (this->checkbox(i18n::get("labels.absolute").data(), absolute, false)) {
                settings->absolutePosition = absolute;
                labelSettings->triggerEditCallback();
            }

            if (absolute) {
                auto offset = settings->offset;
                if (ImGui::DragFloat2(i18n::get("labels.offset").data(), reinterpret_cast<float*>(&offset), acceleratedDragSpeed(0.01f), -10000.f, 10000.f, "%.2f", ImGuiSliderFlags_AlwaysClamp)) {
                    settings->offset = offset;
                    labelSettings->triggerEditCallback();
                }
            }

            auto& events = settings->events;
            if (ImGui::CollapsingHeader(i18n::get("labels.events").data())) {
                std::vector<int> toDeleteIndices;

                for (auto& event : events) {
                    ImGui::PushID(&event);
                    {
                        bool changed = false;

                        changed |= this->checkbox(i18n::get_("labels.events.enabled"), event.enabled, false);
                        changed |= ImGui::Combo(i18n::get("labels.events.type").data(), reinterpret_cast<int*>(&event.type), labels::eventNames.data(), labels::eventNames.size());

                        if (event.type == labels::LabelEvent::Type::Custom) {
                            changed |= ImGui::InputText(i18n::get("labels.events.condition").data(), &event.condition);
                        }

                        {
                            int currentVisibleState = event.visible.has_value() ? (event.visible.value() ? 1 : 2) : 0;
                            changed |= ImGui::Combo(i18n::get("labels.events.visible").data(), &currentVisibleState, labels::visibleNames.data(), labels::visibleNames.size());
                            if (currentVisibleState == 0) event.visible.reset();
                            else event.visible = currentVisibleState == 1;
                        }

                        {
                            bool hasScale = event.scale.has_value();
                            if (this->checkbox(i18n::get_("labels.events.scale"), hasScale, false)) {
                                if (hasScale) event.scale = 1.0f;
                                else event.scale.reset();
                                changed = true;
                            }
                            if (hasScale) {
                                changed |= ImGui::DragFloat(i18n::get("labels.scale").data(), &event.scale.value(), acceleratedDragSpeed(0.01f), 0.f, 10.f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
                            }
                        }

                        {
                            bool hasColor = event.color.has_value();
                            if (this->checkbox(i18n::get_("labels.events.color"), hasColor, false)) {
                                if (hasColor) event.color = {1.f, 1.f, 1.f};
                                else event.color.reset();
                                changed = true;
                            }
                            if (hasColor) {
                                changed |= ImGui::ColorEdit3(i18n::get("labels.color").data(), event.color->data(), ImGuiColorEditFlags_NoInputs);
                            }
                        }

                        {
                            bool hasOpacity = event.opacity.has_value();
                            if (this->checkbox(i18n::get_("labels.events.opacity"), hasOpacity, false)) {
                                if (hasOpacity) event.opacity = 1.0f;
                                else event.opacity.reset();
                                changed = true;
                            }
                            if (hasOpacity) {
                                changed |= ImGui::DragFloat(i18n::get("labels.opacity").data(), &event.opacity.value(), acceleratedDragSpeed(0.01f), 0.f, 1.f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
                            }
                        }

                        {
                            bool hasFont = event.font.has_value();
                            if (this->checkbox(i18n::get_("labels.events.font"), hasFont, false)) {
                                if (hasFont) event.font = "bigFont.fnt";
                                else event.font.reset();
                                changed = true;
                            }
                            if (hasFont) {
                                int currentFont2 = labels::getFontIndex(event.font.value());
                                if (ImGui::Combo(i18n::get("labels.font").data(), &currentFont2, labels::fontNames.data(), labels::fontNames.size())) {
                                    event.font = labels::fontFiles[currentFont2];
                                    changed = true;
                                }
                            }
                        }

                        changed |= ImGui::DragFloat(i18n::get("labels.events.delay").data(), &event.delay, acceleratedDragSpeed(0.01f), 0.f, 3600.f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
                        changed |= ImGui::DragFloat(i18n::get("labels.events.duration").data(), &event.duration, acceleratedDragSpeed(0.01f), 0.f, 3600.f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
                        changed |= ImGui::DragFloat(i18n::get("labels.events.easing").data(), &event.easing, acceleratedDragSpeed(0.01f), 0.f, 3600.f, "%.2f", ImGuiSliderFlags_AlwaysClamp);

                        if (this->button(i18n::get_("labels.events.delete"), false)) {
                            toDeleteIndices.push_back(&event - &events[0]);
                        }

                        if (changed) {
                            labelSettings->triggerEditCallback();
                        }
                    }
                    ImGui::Separator();
                    ImGui::PopID();
                }

                for (auto& index : toDeleteIndices) {
                    events.erase(events.begin() + index);
                }

                if (toDeleteIndices.size() > 0) {
                    labelSettings->triggerEditCallback();
                }

                if (this->button(i18n::get_("labels.events.add"), false)) {
                    events.emplace_back();
                    labelSettings->triggerEditCallback();
                }

                ImGui::Separator();
            }

            if (this->button(i18n::get_("labels.delete"), false)) {
                labelSettings->triggerDeleteCallback();
                ImGui::CloseCurrentPopup();
            }

            if (this->button(i18n::get_("labels.move-up"), false)) {
                labelSettings->triggerMoveCallback(true);
            }
            if (this->button(i18n::get_("labels.move-down"), false)) {
                labelSettings->triggerMoveCallback(false);
            }
            if (this->button(i18n::get_("labels.export"), false)) {
                labelSettings->triggerExportCallback();
            }

        }, [labelSettings, settings] {
            if (labelSettings->hasKeybind())
                handleKeybindMenu(fmt::format("label.{}", settings->id));
        }, fmt::format("label-setting-{}", settings->id)))
            labelSettings->triggerEditCallback();
    }

    bool Theme::checkbox(std::string const& label, bool& value, bool isSearchedFor, FunctionRef<void()> postDraw) const {
        auto tm = ThemeManager::get();

        ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(isSearchedFor ? tm->getSearchedColor() : tm->getCheckboxForegroundColor()));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, static_cast<ImVec4>(tm->getCheckboxCheckmarkColor()));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, static_cast<ImVec4>(tm->getCheckboxBackgroundColor()));

        bool result = ImGui::Checkbox(label.c_str(), &value);
        postDraw();

        ImGui::PopStyleColor(3);
        return result;
    }

    bool Theme::checkboxWithSettings(
        std::string const& label, bool& value,
        bool isSearchedFor,
        FunctionRef<void()> callback,
        FunctionRef<void()> postDraw,
        std::string const& popupId
    ) const {
        auto tm = ThemeManager::get();

        bool result = this->checkbox(label, value, isSearchedFor, postDraw);

        ImGui::PushItemWidth(-1);
        auto availWidth = ImGui::GetContentRegionAvail().x;
        auto arrowSize = ImVec2(availWidth * 0.18f, 0);
        ImGui::SameLine(availWidth - (arrowSize.x / 2.f), 0);
        ImGui::SetNextItemWidth(arrowSize.x);
        bool openPopup = ImGui::ArrowButton(fmt::format("##open_{}", label).c_str(), ImGuiDir_Right);
        ImGui::PopItemWidth();

        std::string popupName = popupId.empty() ? fmt::format("##{}", label) : popupId;
        if (openPopup)
            ImGui::OpenPopup(popupName.c_str());

        ImGui::SetNextWindowSizeConstraints(ImVec2(240 * tm->getGlobalScale(), 0), ImVec2(FLT_MAX, FLT_MAX));
        if (beginAnimatedSettingsPopup(popupName)) {
            callback();
            ImGui::EndPopup();
        }

        return result;
    }

    bool Theme::button(std::string const& text, bool isSearchedFor) const {
        ImGui::PushItemWidth(-1);

        auto tm = ThemeManager::get();

        if (isSearchedFor) {
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(tm->getSearchedColor()));
        } else {
            ImGui::PushStyleColor(ImGuiCol_Text, static_cast<ImVec4>(tm->getButtonForegroundColor()));
        }

        ImGui::PushStyleColor(ImGuiCol_Button, static_cast<ImVec4>(tm->getButtonBackgroundColor()));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, static_cast<ImVec4>(tm->getButtonHoveredBackground()));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, static_cast<ImVec4>(tm->getButtonActivatedBackground()));

        bool pressed = ImGui::Button(text.c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 0));

        ImGui::PopStyleColor(4);
        ImGui::PopItemWidth();

        return pressed;
    }
}


