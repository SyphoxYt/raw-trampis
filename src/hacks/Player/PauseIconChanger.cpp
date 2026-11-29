#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/color.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>
#include <utils.hpp>

#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/CCMenuItemToggler.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/PlayerObject.hpp>
#include <Geode/binding/SimplePlayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/ui/Popup.hpp>

#include <algorithm>
#include <array>
#include <random>

namespace eclipse::hacks::Player {
    namespace {
        enum class CustomizerTab {
            Icons = 0,
            Col1,
            Col2,
            Glow,
            Extra,
            WaveTrail
        };

        struct ModeInfo {
            IconType type;
            const char* name;
        };

        constexpr std::array<ModeInfo, 9> kModes = {{
            {IconType::Cube, "Cube"},
            {IconType::Ship, "Ship"},
            {IconType::Ball, "Ball"},
            {IconType::Ufo, "UFO"},
            {IconType::Wave, "Wave"},
            {IconType::Robot, "Robot"},
            {IconType::Spider, "Spider"},
            {IconType::Swing, "Swing"},
            {IconType::Jetpack, "Jetpack"},
        }};

        int getIconId(GameManager* gm, IconType type) {
            switch (type) {
                case IconType::Cube: return gm->getPlayerFrame();
                case IconType::Ship: return gm->getPlayerShip();
                case IconType::Ball: return gm->getPlayerBall();
                case IconType::Ufo: return gm->getPlayerBird();
                case IconType::Wave: return gm->getPlayerDart();
                case IconType::Robot: return gm->getPlayerRobot();
                case IconType::Spider: return gm->getPlayerSpider();
                case IconType::Swing: return gm->getPlayerSwing();
                case IconType::Jetpack: return gm->getPlayerJetpack();
                default: return gm->getPlayerFrame();
            }
        }

        void setIconId(GameManager* gm, IconType type, int id) {
            switch (type) {
                case IconType::Cube: gm->setPlayerFrame(id); break;
                case IconType::Ship: gm->setPlayerShip(id); break;
                case IconType::Ball: gm->setPlayerBall(id); break;
                case IconType::Ufo: gm->setPlayerBird(id); break;
                case IconType::Wave: gm->setPlayerDart(id); break;
                case IconType::Robot: gm->setPlayerRobot(id); break;
                case IconType::Spider: gm->setPlayerSpider(id); break;
                case IconType::Swing: gm->setPlayerSwing(id); break;
                case IconType::Jetpack: gm->setPlayerJetpack(id); break;
                default: break;
            }
        }

        void applyToPlayerObject(PlayerObject* player, GameManager* gm, bool isSecond) {
            if (!player || !gm) return;

            auto c1 = gm->colorForIdx(isSecond ? gm->getPlayerColor2() : gm->getPlayerColor());
            auto c2 = gm->colorForIdx(isSecond ? gm->getPlayerColor() : gm->getPlayerColor2());
            auto glowCol = gm->colorForIdx(gm->getPlayerGlowColor());

            player->m_hasGlow = gm->getPlayerGlow();
            player->m_glowColor = glowCol;
            player->m_playerStreak = gm->getPlayerStreak();

            // Always update cube rider frame, plus the active vehicle frame
            player->updatePlayerFrame(gm->getPlayerFrame());
            if (player->m_isShip) {
                if (player->m_isPlatformer) {
                    player->updatePlayerJetpackFrame(gm->getPlayerJetpack());
                } else {
                    player->updatePlayerShipFrame(gm->getPlayerShip());
                }
            } else if (player->m_isBall) {
                player->updatePlayerRollFrame(gm->getPlayerBall());
            } else if (player->m_isBird) {
                player->updatePlayerBirdFrame(gm->getPlayerBird());
            } else if (player->m_isDart) {
                player->updatePlayerDartFrame(gm->getPlayerDart());
            } else if (player->m_isRobot) {
                player->updatePlayerRobotFrame(gm->getPlayerRobot());
            } else if (player->m_isSpider) {
                player->updatePlayerSpiderFrame(gm->getPlayerSpider());
            } else if (player->m_isSwing) {
                player->updatePlayerSwingFrame(gm->getPlayerSwing());
            }

            player->setColor(c1);
            player->setSecondColor(c2);
            player->updateGlowColor();
            player->updatePlayerGlow();
            player->updatePlayerArt();
        }

