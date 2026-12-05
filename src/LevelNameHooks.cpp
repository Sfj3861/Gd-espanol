#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include "TranslationEngine.hpp"

using namespace geode::prelude;

namespace {
void translateKnownLevelLabels(CCNode* node) {
    if (!node) return;

    if (auto label = typeinfo_cast<CCLabelBMFont*>(node)) {
        auto source = label->getString();
        if (source) {
            auto translated = gdes::TranslationEngine::get().translateAnyLevel(source);
            if (translated != source) label->setString(translated.c_str());
        }
    }

    auto children = node->getChildren();
    if (!children) return;

    CCObject* object = nullptr;
    CCARRAY_FOREACH(children, object) {
        translateKnownLevelLabels(static_cast<CCNode*>(object));
    }
}
}

// LevelCell recibe el nivel concreto. Solo se modifican etiquetas cuyo texto
// coincide exactamente con una entrada del catálogo oficial o conocido.
class $modify(GDES_LevelNameTranslation, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);
        translateKnownLevelLabels(this);
    }
};
