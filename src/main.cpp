#include <Geode/Geode.hpp>
#include "TranslationEngine.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    auto& engine = gdes::TranslationEngine::get();
    if (engine.load()) {
        log::info("Geometry Dash Español: motor de traduccion inicializado.");
    } else {
        log::warn("Geometry Dash Español: no se pudo cargar ningun catalogo.");
    }
}