        void syncPlayLayerIcons() {
            auto* pl = utils::get<PlayLayer>();
            auto* gm = GameManager::get();
            if (!pl || !gm) return;
            applyToPlayerObject(pl->m_player1, gm, false);
            applyToPlayerObject(pl->m_player2, gm, true);
        }

        void applyColorsToSimplePlayer(SimplePlayer* sp, GameManager* gm) {
            if (!sp || !gm) return;
            sp->setColors(
                gm->colorForIdx(gm->getPlayerColor()),
                gm->colorForIdx(gm->getPlayerColor2())
            );
            if (gm->getPlayerGlow()) {
                sp->setGlowOutline(gm->colorForIdx(gm->getPlayerGlowColor()));
            } else {
                sp->disableGlowOutline();
            }
        }

        cocos2d::CCNode* makeColorSwatch(cocos2d::ccColor3B col, float size) {
            auto* border = cocos2d::CCLayerColor::create({0, 0, 0, 255}, size, size);
            border->ignoreAnchorPointForPosition(false);
            border->setAnchorPoint({0.5f, 0.5f});

            auto* fill = cocos2d::CCLayerColor::create({col.r, col.g, col.b, 255}, size - 2.f, size - 2.f);
            fill->setPosition({1.f, 1.f});
            border->addChild(fill);
            return border;
        }
    }

    class IconChangerPopup : public geode::Popup {
    protected:
        IconType m_selectedMode = IconType::Cube;
        CustomizerTab m_tab = CustomizerTab::Icons;
        int m_page = 0;

        cocos2d::CCNode* m_previewContainer = nullptr;
        cocos2d::CCNode* m_modeBarContainer = nullptr;
        cocos2d::CCNode* m_subTabContainer = nullptr;
        cocos2d::CCNode* m_contentContainer = nullptr;

        bool init() override {
            if (!Popup::init(500.f, 300.f, "GJ_square05.png"))
                return false;

            this->setTitle("Icon Customizer");

            auto size = m_mainLayer->getContentSize();

            // GD-style green ground + background preview banner at the top
            auto* bannerBg = cocos2d::CCLayerColor::create({0, 125, 0, 255}, 468.f, 54.f);
            bannerBg->ignoreAnchorPointForPosition(false);
            bannerBg->setAnchorPoint({0.5f, 0.5f});
            bannerBg->setPosition({size.width / 2.f, size.height - 56.f});
            m_mainLayer->addChild(bannerBg);

            auto* groundStrip = cocos2d::CCLayerColor::create({0, 200, 0, 255}, 468.f, 12.f);
            groundStrip->setPosition({0.f, 0.f});
            bannerBg->addChild(groundStrip);

            auto* groundLine = cocos2d::CCLayerColor::create({255, 255, 255, 220}, 468.f, 1.5f);
            groundLine->setPosition({0.f, 12.f});
            bannerBg->addChild(groundLine);

            m_previewContainer = cocos2d::CCNode::create();
            m_previewContainer->setPosition({size.width / 2.f, size.height - 56.f});
            m_mainLayer->addChild(m_previewContainer);

            m_modeBarContainer = cocos2d::CCNode::create();
            m_modeBarContainer->setPosition({size.width / 2.f, size.height - 99.f});
            m_mainLayer->addChild(m_modeBarContainer);

            m_subTabContainer = cocos2d::CCNode::create();
            m_subTabContainer->setPosition({size.width / 2.f, size.height - 131.f});
            m_mainLayer->addChild(m_subTabContainer);

            // Dark grid/content panel background
            auto* contentBg = cocos2d::extension::CCScale9Sprite::create("square02_001.png");
            contentBg->setOpacity(125);
            contentBg->setContentSize({468.f, 134.f});
            contentBg->setPosition({size.width / 2.f, 79.f});
            m_mainLayer->addChild(contentBg);

            m_contentContainer = cocos2d::CCNode::create();
            m_contentContainer->setPosition({size.width / 2.f, 79.f});
            m_mainLayer->addChild(m_contentContainer);

            rebuildAll();
            return true;
        }

