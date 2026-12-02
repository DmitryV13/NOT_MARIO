#include "stdafx.h"
#include "common/GTextureManager.h"

using namespace std;
namespace fs = std::filesystem;

unordered_map<string, Texture> GTextureManager::textures;

void GTextureManager::initialize(const string& directory) {
    clear();
    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        cerr << "TextureManager: invalid directory: " << directory << endl;
        return;
    }

    for (const auto& entry : fs::recursive_directory_iterator(directory)) {
        if (!entry.is_regular_file())
            continue;

        if (entry.path().extension() != ".png")
            continue;

        string name = fs::relative(entry.path(), directory)
            .replace_extension()
            .generic_string();

        sf::Texture texture;

        if (!texture.loadFromFile(entry.path().string())) {
            cerr << "TextureManager: couldn't load texture: "
                << entry.path() << endl;
            continue;
        }

        if (!textures.emplace(name, std::move(texture)).second) {
            cerr << "TextureManager: duplicate texture name: "
                << name << endl;
        }
    }
}

Texture& GTextureManager::getTexture(const string& name) {
    auto it = textures.find(name);

    if (it == textures.end()) {
        throw std::runtime_error(
            "TextureManager: texture not found: " + name
        );
    }

    return it->second;
}

void GTextureManager::clear() {
    textures.clear();
}