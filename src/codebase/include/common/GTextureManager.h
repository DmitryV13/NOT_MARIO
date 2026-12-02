#pragma once

using namespace::sf;

class GTextureManager {
private:
    static std::unordered_map<std::string, Texture> textures;

public:
    GTextureManager() = delete;

    static void initialize(const std::string& directory);
    static Texture& getTexture(const std::string& name);
    static void clear();
};