        void rebuildAll() {
            rebuildPreview();
            rebuildModeBar();
            rebuildSubTabs();
            rebuildContent();
        }

        void rebuildPreview() {
            m_previewContainer->removeAllChildren();
            auto* gm = GameManager::get();
            if (!gm) return;

            if (m_selectedMode == IconType::Wave) {
                auto* draw = cocos2d::CCDrawNode::create();
                std::array<cocos2d::CCPoint, 6> pts = {{
                    {-220.f, -12.f}, {-175.f, 10.f}, {-130.f, -12.f},
                    {-85.f, 10.f}, {-40.f, -12.f}, {0.f, 2.f}
                }};
                cocos2d::ccColor4F trailCol{1.f, 1.f, 1.f, 0.85f};
                if (config::get<bool>("player.customwavetrail", false) && config::get<bool>("player.customwavetrail.customcolor", false)) {
                    auto c = config::get<gui::Color>("player.customwavetrail.color", gui::Colors::WHITE);
                    trailCol = {c.r, c.g, c.b, 0.9f};
                }
                for (size_t i = 0; i + 1 < pts.size(); ++i) {
                    draw->drawSegment(pts[i], pts[i + 1], 2.5f, trailCol);
                }
                m_previewContainer->addChild(draw);
            }

            auto* menu = cocos2d::CCMenu::create();
            menu->setPosition({0.f, 0.f});

            constexpr float spacing = 48.f;
            float startX = -spacing * static_cast<float>(kModes.size() - 1) * 0.5f;

            for (size_t i = 0; i < kModes.size(); ++i) {
                auto mode = kModes[i].type;
                auto* sp = SimplePlayer::create(getIconId(gm, mode));
                sp->updatePlayerFrame(getIconId(gm, mode), mode);
                applyColorsToSimplePlayer(sp, gm);
                bool selected = (mode == m_selectedMode);
                sp->setScale(selected ? 0.96f : 0.78f);

                auto* btn = CCMenuItemSpriteExtra::create(
                    sp,
                    this,
                    menu_selector(IconChangerPopup::onSelectMode)
                );
                btn->setTag(static_cast<int>(mode));
                btn->setPosition({startX + spacing * static_cast<float>(i), selected ? -2.f : -4.f});
                menu->addChild(btn);
            }

            m_previewContainer->addChild(menu);
        }

        void rebuildModeBar() {
            m_modeBarContainer->removeAllChildren();
            auto* gm = GameManager::get();
            if (!gm) return;

            auto* menu = cocos2d::CCMenu::create();
            menu->setPosition({0.f, 0.f});

            constexpr float spacing = 48.f;
            float startX = -spacing * static_cast<float>(kModes.size() - 1) * 0.5f;

            for (size_t i = 0; i < kModes.size(); ++i) {
                auto mode = kModes[i].type;
                bool active = (mode == m_selectedMode);

                auto* sp = SimplePlayer::create(getIconId(gm, mode));
                sp->updatePlayerFrame(getIconId(gm, mode), mode);
                applyColorsToSimplePlayer(sp, gm);
                sp->setScale(0.58f);

                auto* circle = geode::CircleButtonSprite::create(
                    sp,
                    active ? geode::CircleBaseColor::Green : geode::CircleBaseColor::Gray,
                    geode::CircleBaseSize::Small
                );
                circle->setScale(0.84f);

                auto* btn = CCMenuItemSpriteExtra::create(
                    circle,
                    this,
                    menu_selector(IconChangerPopup::onSelectMode)
                );
                btn->setTag(static_cast<int>(mode));
                btn->setPosition({startX + spacing * static_cast<float>(i), 0.f});
                menu->addChild(btn);
            }

            m_modeBarContainer->addChild(menu);
        }

