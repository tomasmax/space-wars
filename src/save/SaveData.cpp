#include "SaveData.hpp"
#include "../core/Constants.hpp"
#include <cstring>
#include <fstream>
#include <utility>

namespace {

constexpr uint32_t kMagic      = 0x53574152u;  // "SWAR"
constexpr uint32_t kVersion    = 2;
constexpr uint32_t kMaxEnemies = 1024;         // a level spawns 61
constexpr uint32_t kMaxEnemyType = 2;          // Boss

void putU32(std::ostream& out, uint32_t v) {
    const char b[4] = {
        static_cast<char>(v & 0xFF),
        static_cast<char>((v >> 8) & 0xFF),
        static_cast<char>((v >> 16) & 0xFF),
        static_cast<char>((v >> 24) & 0xFF),
    };
    out.write(b, 4);
}

bool getU32(std::istream& in, uint32_t& v) {
    unsigned char b[4];
    if (!in.read(reinterpret_cast<char*>(b), 4)) return false;
    v = static_cast<uint32_t>(b[0])
      | (static_cast<uint32_t>(b[1]) << 8)
      | (static_cast<uint32_t>(b[2]) << 16)
      | (static_cast<uint32_t>(b[3]) << 24);
    return true;
}

void putI32(std::ostream& out, int32_t v) { putU32(out, static_cast<uint32_t>(v)); }

bool getI32(std::istream& in, int32_t& v) {
    uint32_t u = 0;
    if (!getU32(in, u)) return false;
    v = static_cast<int32_t>(u);
    return true;
}

void putF32(std::ostream& out, float f) {
    uint32_t u = 0;
    std::memcpy(&u, &f, sizeof u);
    putU32(out, u);
}

bool getF32(std::istream& in, float& f) {
    uint32_t u = 0;
    if (!getU32(in, u)) return false;
    std::memcpy(&f, &u, sizeof f);
    return true;
}

}  // namespace

bool SaveData::save(const std::string& path) const {
    if (enemies.size() > kMaxEnemies) return false;

    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) return false;

    putU32(out, kMagic);
    putU32(out, kVersion);
    putU32(out, level);
    putI32(out, score);
    putI32(out, hp);
    putF32(out, playerX);
    putF32(out, playerY);
    putI32(out, weaponMode);
    putU32(out, static_cast<uint32_t>(enemies.size()));
    for (const auto& e : enemies) {
        putU32(out, e.type);
        putF32(out, e.x);
        putF32(out, e.y);
        putI32(out, e.hp);
    }

    out.close();
    return static_cast<bool>(out);
}

bool SaveData::load(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;

    SaveData d;
    uint32_t magic = 0, version = 0, level32 = 0, count = 0, type = 0;

    if (!getU32(in, magic)   || magic != kMagic)     return false;
    if (!getU32(in, version) || version != kVersion) return false;
    if (!getU32(in, level32) || level32 < 1 || level32 > static_cast<uint32_t>(LAST_LEVEL))
        return false;
    if (!getI32(in, d.score) || d.score < 0) return false;
    if (!getI32(in, d.hp) || d.hp < 0 || d.hp > PLAYER_MAX_HP) return false;
    if (!getF32(in, d.playerX) || !getF32(in, d.playerY)) return false;
    if (!getI32(in, d.weaponMode) || d.weaponMode < 0 || d.weaponMode > 1) return false;
    if (!getU32(in, count) || count > kMaxEnemies) return false;

    d.level = static_cast<uint8_t>(level32);
    d.enemies.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        EnemySaveEntry e;
        if (!getU32(in, type) || type > kMaxEnemyType) return false;
        e.type = static_cast<uint8_t>(type);
        if (!getF32(in, e.x) || !getF32(in, e.y)) return false;
        if (!getI32(in, e.hp) || e.hp < 0) return false;
        d.enemies.push_back(e);
    }

    *this = std::move(d);
    return true;
}
