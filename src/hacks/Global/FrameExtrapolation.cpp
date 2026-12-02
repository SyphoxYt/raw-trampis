#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>

#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cmath>

namespace {
    float shortestAngleDelta(float from, float to) {
        auto delta = std::remainder(to - from, 360.f);
        return std::isfinite(delta) ? delta : 0.f;
    }
}

namespace eclipse::hacks::Global {
    class $hack(FrameExtrapolation) {
        void init() override {
            auto tab = gui::MenuTab::find("tab.global");
            tab->addToggle("global.frame-extrapolation")
               ->setDescription()
               ->handleKeybinds();
        }

        [[nodiscard]] const char* getId() const override { return "Frame Extrapolation"; }
        [[nodiscard]] int32_t getPriority() const override { return -13; }
    };

    REGISTER_HACK(FrameExtrapolation)

    class $modify(FrameExtrapolationGJBGLHook, GJBaseGameLayer) {
        static void onModify(auto& self) {
            hack::safeHooksAll(self.m_hooks);
            if (!geode::Loader::get()->isPatchless()) {
                hack::setupTogglesAll("global.frame-extrapolation", self.m_hooks);
            }
            config::addDelegate("global.frame-extrapolation", [] {
                if (config::get<bool>("global.frame-extrapolation", false)) return;
                auto* playLayer = utils::get<PlayLayer>();
                if (!playLayer) return;
                auto* hook = reinterpret_cast<FrameExtrapolationGJBGLHook*>(playLayer);
                auto fields = hook->m_fields.self();
                if (fields->m_extrapolated) {
                    if (hook->m_player1) {
                        hook->m_player1->setPosition(fields->m_p1TruePos);
                        hook->m_player1->setRotation(fields->m_p1TrueRotation);
                    }
                    if (hook->m_player2) {
                        hook->m_player2->setPosition(fields->m_p2TruePos);
                        hook->m_player2->setRotation(fields->m_p2TrueRotation);
                    }
                }
                fields->m_extrapolated = false;
                fields->m_hasPrev = false;
                fields->m_accum = 0.0;
                fields->m_p1StepVel = cocos2d::CCPoint{0.f, 0.f};
                fields->m_p2StepVel = cocos2d::CCPoint{0.f, 0.f};
                fields->m_p1StepRotation = 0.f;
                fields->m_p2StepRotation = 0.f;
            });
            if (auto hook = self.getHook("GJBaseGameLayer::update")) {
                hook.unwrap()->setPriority(-20);
            }
        }

        struct Fields {
            bool m_extrapolated = false;
            bool m_hasPrev = false;
            cocos2d::CCPoint m_p1TruePos{};
            cocos2d::CCPoint m_p2TruePos{};
            float m_p1TrueRotation = 0.f;
            float m_p2TrueRotation = 0.f;
            cocos2d::CCPoint m_p1StepVel{};
            cocos2d::CCPoint m_p2StepVel{};
            float m_p1StepRotation = 0.f;
            float m_p2StepRotation = 0.f;
            double m_accum = 0.0;
        };