        void rebuildSubTabs() {
            m_subTabContainer->removeAllChildren();
            auto* menu = cocos2d::CCMenu::create();
            menu->setPosition({0.f, 0.f});

            struct TabDef {
                CustomizerTab tab;
                const char* label;
            };
            std::vector<TabDef> tabs = {
                {CustomizerTab::Icons, "Icons"},
                {CustomizerTab::Col1, "Col 1"},
                {CustomizerTab::Col2, "Col 2"},
                {CustomizerTab::Glow, "Glow"},
                {CustomizerTab::Extra, "Extra"},
            };
            if (m_selectedMode == IconType::Wave) {
                tabs.push_back({CustomizerTab::WaveTrail, "Wave Trail"});
            } else if (m_tab == CustomizerTab::WaveTrail) {
                m_tab = CustomizerTab::Icons;
            }

            float spacing = (tabs.size() == 6) ? 74.f : 88.f;
            float startX = -spacing * static_cast<float>(tabs.size() - 1) * 0.5f;

            for (size_t i = 0; i < tabs.size(); ++i) {
                bool active = (tabs[i].tab == m_tab);
                auto* spr = ButtonSprite::create(
                    tabs[i].label,
                    tabs.size() == 6 ? 56 : 66,
                    true,
                    "bigFont.fnt",
                    active ? "GJ_button_01.png" : "GJ_button_04.png",
                    24.f,
                    tabs.size() == 6 ? 0.42f : 0.5f
                );
                auto* btn = CCMenuItemSpriteExtra::create(
                    spr,
                    this,
                    menu_selector(IconChangerPopup::onSelectTab)
                );
                btn->setTag(static_cast<int>(tabs[i].tab));
                btn->setPosition({startX + spacing * static_cast<float>(i), 0.f});
                menu->addChild(btn);
            }

            m_subTabContainer->addChild(menu);
        }

        void rebuildContent() {
            m_contentContainer->removeAllChildren();
            switch (m_tab) {
                case CustomizerTab::Icons: buildIconsGrid(); break;
                case CustomizerTab::Col1: buildColorGrid(0); break;
                case CustomizerTab::Col2: buildColorGrid(1); break;
                case CustomizerTab::Glow: buildColorGrid(2); break;
                case CustomizerTab::Extra: buildExtraTab(); break;
                case CustomizerTab::WaveTrail: buildWaveTrailTab(); break;
            }
        }

        void buildIconsGrid() {
            auto* gm = GameManager::get();
            if (!gm) return;

            int total = std::max(1, gm->countForType(m_selectedMode));
            constexpr int cols = 13;
            constexpr int rows = 4;
            constexpr int perPage = cols * rows;
            int totalPages = std::max(1, (total + perPage - 1) / perPage);
            m_page = std::clamp(m_page, 0, totalPages - 1);

            int currentId = getIconId(gm, m_selectedMode);
            auto* menu = cocos2d::CCMenu::create();
            menu->setPosition({0.f, 0.f});

            constexpr float cellW = 31.f;
            constexpr float cellH = 30.f;
            float startX = -cellW * static_cast<float>(cols - 1) * 0.5f;
            float startY = cellH * static_cast<float>(rows - 1) * 0.5f;

            int startIdx = m_page * perPage + 1;
            int endIdx = std::min(total, startIdx + perPage - 1);

            for (int id = startIdx; id <= endIdx; ++id) {
                int local = id - startIdx;
                int r = local / cols;
                int c = local % cols;

                auto* sp = SimplePlayer::create(id);
                sp->updatePlayerFrame(id, m_selectedMode);
                applyColorsToSimplePlayer(sp, gm);
                sp->setScale(0.72f);

                auto* btn = CCMenuItemSpriteExtra::create(
                    sp,
                    this,
                    menu_selector(IconChangerPopup::onSelectIcon)
                );
                btn->setTag(id);
                cocos2d::CCPoint pos{startX + cellW * static_cast<float>(c), startY - cellH * static_cast<float>(r)};
                btn->setPosition(pos);
                menu->addChild(btn);

                if (id == currentId) {
                    if (auto* sel = cocos2d::CCSprite::createWithSpriteFrameName("GJ_select_001.png")) {
                        sel->setScale(0.72f);
                        sel->setPosition(pos);
                        m_contentContainer->addChild(sel, 5);
                    }
                }
            }

            if (totalPages > 1) {
                auto* leftSpr = cocos2d::CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
                if (!leftSpr) leftSpr = cocos2d::CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
                leftSpr->setScale(0.65f);
                auto* leftBtn = CCMenuItemSpriteExtra::create(leftSpr, this, menu_selector(IconChangerPopup::onPrevPage));
                leftBtn->setPosition({-220.f, 0.f});
                menu->addChild(leftBtn);

                auto* rightSpr = cocos2d::CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
                if (!rightSpr) rightSpr = cocos2d::CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
                rightSpr->setScale(0.65f);
                rightSpr->setFlipX(true);
                auto* rightBtn = CCMenuItemSpriteExtra::create(rightSpr, this, menu_selector(IconChangerPopup::onNextPage));
                rightBtn->setPosition({220.f, 0.f});
                menu->addChild(rightBtn);

                auto* pageLbl = cocos2d::CCLabelBMFont::create(
                    fmt::format("{}/{}", m_page + 1, totalPages).c_str(),
                    "goldFont.fnt"
                );
                pageLbl->setScale(0.45f);
                pageLbl->setPosition({214.f, -56.f});
                m_contentContainer->addChild(pageLbl);
            }

            m_contentContainer->addChild(menu);
        }

