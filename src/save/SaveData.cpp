#include "SaveData.hpp"
#include <fstream>

bool SaveData::save(const std::string& path) const {
    std::ofstream f(path, std::ios::binary);
    if (!f) return false;

    f.write(reinterpret_cast<const char*>(&magic),      sizeof(magic));
    f.write(reinterpret_cast<const char*>(&level),      sizeof(level));
    f.write(reinterpret_cast<const char*>(&score),      sizeof(score));
    f.write(reinterpret_cast<const char*>(&hp),         sizeof(hp));
    f.write(reinterpret_cast<const char*>(&playerX),    sizeof(playerX));
    f.write(reinterpret_cast<const char*>(&playerY),    sizeof(playerY));
    f.write(reinterpret_cast<const char*>(&weaponMode), sizeof(weaponMode));

    uint32_t count = static_cast<uint32_t>(enemies.size());
    f.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (auto& e : enemies)
        f.write(reinterpret_cast<const char*>(&e), sizeof(EnemySaveEntry));

    return f.good();
}

bool SaveData::load(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;

    uint32_t m = 0;
    f.read(reinterpret_cast<char*>(&m), sizeof(m));
    if (m != 0x53574152u) return false;   // wrong magic

    magic = m;
    f.read(reinterpret_cast<char*>(&level),      sizeof(level));
    f.read(reinterpret_cast<char*>(&score),      sizeof(score));
    f.read(reinterpret_cast<char*>(&hp),         sizeof(hp));
    f.read(reinterpret_cast<char*>(&playerX),    sizeof(playerX));
    f.read(reinterpret_cast<char*>(&playerY),    sizeof(playerY));
    f.read(reinterpret_cast<char*>(&weaponMode), sizeof(weaponMode));

    uint32_t count = 0;
    f.read(reinterpret_cast<char*>(&count), sizeof(count));
    enemies.resize(count);
    for (auto& e : enemies)
        f.read(reinterpret_cast<char*>(&e), sizeof(EnemySaveEntry));

    return f.good();
}
