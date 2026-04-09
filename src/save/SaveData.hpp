#pragma once
#include <vector>
#include <cstdint>
#include <string>

struct EnemySaveEntry {
    uint8_t type;   // 0=Simple, 1=Shooter, 2=Boss
    float   x, y;
    int32_t hp;
};

struct SaveData {
    uint32_t magic   = 0x53574152u;  // "SWAR"
    uint8_t  level   = 1;
    int32_t  score   = 0;
    int32_t  hp      = 4;
    float    playerX = 0.f, playerY = 0.f;
    int32_t  weaponMode = 0;
    std::vector<EnemySaveEntry> enemies;

    bool save(const std::string& path) const;
    bool load(const std::string& path);
};