        void buildColorGrid(int target) {
            auto* gm = GameManager::get();
            if (!gm) return;

            int activeIdx = (target == 0) ? gm->getPlayerColor()
                : (target == 1) ? gm->getPlayerColor2()
                : gm->getPlayerGlowColor();

            auto* menu = cocos2d::CCMenu::create();
            menu->setPosition({0.f, 0.f});

            constexpr int totalColors = 107;
            constexpr int cols = 18;
            constexpr int rows = 6;
            constexpr float cell = 20.5f;
            float startX = -cell * static_cast<float>(cols - 1) * 0.5f;
            float startY = cell * static_cast<float>(rows - 1) * 0.5f + (target == 2 ? 9.f : 0.f);

            for (int idx = 0; idx < totalColors; ++idx) {
                int r = idx / cols;
                int c = idx % cols;

                auto* swatch = makeColorSwatch(gm->colorForIdx(idx), 17.5f);
                auto* btn = CCMenuItemSpriteExtra::create(
                    swatch,
                    this,
                    menu_selector(IconChangerPopup::onSelectColor)
                );
                btn->setTag((target << 16) | idx);
                cocos2d::CCPoint pos{startX + cell * static_cast<float>(c), startY - cell * static_cast<float>(r)};
                btn->setPosition(pos);
                menu->addChild(btn);

                if (idx == activeIdx) {
                    if (auto* sel = cocos2d::CCSprite::createWithSpriteFrameName("GJ_select_001.png")) {
                        sel->setScale(0.46f);
                        sel->setPosition(pos);
                        m_contentContainer->addChild(sel, 5);
                    }
                }
            }

            if (target == 2) {
                auto* glowLabel = cocos2d::CCLabelBMFont::create("Enable Glow", "bigFont.fnt");
                glowLabel->setScale(0.4f);
                glowLabel->setPosition({-22.f, -55.f});
                m_contentContainer->addChild(glowLabel);

                auto* toggler = CCMenuItemToggler::createWithStandardSprites(
                    this,
                    menu_selector(IconChangerPopup::onToggleGlow),
                    0.62f
                );
                toggler->toggle(gm->getPlayerGlow());
                toggler->setPosition({40.f, -55.f});
                menu->addChild(toggler);
            }

            m_contentContainer->addChild(menu);
        }

