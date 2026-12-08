#pragma once

using namespace::sf;

class TextureManager {
private:
    static std::unordered_map<std::string, Texture> textures;

public:
    TextureManager() = delete;

    static void initialize(const std::string& directory);
    static Texture& getTexture(const std::string& name);
    static void clear();
};