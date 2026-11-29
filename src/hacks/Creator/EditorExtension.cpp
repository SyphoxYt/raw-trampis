#include <modules/config/config.hpp>
#include <modules/gui/gui.hpp>
#include <modules/gui/components/toggle.hpp>
#include <modules/hack/hack.hpp>

#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>

namespace eclipse::hacks::Creator {
    class $hack(EditorExtension) {
        void init() override {
            gui::MenuTab::find("tab.creator")
                ->addToggle("creator.editorextension")
                ->handleKeybinds()
                ->setDescription();
        }

        [[nodiscard]] const char* getId() const override { return "Editor Extension"; }
    };

    REGISTER_HACK(EditorExtension)

    class $modify(EditorExtensionUIHook, EditorUI) {
        ADD_HOOKS_DELEGATE("creator.editorextension")

        void zoomIn(cocos2d::CCObject* sender) {
            if (!m_editorLayer || !m_editorLayer->m_objectLayer) {
                EditorUI::zoomIn(sender);
                return;
            }
            float next = std::clamp(m_editorLayer->m_objectLayer->getScale() * 1.15f, 0.02f, 10.0f);
            this->updateZoom(next);
        }

        void zoomOut(cocos2d::CCObject* sender) {
            if (!m_editorLayer || !m_editorLayer->m_objectLayer) {
                EditorUI::zoomOut(sender);
                return;
            }
            float next = std::clamp(m_editorLayer->m_objectLayer->getScale() / 1.15f, 0.02f, 10.0f);
            this->updateZoom(next);
        }
    };
}