        void buildExtraTab() {
            auto* gm = GameManager::get();
            if (!gm) return;

            auto* menu = cocos2d::CCMenu::create();
            menu->setPosition({0.f, 0.f});

            auto addStepper = [&](const char* title, int value, float y, cocos2d::SEL_MenuHandler decSel, cocos2d::SEL_MenuHandler incSel) {
                auto* lbl = cocos2d::CCLabelBMFont::create(fmt::format("{}: {}", title, value).c_str(), "bigFont.fnt");
                lbl->setScale(0.45f);
                lbl->setPosition({-65.f, y});
                m_contentContainer->addChild(lbl);

                auto* leftSpr = cocos2d::CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
                leftSpr->setScale(0.55f);
                auto* leftBtn = CCMenuItemSpriteExtra::create(leftSpr, this, decSel);
                leftBtn->setPosition({45.f, y});
                menu->addChild(leftBtn);

                auto* rightSpr = cocos2d::CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
                rightSpr->setScale(0.55f);
                rightSpr->setFlipX(true);
                auto* rightBtn = CCMenuItemSpriteExtra::create(rightSpr, this, incSel);
                rightBtn->setPosition({95.f, y});
                menu->addChild(rightBtn);
            };

            addStepper("Trail", gm->getPlayerStreak(), 40.f, menu_selector(IconChangerPopup::onTrailPrev), menu_selector(IconChangerPopup::onTrailNext));
            addStepper("Ship Fire", gm->getPlayerShipFire(), 12.f, menu_selector(IconChangerPopup::onShipFirePrev), menu_selector(IconChangerPopup::onShipFireNext));
            addStepper("Death Effect", gm->getPlayerDeathEffect(), -16.f, menu_selector(IconChangerPopup::onDeathPrev), menu_selector(IconChangerPopup::onDeathNext));

            auto* randIconsSpr = ButtonSprite::create("Random Icons", 110, true, "bigFont.fnt", "GJ_button_01.png", 26.f, 0.45f);
            auto* randIconsBtn = CCMenuItemSpriteExtra::create(randIconsSpr, this, menu_selector(IconChangerPopup::onRandomizeIcons));
            randIconsBtn->setPosition({-80.f, -46.f});
            menu->addChild(randIconsBtn);

            auto* randColorsSpr = ButtonSprite::create("Random Colors", 110, true, "bigFont.fnt", "GJ_button_02.png", 26.f, 0.45f);
            auto* randColorsBtn = CCMenuItemSpriteExtra::create(randColorsSpr, this, menu_selector(IconChangerPopup::onRandomizeColors));
            randColorsBtn->setPosition({80.f, -46.f});
            menu->addChild(randColorsBtn);

            m_contentContainer->addChild(menu);
        }

        void buildWaveTrailTab() {
            auto* gm = GameManager::get();
            if (!gm) return;

            auto* menu = cocos2d::CCMenu::create();
            menu->setPosition({0.f, 0.f});

            auto addToggle = [&](const char* label, bool value, float x, float y, cocos2d::SEL_MenuHandler sel) {
                auto* toggler = CCMenuItemToggler::createWithStandardSprites(this, sel, 0.6f);
                toggler->toggle(value);
                toggler->setPosition({x, y});
                menu->addChild(toggler);

                auto* lbl = cocos2d::CCLabelBMFont::create(label, "bigFont.fnt");
                lbl->setScale(0.38f);
                lbl->setAnchorPoint({0.f, 0.5f});
                lbl->setPosition({x + 16.f, y});
                m_contentContainer->addChild(lbl);
            };

            addToggle("Solid Trail", config::get<bool>("player.solidwavetrail", false), -205.f, 44.f, menu_selector(IconChangerPopup::onToggleSolidWave));
            addToggle("Custom Trail", config::get<bool>("player.customwavetrail", false), -85.f, 44.f, menu_selector(IconChangerPopup::onToggleCustomWave));
            addToggle("Rainbow", config::get<bool>("player.customwavetrail.rainbow", false), 35.f, 44.f, menu_selector(IconChangerPopup::onToggleRainbowWave));
            addToggle("Custom Color", config::get<bool>("player.customwavetrail.customcolor", false), 135.f, 44.f, menu_selector(IconChangerPopup::onToggleCustomWaveColor));

            // Compact 18x3 color picker for Wave Trail color
            constexpr int cols = 18;
            constexpr int totalSwatches = 54;
            constexpr float cell = 20.5f;
            float startX = -cell * static_cast<float>(cols - 1) * 0.5f;
            float startY = 8.f;

            for (int idx = 0; idx < totalSwatches; ++idx) {
                int r = idx / cols;
                int c = idx % cols;
                auto* swatch = makeColorSwatch(gm->colorForIdx(idx), 17.5f);
                auto* btn = CCMenuItemSpriteExtra::create(
                    swatch,
                    this,
                    menu_selector(IconChangerPopup::onSelectWaveTrailColor)
                );
                btn->setTag(idx);
                btn->setPosition({startX + cell * static_cast<float>(c), startY - cell * static_cast<float>(r)});
                menu->addChild(btn);
            }

            m_contentContainer->addChild(menu);
        }

