#include <Geode/Geode.hpp>
#include <Geode/modify/LevelPage.hpp>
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

// Los niveles oficiales usan LevelPage y exponen directamente su etiqueta
// de nombre. El hook consulta exclusivamente el catálogo oficial.
class $modify(GDES_OfficialLevelNameTranslation, LevelPage) {
    bool init(GJGameLevel* level) {
        if (!LevelPage::init(level)) return false;

        if (m_nameLabel) {
            auto source = m_nameLabel->getString();
            if (source) {
                auto translated = gdes::TranslationEngine::get().translateLevel(
                    source, gdes::Category::OfficialLevels
                );
                if (translated != source) m_nameLabel->setString(translated.c_str());
            }
        }
        return true;
    }
};

// LevelCell se usa en listas de niveles. Solo se modifican etiquetas cuyo texto
// coincide exactamente con una entrada oficial o conocida del catálogo.
class $modify(GDES_LevelNameTranslation, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);
        translateKnownLevelLabels(this);
    }
};