        void update(float dt) override {
            auto fields = m_fields.self();

            // Restore true physics positions before running game ticks
            if (fields->m_extrapolated) {
                if (m_player1) {
                    m_player1->setPosition(fields->m_p1TruePos);
                    m_player1->setRotation(fields->m_p1TrueRotation);
                }
                if (m_player2) {
                    m_player2->setPosition(fields->m_p2TruePos);
                    m_player2->setRotation(fields->m_p2TrueRotation);
                }
                fields->m_extrapolated = false;
            }

            cocos2d::CCPoint prevP1 = m_player1 ? m_player1->getPosition() : cocos2d::CCPoint{0.f, 0.f};
            cocos2d::CCPoint prevP2 = m_player2 ? m_player2->getPosition() : cocos2d::CCPoint{0.f, 0.f};
            float prevRotation1 = m_player1 ? m_player1->getRotation() : 0.f;
            float prevRotation2 = m_player2 ? m_player2->getRotation() : 0.f;

            GJBaseGameLayer::update(dt);

            if (!m_player1 || m_player1->m_isDead || dt <= 0.f) {
                fields->m_hasPrev = false;
                fields->m_accum = 0.0;
                return;
            }

            if (auto* pl = utils::get<PlayLayer>(); pl && (pl->m_hasCompletedLevel || pl->m_levelEndAnimationStarted)) {
                fields->m_hasPrev = false;
                return;
            }

            fields->m_p1TruePos = m_player1->getPosition();
            fields->m_p2TruePos = m_player2 ? m_player2->getPosition() : cocos2d::CCPoint{0.f, 0.f};
            fields->m_p1TrueRotation = m_player1->getRotation();
            fields->m_p2TrueRotation = m_player2 ? m_player2->getRotation() : 0.f;

            double tps = config::get<"global.tpsbypass.toggle", bool>(false)
                ? config::get<"global.tpsbypass", double>(240.0)
                : 240.0;
            if (!std::isfinite(tps) || tps <= 0.0) tps = 240.0;

            // TPS Bypass caps time warp at 1.0 when deriving its physics step.
            // Use the identical step size so the visual remainder stays in phase.
            auto timeWarp = std::min(m_gameState.m_timeWarp, 1.f);
            if (!std::isfinite(timeWarp) || timeWarp <= 0.f) {
                fields->m_hasPrev = false;
                fields->m_accum = 0.0;
                return;
            }
            double spt = static_cast<double>(timeWarp) / tps;
            if (!std::isfinite(spt) || spt <= 0.0) {
                fields->m_hasPrev = false;
                fields->m_accum = 0.0;
                return;
            }

            // Match GD's getModifiedDelta rounding so m_accum tracks the exact sub-tick phase
            fields->m_accum += static_cast<double>(dt);
            double steps = std::round(fields->m_accum / spt);
            fields->m_accum -= steps * spt;

            if (!fields->m_hasPrev) {
                fields->m_hasPrev = true;
                return;
            }

            float dx1 = fields->m_p1TruePos.x - prevP1.x;
            float dy1 = fields->m_p1TruePos.y - prevP1.y;
            if (std::abs(dx1) > 60.f || std::abs(dy1) > 60.f) {
                fields->m_p1StepVel = cocos2d::CCPoint{0.f, 0.f};
                fields->m_p2StepVel = cocos2d::CCPoint{0.f, 0.f};
                fields->m_p1StepRotation = 0.f;
                fields->m_p2StepRotation = 0.f;
                return;
            }

            if (steps >= 1.0) {
                float invSteps = static_cast<float>(1.0 / steps);
                fields->m_p1StepVel = cocos2d::CCPoint{dx1 * invSteps, dy1 * invSteps};
                fields->m_p1StepRotation = shortestAngleDelta(prevRotation1, fields->m_p1TrueRotation) * invSteps;
                if (m_player2) {
                    float dx2 = fields->m_p2TruePos.x - prevP2.x;
                    float dy2 = fields->m_p2TruePos.y - prevP2.y;
                    fields->m_p2StepVel = cocos2d::CCPoint{dx2 * invSteps, dy2 * invSteps};
                    fields->m_p2StepRotation = shortestAngleDelta(prevRotation2, fields->m_p2TrueRotation) * invSteps;
                }
            }

            float frac = static_cast<float>(std::clamp(fields->m_accum / spt, -0.5, 0.5));
            m_player1->setPosition({
                fields->m_p1TruePos.x + fields->m_p1StepVel.x * frac,
                fields->m_p1TruePos.y + fields->m_p1StepVel.y * frac
            });
            m_player1->setRotation(fields->m_p1TrueRotation + fields->m_p1StepRotation * frac);
            if (m_player2) {
                m_player2->setPosition({
                    fields->m_p2TruePos.x + fields->m_p2StepVel.x * frac,
                    fields->m_p2TruePos.y + fields->m_p2StepVel.y * frac
                });
                m_player2->setRotation(fields->m_p2TrueRotation + fields->m_p2StepRotation * frac);
            }
            fields->m_extrapolated = true;
        }
    };

    class $modify(FrameExtrapolationPLHook, PlayLayer) {
        ALL_DELEGATES_AND_SAFE_PRIO("global.frame-extrapolation")

        void resetLevel() override {
            auto* gjbgl = reinterpret_cast<FrameExtrapolationGJBGLHook*>(this);
            auto* fields = gjbgl->m_fields.self();
            fields->m_extrapolated = false;
            fields->m_hasPrev = false;
            fields->m_accum = 0.0;
            fields->m_p1StepVel = cocos2d::CCPoint{0.f, 0.f};
            fields->m_p2StepVel = cocos2d::CCPoint{0.f, 0.f};
            fields->m_p1StepRotation = 0.f;
            fields->m_p2StepRotation = 0.f;
            PlayLayer::resetLevel();
        }
    };
}
