#include "TranslationEngine.hpp"
#include <Geode/utils/file.hpp>
#include <algorithm>
#include <cctype>

using namespace geode::prelude;

namespace gdes {
TranslationEngine& TranslationEngine::get() {
    static TranslationEngine instance;
    return instance;
}

std::string TranslationEngine::normalize(std::string_view value) {
    std::string result(value);
    std::transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    auto first = result.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    auto last = result.find_last_not_of(" \t\r\n");
    return result.substr(first, last - first + 1);
}

std::string TranslationEngine::readString(matjson::Value const& object, char const* key) {
    auto value = object[key].asString();
    if (!value) return {};
    return value.unwrap();
}

bool TranslationEngine::load() {
    m_byKey.clear();
    m_bySource.clear();
    m_officialLevels.clear();
    m_famousLevels.clear();
    bool interfaceLoaded = loadInterfaceCatalog();
    bool levelsLoaded = loadLevelCatalog();
    m_loaded = interfaceLoaded || levelsLoaded;
    log::info("Motor de traduccion: {} claves, {} niveles oficiales y {} niveles conocidos.",
        m_byKey.size(), m_officialLevels.size(), m_famousLevels.size());
    return m_loaded;
}

void TranslationEngine::reload() {
    (void)load();
}

bool TranslationEngine::loadInterfaceCatalog() {
    auto path = Mod::get()->getResourcesDir() / "translations/es-ES.json";
    auto fileResult = file::readString(path);
    if (!fileResult) {
        log::warn("No se pudo leer es-ES.json desde los recursos del mod.");
        return false;
    }
    auto parsed = matjson::parse(fileResult.unwrap());
    if (!parsed) {
        log::warn("JSON de interfaz no valido: {}", parsed.unwrapErr());
        return false;
    }
    auto stringsResult = parsed.unwrap()["strings"].asObject();
    if (!stringsResult) {
        log::warn("Falta el objeto strings en es-ES.json.");
        return false;
    }
    for (auto const& [key, entry] : stringsResult.unwrap()) {
        if (entry.isString()) {
            auto translated = entry.asString();
            if (translated) m_byKey[normalize(key)] = translated.unwrap();
            continue;
        }
        auto original = readString(entry, "source");
        auto translated = readString(entry, "translation");
        if (translated.empty()) continue;
        m_byKey[normalize(key)] = translated;
        if (!original.empty()) m_bySource[normalize(original)] = translated;
    }
    return true;
}

bool TranslationEngine::loadLevelCatalog() {
    auto path = Mod::get()->getResourcesDir() / "translations/levels.json";
    auto fileResult = file::readString(path);
    if (!fileResult) {
        log::warn("No se pudo leer levels.json desde los recursos del mod.");
        return false;
    }
    auto parsed = matjson::parse(fileResult.unwrap());
    if (!parsed) {
        log::warn("JSON de niveles no valido: {}", parsed.unwrapErr());
        return false;
    }
    auto root = parsed.unwrap();
    auto loadGroup = [this, &root](char const* group,
            std::unordered_map<std::string, std::string>& destination) {
        auto entries = root[group].asArray();
        if (!entries) return;
        for (auto const& entry : entries.unwrap()) {
            auto original = readString(entry, "original");
            auto translated = readString(entry, "translated");
            if (!original.empty() && !translated.empty())
                destination[normalize(original)] = translated;
        }
    };
    loadGroup("official", m_officialLevels);
    loadGroup("famous", m_famousLevels);
    return !m_officialLevels.empty() || !m_famousLevels.empty();
}

bool TranslationEngine::isEnabled(Category category) const {
    char const* key = nullptr;
    switch (category) {
        case Category::MainMenu: key = "translate-main-menu"; break;
        case Category::Settings: key = "translate-settings"; break;
        case Category::Editor: key = "translate-editor"; break;
        case Category::Achievements: key = "translate-achievements"; break;
        case Category::Messages: key = "translate-messages"; break;
        case Category::GeodeMenu: key = "translate-geode-menu"; break;
        case Category::GeodeMods: key = "translate-geode-mods"; break;
        case Category::OfficialLevels: key = "translate-official-levels"; break;
        case Category::FamousLevels: key = "translate-famous-levels"; break;
        case Category::CommunityLevels: key = "translate-community-levels"; break;
        case Category::ObjectNames: key = "translate-object-names"; break;
    }
    return key && Mod::get()->getSettingValue<bool>(key);
}

std::string TranslationEngine::translateKey(std::string_view key, Category category) const {
    if (!m_loaded || !isEnabled(category)) return std::string(key);
    auto found = m_byKey.find(normalize(key));
    return found == m_byKey.end() ? std::string(key) : found->second;
}

std::string TranslationEngine::translateText(std::string_view original, Category category) const {
    if (!m_loaded || !isEnabled(category)) return std::string(original);
    auto found = m_bySource.find(normalize(original));
    return found == m_bySource.end() ? std::string(original) : found->second;
}

// Conservado para llamadas de compatibilidad; las pantallas usan ahora
// translateText con una categoría concreta desde sus propios hooks.
std::string TranslationEngine::translateUI(std::string_view original) const {
    constexpr Category categories[] = {
        Category::MainMenu, Category::Settings, Category::Editor,
        Category::Achievements, Category::Messages, Category::GeodeMenu,
        Category::GeodeMods, Category::ObjectNames
    };
    for (auto category : categories) {
        auto translated = translateText(original, category);
        if (translated != original) return translated;
    }
    return std::string(original);
}

std::string TranslationEngine::translateLevel(std::string_view originalName, Category category) const {
    if (!m_loaded || !isEnabled(category)) return std::string(originalName);
    auto catalog = category == Category::OfficialLevels ? &m_officialLevels :
                   category == Category::FamousLevels ? &m_famousLevels : nullptr;
    if (!catalog) return std::string(originalName);
    auto found = catalog->find(normalize(originalName));
    return found == catalog->end() ? std::string(originalName) : found->second;
}

std::string TranslationEngine::translateAnyLevel(std::string_view originalName) const {
    auto official = translateLevel(originalName, Category::OfficialLevels);
    if (official != originalName) return official;
    return translateLevel(originalName, Category::FamousLevels);
}
} // namespace gdes
