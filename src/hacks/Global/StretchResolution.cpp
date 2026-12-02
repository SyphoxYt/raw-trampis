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
#include <Geode/modify/CCEGLViewProtocol.hpp>
#include <Geode/modify/CCEGLView.hpp>
#include <Geode/binding/PlayLayer.hpp>

#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace eclipse::hacks::Global {
    namespace {
        struct OriginalViewport {
            bool captured = false;
            cocos2d::CCSize designSize{};
            ResolutionPolicy policy = kResolutionExactFit;
        };

        OriginalViewport s_originalViewport;
        int s_currentMode = 0;
        bool s_stretchMenuText = true;
        bool s_stretchGameText = true;
        bool s_applyingResolution = false;

        static constexpr std::array<cocos2d::CCSize, 6> kStretchModes = {{
            {0.f, 0.f},
            {1720.f, 1080.f},
            {1440.f, 1080.f},
            {1080.f, 1080.f},
            {1280.f, 960.f},
            {1024.f, 768.f}
        }};

        void captureOriginalViewport(cocos2d::CCEGLView* view) {
            if (s_originalViewport.captured || !view) return;
            auto const size = view->getDesignResolutionSize();
            if (size.width <= 0.f || size.height <= 0.f) return;
            s_originalViewport.designSize = size;
            s_originalViewport.policy = view->m_eResolutionPolicy;
            s_originalViewport.captured = true;
        }

        void applyStretchResolution() {
            auto* view = utils::get<cocos2d::CCEGLView>();
            auto* director = utils::get<cocos2d::CCDirector>();
            if (!view || !director) return;
            captureOriginalViewport(view);

            s_currentMode = std::clamp(config::get<int>("interface.stretched-resolution", 0), 0, 5);
            s_applyingResolution = true;
            if (s_currentMode == 0) {
                auto const size = s_originalViewport.designSize;
                if (size.width <= 0.f || size.height <= 0.f) {
                    s_applyingResolution = false;
                    return;
                }
                auto policy = s_originalViewport.policy == kResolutionUnKnown
                    ? kResolutionExactFit
                    : s_originalViewport.policy;
                view->setDesignResolutionSize(size.width, size.height, policy);
                s_applyingResolution = false;
                return;
            }

            auto const aspect = kStretchModes[s_currentMode].width / kStretchModes[s_currentMode].height;
            auto const original = s_originalViewport.designSize;
            if (original.width <= 0.f || original.height <= 0.f || !std::isfinite(aspect) || aspect <= 0.f) {
                s_applyingResolution = false;
                return;
            }

            // Keep Geometry Dash's original vertical coordinate scale so its
            // menus, HUD anchors, and camera retain their expected layout. Only
            // change the logical aspect ratio; Exact Fit then stretches that
            // canvas across the complete drawable frame on both axes.
            auto const width = original.height * aspect;
            view->setDesignResolutionSize(width, original.height, kResolutionExactFit);
            s_applyingResolution = false;
        }

        void captureDefaultResolution(cocos2d::CCEGLViewProtocol* view, float width, float height, ResolutionPolicy policy) {
            if (s_originalViewport.captured || !view || width <= 0.f || height <= 0.f) return;
            s_originalViewport.designSize = cocos2d::CCSize(width, height);
            s_originalViewport.policy = policy;
            s_originalViewport.captured = true;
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
            s_currentMode = std::clamp(config::get<int>("interface.stretched-resolution", 0), 0, 5);
            s_stretchMenuText = config::get<bool>("interface.stretch-menu-text", true);
            s_stretchGameText = config::get<bool>("interface.stretch-game-text", true);

            auto tab = gui::MenuTab::find("tab.interface");
            tab->addCombo("interface.stretched-resolution", {
                i18n::get_("interface.stretch-mode.default"),
                i18n::get_("interface.stretch-mode.1720"),
                i18n::get_("interface.stretch-mode.1440"),
                i18n::get_("interface.stretch-mode.1080"),
                i18n::get_("interface.stretch-mode.1280"),
                i18n::get_("interface.stretch-mode.1024")
            }, config::get<int>("interface.stretched-resolution", 0))
                ->setDescription()
                ->callback([](int value) {
                    s_currentMode = std::clamp(value, 0, 5);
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

    // Geometry Dash and display-mode changes can reset the Cocos design size
    // after the setting is selected. Reapply the aspect profile through Cocos'
    // setter so the director size, GL viewport, and camera stay synchronized.
    class $modify(StretchResolutionViewportHook, cocos2d::CCEGLViewProtocol) {
        void setDesignResolutionSize(float width, float height, ResolutionPolicy policy) {
            if (s_applyingResolution) {
                CCEGLViewProtocol::setDesignResolutionSize(width, height, policy);
                return;
            }

            if (s_currentMode == 0) {
                captureDefaultResolution(this, width, height, policy);
                CCEGLViewProtocol::setDesignResolutionSize(width, height, policy);
                return;
            }

            // Let the game update its real frame/projection state first, then
            // replace the design rectangle with the selected stretch mode.
            CCEGLViewProtocol::setDesignResolutionSize(width, height, policy);
            geode::queueInMainThread([] { applyStretchResolution(); });
        }
    };

    class $modify(StretchResolutionFrameHook, cocos2d::CCEGLView) {
        void setFrameSize(float width, float height) {
            CCEGLView::setFrameSize(width, height);
            if (s_currentMode > 0) {
                geode::queueInMainThread([] { applyStretchResolution(); });
            }
        }
    };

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
