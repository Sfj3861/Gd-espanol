#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include "TranslationEngine.hpp"

using namespace geode::prelude;

namespace {
void translateNodeTree(CCNode* node, gdes::Category category) {
    if (!node) return;

    if (auto label = typeinfo_cast<CCLabelBMFont*>(node)) {
        auto source = label->getString();
        if (source) {
            auto translated = gdes::TranslationEngine::get().translateText(
                source, category
            );
            if (translated != source) label->setString(translated.c_str());
        }
    }

    auto children = node->getChildren();
    if (!children) return;

    CCObject* object = nullptr;
    CCARRAY_FOREACH(children, object) {
        translateNodeTree(static_cast<CCNode*>(object), category);
    }
}
}

// Cada capa traduce únicamente sus propias etiquetas y consulta un único
// interruptor. No existe ya un hook global que mezcle las categorías.
class $modify(GDES_MainMenuTranslation, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        translateNodeTree(this, gdes::Category::MainMenu);
        return true;
    }
};

class $modify(GDES_SettingsTranslation, OptionsLayer) {
    void customSetup() {
        OptionsLayer::customSetup();
        translateNodeTree(this, gdes::Category::Settings);
    }
};

class $modify(GDES_EditorTranslation, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;
        translateNodeTree(this, gdes::Category::Editor);
        return true;
    }
};
