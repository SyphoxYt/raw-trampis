#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/combo.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>
#include <modules/i18n/translations.hpp>
#include <utils.hpp>

#include <Geode/cocos/CCDirector.h>
#include <Geode/cocos/platform/CCEGLViewProtocol.h>
#include <Geode/loader/Loader.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <Geode/modify/CCLabelAtlas.hpp>
#include <Geode/modify/CCLabelTTF.hpp>
#include <Geode/binding/PlayLayer.hpp>

#include <array>
#include <algorithm>
#include <cmath>

namespace eclipse::hacks::Global {
    namespace {
        struct OriginalViewport {
            bool captured = false;
            cocos2d::CCSize designSize{};
            cocos2d::CCSize frameSize{};
            float scaleX = 1.f;
            float scaleY = 1.f;
            ResolutionPolicy policy = kResolutionExactFit;
        };

        OriginalViewport s_originalViewport;
        int s_currentMode = 0;
        bool s_stretchMenuText = true;
        bool s_stretchGameText = true;

        static constexpr std::array<cocos2d::CCSize, 4> kStretchModes = {{
            {0.f, 0.f},
            {1720.f, 1080.f},
            {1440.f, 1080.f},
            {1080.f, 1080.f}
        }};

        void captureOriginalViewport(cocos2d::CCEGLView* view) {
            if (s_originalViewport.captured || !view) return;
            s_originalViewport.designSize = view->getDesignResolutionSize();
            s_originalViewport.frameSize = view->getFrameSize();
            s_originalViewport.scaleX = view->m_fScaleX;
            s_originalViewport.scaleY = view->m_fScaleY;
            s_originalViewport.policy = view->m_eResolutionPolicy;
            s_originalViewport.captured = true;
        }

        void applyStretchResolution() {
            auto* view = utils::get<cocos2d::CCEGLView>();
            auto* director = utils::get<cocos2d::CCDirector>();
            if (!view || !director) return;
            captureOriginalViewport(view);

            s_currentMode = std::clamp(config::get<int>("interface.stretched-resolution", 0), 0, 3);
            if (s_currentMode == 0) {
                auto const size = s_originalViewport.designSize;
                if (size.width <= 0.f || size.height <= 0.f) return;
                director->m_obWinSizeInPoints = size;
                view->setDesignResolutionSize(size.width, size.height, s_originalViewport.policy);
                auto const frame = view->getFrameSize();
                if (std::abs(frame.width - s_originalViewport.frameSize.width) < 0.5f &&
                    std::abs(frame.height - s_originalViewport.frameSize.height) < 0.5f) {
                    view->m_fScaleX = s_originalViewport.scaleX;
                    view->m_fScaleY = s_originalViewport.scaleY;
                }
                return;
            }

            auto const size = kStretchModes[s_currentMode];
            director->m_obWinSizeInPoints = size;
            // Exact Fit maps the selected design rectangle over the full real
            // viewport independently on each axis, avoiding letterbox bars.
            view->setDesignResolutionSize(size.width, size.height, kResolutionExactFit);
        }

        float textWidthCompensation(bool forGameplay) {
            if (s_currentMode <= 0) return 1.f;

            auto shouldStretch = forGameplay ? s_stretchGameText : s_stretchMenuText;
            if (shouldStretch) return 1.f;

            auto* view = utils::get<cocos2d::CCEGLView>();
            if (!view || view->m_fScaleX <= 0.f || view->m_fScaleY <= 0.f) return 1.f;
            auto ratio = view->m_fScaleY / view->m_fScaleX;
            if (!std::isfinite(ratio)) return 1.f;
            return std::clamp(ratio, 0.25f, 4.f);
        }

    }

    class $hack(StretchResolution) {
        void init() override {
            config::setIfEmpty("interface.stretched-resolution", 0);
            config::setIfEmpty("interface.stretch-menu-text", true);
            config::setIfEmpty("interface.stretch-game-text", true);
            s_currentMode = std::clamp(config::get<int>("interface.stretched-resolution", 0), 0, 3);
            s_stretchMenuText = config::get<bool>("interface.stretch-menu-text", true);
            s_stretchGameText = config::get<bool>("interface.stretch-game-text", true);

            auto tab = gui::MenuTab::find("tab.interface");
            tab->addCombo("interface.stretched-resolution", {
                i18n::get_("interface.stretch-mode.default"),
                i18n::get_("interface.stretch-mode.1720"),
                i18n::get_("interface.stretch-mode.1440"),
                i18n::get_("interface.stretch-mode.1080")
            }, config::get<int>("interface.stretched-resolution", 0))
                ->setDescription()
                ->callback([](int value) {
                    s_currentMode = std::clamp(value, 0, 3);
                    config::set("interface.stretched-resolution", s_currentMode);
                    config::save();
                    geode::queueInMainThread([] { applyStretchResolution(); });
                });
            tab->addToggle("interface.stretch-menu-text")
                ->setDescription()
                ->callback([](bool value) { s_stretchMenuText = value; });
            tab->addToggle("interface.stretch-game-text")
                ->setDescription()
                ->callback([](bool value) { s_stretchGameText = value; });

            applyStretchResolution();
        }

        [[nodiscard]] const char* getId() const override { return "Stretched Resolution"; }
        [[nodiscard]] int32_t getPriority() const override { return -100; }
    };

    REGISTER_HACK(StretchResolution)

    class $modify(StretchResolutionBMFontHook, cocos2d::CCLabelBMFont) {
        void visit() override {
            auto compensation = textWidthCompensation(utils::get<PlayLayer>() != nullptr);
            auto originalScaleX = getScaleX();
            if (compensation != 1.f) setScaleX(originalScaleX * compensation);
            CCLabelBMFont::visit();
            if (compensation != 1.f) setScaleX(originalScaleX);
        }
    };

    class $modify(StretchResolutionTTFHook, cocos2d::CCLabelTTF) {
        void visit() override {
            auto compensation = textWidthCompensation(utils::get<PlayLayer>() != nullptr);
            auto originalScaleX = getScaleX();
            if (compensation != 1.f) setScaleX(originalScaleX * compensation);
            CCLabelTTF::visit();
            if (compensation != 1.f) setScaleX(originalScaleX);
        }
    };

    class $modify(StretchResolutionAtlasHook, cocos2d::CCLabelAtlas) {
        void visit() override {
            auto compensation = textWidthCompensation(utils::get<PlayLayer>() != nullptr);
            auto originalScaleX = getScaleX();
            if (compensation != 1.f) setScaleX(originalScaleX * compensation);
            CCLabelAtlas::visit();
            if (compensation != 1.f) setScaleX(originalScaleX);
        }
    };
}