        void onToggleSolidWave(cocos2d::CCObject*) {
            config::set("player.solidwavetrail", !config::get<bool>("player.solidwavetrail", false));
        }

        void onToggleCustomWave(cocos2d::CCObject*) {
            config::set("player.customwavetrail", !config::get<bool>("player.customwavetrail", false));
            rebuildPreview();
        }

        void onToggleRainbowWave(cocos2d::CCObject*) {
            bool next = !config::get<bool>("player.customwavetrail.rainbow", false);
            config::set("player.customwavetrail.rainbow", next);
            if (next) config::set("player.customwavetrail", true);
            rebuildPreview();
        }

        void onToggleCustomWaveColor(cocos2d::CCObject*) {
            bool next = !config::get<bool>("player.customwavetrail.customcolor", false);
            config::set("player.customwavetrail.customcolor", next);
            if (next) config::set("player.customwavetrail", true);
            rebuildPreview();
        }

        void onSelectWaveTrailColor(cocos2d::CCObject* sender) {
            auto* gm = GameManager::get();
            if (!gm) return;
            auto cc = gm->colorForIdx(sender->getTag());
            config::set("player.customwavetrail", true);
            config::set("player.customwavetrail.customcolor", true);
            config::set("player.customwavetrail.color", gui::Color{cc.r / 255.f, cc.g / 255.f, cc.b / 255.f, 1.f});
            rebuildAll();
        }

        void onSelectMode(cocos2d::CCObject* sender) {
            m_selectedMode = static_cast<IconType>(sender->getTag());
            m_tab = CustomizerTab::Icons;
            m_page = 0;
            rebuildAll();
        }

        void onSelectTab(cocos2d::CCObject* sender) {
            m_tab = static_cast<CustomizerTab>(sender->getTag());
            rebuildSubTabs();
            rebuildContent();
        }

        void onSelectIcon(cocos2d::CCObject* sender) {
            auto* gm = GameManager::get();
            if (!gm) return;
            setIconId(gm, m_selectedMode, sender->getTag());
            syncPlayLayerIcons();
            rebuildAll();
        }

        void onSelectColor(cocos2d::CCObject* sender) {
            auto* gm = GameManager::get();
            if (!gm) return;
            int tag = sender->getTag();
            int target = (tag >> 16) & 0xFFFF;
            int idx = tag & 0xFFFF;
            if (target == 0) gm->setPlayerColor(idx);
            else if (target == 1) gm->setPlayerColor2(idx);
            else gm->setPlayerColor3(idx);
            syncPlayLayerIcons();
            rebuildAll();
        }

        void onToggleGlow(cocos2d::CCObject*) {
            auto* gm = GameManager::get();
            if (!gm) return;
            gm->setPlayerGlow(!gm->getPlayerGlow());
            syncPlayLayerIcons();
            rebuildPreview();
            rebuildModeBar();
        }

        void onPrevPage(cocos2d::CCObject*) {
            m_page = std::max(0, m_page - 1);
            rebuildContent();
        }

        void onNextPage(cocos2d::CCObject*) {
            m_page += 1;
            rebuildContent();
        }

        void stepTrail(int delta) {
            auto* gm = GameManager::get();
            if (!gm) return;
            int maxTrail = std::max(1, gm->countForType(IconType::Special));
            int next = std::clamp(gm->getPlayerStreak() + delta, 1, maxTrail);
            gm->setPlayerStreak(next);
            syncPlayLayerIcons();
            rebuildContent();
        }

