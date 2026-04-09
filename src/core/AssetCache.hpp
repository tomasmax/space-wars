#pragma once
#include <string>
#include <unordered_map>
#include "raylib.h"

// Loads and caches all game textures. Owns the GPU memory.
// All textures must be loaded AFTER InitWindow().
class AssetCache {
public:
    // Returns a stable pointer to the cached Texture2D.
    // Loads from disk the first time; subsequent calls return the cached copy.
    Texture2D* load(const std::string& path);

    void unloadAll();

    ~AssetCache() { unloadAll(); }

private:
    std::unordered_map<std::string, Texture2D> textures_;
};
