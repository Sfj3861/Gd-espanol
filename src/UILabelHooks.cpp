#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include "TranslationEngine.hpp"

using namespace geode::prelude;

// Intercepta las etiquetas bitmap de Geometry Dash.
// Solo se reemplazan cadenas que tengan una coincidencia exacta en el
// catálogo, por lo que nombres de jugadores y textos desconocidos permanecen.
class $modify(GDES_TranslatedLabel, CCLabelBMFont) {
    bool initWithString(
        const char* text,
        const char* font,
        float width,
        cocos2d::CCTextAlignment alignment,
        cocos2d::CCPoint imageOffset
    ) {
        if (!text) {
            return CCLabelBMFont::initWithString(text, font, width, alignment, imageOffset);
        }

        auto translated = gdes::TranslationEngine::get().translateUI(text);
        return CCLabelBMFont::initWithString(
            translated.c_str(), font, width, alignment, imageOffset
        );
    }

    void setString(const char* text) {
        if (!text) {
            CCLabelBMFont::setString(text);
            return;
        }

        auto translated = gdes::TranslationEngine::get().translateUI(text);
        CCLabelBMFont::setString(translated.c_str());
    }
};
