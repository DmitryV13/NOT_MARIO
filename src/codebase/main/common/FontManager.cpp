#include "stdafx.h"
#include "common/FontManager.h"

using namespace std;
namespace fs = std::filesystem;

unordered_map<string, Font> FontManager::fonts;

void FontManager::initialize(const string& directory) {
    clear();
    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        cerr << "FontManager: invalid directory: " << directory << endl;
        return;
    }

    for (const auto& entry : fs::recursive_directory_iterator(directory)) {
        if (!entry.is_regular_file())
            continue;

        if (entry.path().extension() != ".ttf")
            continue;

        string name = fs::relative(entry.path(), directory)
            .replace_extension()
            .generic_string();

        sf::Font font;

        if (!font.openFromFile(entry.path().string())) {
            cerr << "FontManager: couldn't load font: "
                << entry.path() << endl;
            continue;
        }

        if (!fonts.emplace(name, std::move(font)).second) {
            cerr << "FontManager: duplicate texture name: "
                << name << endl;
        }
    }
}

Font& FontManager::getFont(const string& name) {
    auto it = fonts.find(name);

    if (it == fonts.end()) {
        throw std::runtime_error(
            "FontManager: texture not found: " + name
        );
    }

    return it->second;
}

void FontManager::clear() {
    fonts.clear();
}