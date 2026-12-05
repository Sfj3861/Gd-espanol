#pragma once
#include <Geode/Geode.hpp>
#include <string>
#include <string_view>
#include <unordered_map>

namespace gdes {
enum class Category {
    MainMenu, Settings, Editor, Achievements, Messages,
    GeodeMenu, GeodeMods, OfficialLevels, FamousLevels,
    CommunityLevels, ObjectNames
};

class TranslationEngine {
public:
    static TranslationEngine& get();
    bool load();
    void reload();
    bool isEnabled(Category category) const;
    std::string translateKey(std::string_view key, Category category) const;
    std::string translateText(std::string_view original, Category category) const;
    std::string translateUI(std::string_view original) const;
    std::string translateLevel(std::string_view originalName, Category category) const;
    std::string translateAnyLevel(std::string_view originalName) const;
    bool isLoaded() const { return m_loaded; }

private:
    TranslationEngine() = default;
    bool loadInterfaceCatalog();
    bool loadLevelCatalog();
    static std::string normalize(std::string_view value);
    static std::string readString(matjson::Value const& object, char const* key);

    bool m_loaded = false;
    std::unordered_map<std::string, std::string> m_byKey;
    std::unordered_map<std::string, std::string> m_bySource;
    std::unordered_map<std::string, std::string> m_officialLevels;
    std::unordered_map<std::string, std::string> m_famousLevels;
};
} // namespace gdes