        void stepShipFire(int delta) {
            auto* gm = GameManager::get();
            if (!gm) return;
            int next = std::clamp(gm->getPlayerShipFire() + delta, 1, 6);
            gm->setPlayerShipStreak(next);
            syncPlayLayerIcons();
            rebuildContent();
        }

        void stepDeathEffect(int delta) {
            auto* gm = GameManager::get();
            if (!gm) return;
            int maxDeath = std::max(1, gm->countForType(IconType::DeathEffect));
            int next = std::clamp(gm->getPlayerDeathEffect() + delta, 1, maxDeath);
            gm->setPlayerDeathEffect(next);
            rebuildContent();
        }

        void onTrailPrev(cocos2d::CCObject*) { stepTrail(-1); }
        void onTrailNext(cocos2d::CCObject*) { stepTrail(1); }
        void onShipFirePrev(cocos2d::CCObject*) { stepShipFire(-1); }
        void onShipFireNext(cocos2d::CCObject*) { stepShipFire(1); }
        void onDeathPrev(cocos2d::CCObject*) { stepDeathEffect(-1); }
        void onDeathNext(cocos2d::CCObject*) { stepDeathEffect(1); }

        void onRandomizeIcons(cocos2d::CCObject*) {
            auto* gm = GameManager::get();
            if (!gm) return;
            static std::mt19937 rng{std::random_device{}()};
            for (auto const& m : kModes) {
                int maxId = std::max(1, gm->countForType(m.type));
                std::uniform_int_distribution<int> dist(1, maxId);
                setIconId(gm, m.type, dist(rng));
            }
            syncPlayLayerIcons();
            rebuildAll();
        }

        void onRandomizeColors(cocos2d::CCObject*) {
            auto* gm = GameManager::get();
            if (!gm) return;
            static std::mt19937 rng{std::random_device{}()};
            std::uniform_int_distribution<int> dist(0, 106);
            gm->setPlayerColor(dist(rng));
            gm->setPlayerColor2(dist(rng));
            gm->setPlayerColor3(dist(rng));
            syncPlayLayerIcons();
            rebuildAll();
        }

    public:
        static IconChangerPopup* create() {
            auto* ret = new IconChangerPopup();
            if (ret->init()) {
                ret->autorelease();
                return ret;
            }
            delete ret;
            return nullptr;
        }
    };

    class $hack(PauseIconChanger) {
        void init() override {
            config::setIfEmpty("player.pause-icon-changer", true);
            gui::MenuTab::find("tab.player")
                ->addToggle("player.pause-icon-changer")
                ->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "Pause Icon Changer"; }
    };

    REGISTER_HACK(PauseIconChanger)

    class $modify(PauseIconChangerHook, PauseLayer) {
        void onOpenIconChanger(cocos2d::CCObject*) {
            if (auto* popup = IconChangerPopup::create()) {
                popup->show();
            }
        }

        void customSetup() override {
            PauseLayer::customSetup();

            if (!config::get<bool>("player.pause-icon-changer", true))
                return;

            auto* logo = cocos2d::CCSprite::create("rawtrampis-icon.png"_spr);
            if (!logo) return;

            geode::cocos::limitNodeSize(logo, {26.f, 26.f}, 1.f, 0.1f);

            auto* btnSprite = geode::CircleButtonSprite::create(
                logo,
                geode::CircleBaseColor::Gray,
                geode::CircleBaseSize::MediumAlt
            );

            auto* btn = CCMenuItemSpriteExtra::create(
                btnSprite,
                this,
                menu_selector(PauseIconChangerHook::onOpenIconChanger)
            );
            btn->setID("rawtrampis-icon-changer-btn"_spr);

            if (auto* leftMenu = this->getChildByID("left-button-menu")) {
                leftMenu->addChild(btn);
                leftMenu->updateLayout();
            } else if (auto* rightMenu = this->getChildByID("right-button-menu")) {
                rightMenu->addChild(btn);
                rightMenu->updateLayout();
            } else {
                auto* menu = cocos2d::CCMenu::create();
                menu->setID("rawtrampis-icon-changer-menu"_spr);
                menu->setPosition({36.f, 60.f});
                menu->addChild(btn);
                this->addChild(menu);
            }
        }
    };
}
