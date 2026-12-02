#pragma once

using namespace::sf;

class FontManager {
private:
    static std::unordered_map<std::string, Font> fonts;

public:
    FontManager() = delete;

    static void initialize(const std::string& directory);
    static Font& getFont(const std::string& name);
    static void clear();
};