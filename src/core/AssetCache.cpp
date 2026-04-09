#include "AssetCache.hpp"
#include <cstdio>

Texture2D* AssetCache::load(const std::string& path) {
    auto it = textures_.find(path);
    if (it != textures_.end())
        return &it->second;

    Texture2D tex = LoadTexture(path.c_str());
    if (tex.id == 0) {
        printf("WARNING: AssetCache could not load: %s\n", path.c_str());
        Image img = GenImageColor(1, 1, BLACK);
        tex = LoadTextureFromImage(img);
        UnloadImage(img);
    }

    textures_.emplace(path, tex);
    return &textures_.at(path);
}

void AssetCache::unloadAll() {
    for (auto& [path, tex] : textures_)
        UnloadTexture(tex);
    textures_.clear();
}
