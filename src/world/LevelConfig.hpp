#pragma once
#include <string>

struct LevelConfig {
    int         level;
    std::string bgPath;
    bool        operator==(int lvl) const { return level == lvl; }
};

inline LevelConfig getLevelConfig(int level) {
    int l = (level < 1) ? 1 : (level > 3 ? 3 : level);
    return { l, "data/Fondoak/Fondo" + std::to_string(l) + ".png" };
}
