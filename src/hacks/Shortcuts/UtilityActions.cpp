#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/button.hpp>
#include <modules/hack/hack.hpp>
#include <utils.hpp>

#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/ui/Notification.hpp>

namespace eclipse::hacks::Shortcuts {
    class $hack(UtilityActions) {
        void init() override {
            auto tab = gui::MenuTab::find("tab.shortcuts");
            tab->addButton("shortcuts.uncompletelevel")->callback([] {
                if (auto* pl = PlayLayer::get(); pl && pl->m_level) {
                    pl->m_level->m_normalPercent = 0;
                    pl->m_level->m_practicePercent = 0;
                    pl->m_level->m_newNormalPercent2 = 0;
                    geode::Notification::create("Level progress reset", geode::NotificationIcon::Success)->show();
                } else {
                    geode::Notification::create("Enter a level first", geode::NotificationIcon::Warning)->show();
                }
            })->setDescription();

            tab->addButton("shortcuts.crashgame")->callback([] {
                std::abort();
            })->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "Utility Actions"; }
    };

    REGISTER_HACK(UtilityActions)
}
