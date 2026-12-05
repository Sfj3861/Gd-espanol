#include <Geode/Geode.hpp>
#include <Geode/modify/LevelPage.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include "TranslationEngine.hpp"

using namespace geode::prelude;

namespace {
void translateLevelTitle(CCNode* node, std::string const& originalName,
        std::string const& translatedName) {
    if (!node || originalName.empty() || translatedName == originalName) return;

    if (auto label = typeinfo_cast<CCLabelBMFont*>(node)) {
        auto source = label->getString();
        if (source && originalName == source) {
            label->setString(translatedName.c_str());
            return;
        }
    }

    auto children = node->getChildren();
    if (!children) return;

    CCObject* object = nullptr;
    CCARRAY_FOREACH(children, object) {
        translateLevelTitle(static_cast<CCNode*>(object), originalName, translatedName);
    }
}
}

// Los niveles oficiales usan LevelPage y exponen directamente su etiqueta
// de nombre. El hook consulta exclusivamente el catálogo oficial.
class $modify(GDES_OfficialLevelNameTranslation, LevelPage) {
    bool init(GJGameLevel* level) {
        if (!LevelPage::init(level)) return false;
        if (level && m_nameLabel) {
            auto translated = gdes::TranslationEngine::get().translateLevel(
                level->m_levelName, gdes::Category::OfficialLevels
            );
            if (translated != level->m_levelName)
                m_nameLabel->setString(translated.c_str());
        }
        return true;
    }
};

// LevelCell se usa en listas. Solo se reemplaza la etiqueta que coincide con
// el nombre del propio nivel, nunca el nombre del creador u otros textos.
class $modify(GDES_LevelNameTranslation, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);
        if (!level) return;

        auto translated = gdes::TranslationEngine::get().translateAnyLevel(
            level->m_levelName
        );
        translateLevelTitle(this, level->m_levelName, translated);
    }
};
