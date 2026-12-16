#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct EnemySaveEntry {
    uint8_t type = 0;   // 0 = Simple, 1 = Shooter, 2 = Boss
    float   x = 0.f, y = 0.f;
    int32_t hp = 0;
};

// Snapshot of a run in progress. The file format is written field by field,
// little-endian, so it does not depend on struct padding or the host CPU.
struct SaveData {
    uint8_t  level      = 1;
    int32_t  score      = 0;
    int32_t  hp         = 4;
    float    playerX    = 0.f, playerY = 0.f;
    int32_t  weaponMode = 0;
    std::vector<EnemySaveEntry> enemies;

    bool save(const std::string& path) const;

    // Returns false, and leaves *this unchanged, if the file is missing,
    // truncated, from another format version, or holds out-of-range values.
    bool load(const std::string& path);
};
