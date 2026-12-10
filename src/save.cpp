// File: Aleksander-Sapieha/Crime-World/src/save.cpp
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in save.hpp
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifndef __cplusplus
#error This file requires a C++ compiler.
#endif

// Standard includes
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <utility>

// Custom includes
#include "save.hpp"

bool get_save_path(std::string &filename) {
#ifndef _WIN32
    const char *base = std::getenv("HOME");
    const char *variable = "HOME";
#else
    const char *base = std::getenv("APPDATA");
    const char *variable = "APPDATA";
#endif
    if (base == nullptr || *base == '\0') {
        std::cerr << "Cannot locate save file: " << variable << " is not set." << std::endl;
        return false;
    }
#ifndef _WIN32
    filename = (std::filesystem::path(base) / "share" / ".crime-world" / "save.dat").string();
#else
    filename = (std::filesystem::path(base) / ".crime-world" / "save.dat").string();
#endif
    return true;
}

bool save_player(const Player *player, const std::string &filename) {
    const auto parent = std::filesystem::path(filename).parent_path();
    std::error_code error;
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, error);
    }
    if (error) {
        std::cerr << "Failed to create save directory: " << error.message() << std::endl;
        return false;
    }

    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Failed to open file for saving: " << filename << std::endl;
        return false;
    }
    file << "CRIME_WORLD_SAVE 1\n"
         << std::quoted(player->name) << '\n'
         << player->health << ' ' << player->hunger << ' ' << player->money << ' '
         << player->wanted << ' ' << player->days_survived << ' ' << player->stamina << '\n';
    file.close();
    if (!file) {
        std::cerr << "Failed to write save file: " << filename << std::endl;
        return false;
    }
    return true;
}

bool load_player(Player &player, const std::string &filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Failed to open file for loading: " << filename << std::endl;
        return false;
    }

    std::string magic;
    int version;
    int wanted;
    Player loaded{};
    if (!(file >> magic >> version) || magic != "CRIME_WORLD_SAVE" || version != 1 ||
        !(file >> std::quoted(loaded.name) >> loaded.health >> loaded.hunger >> loaded.money
          >> wanted >> loaded.days_survived >> loaded.stamina) ||
        (wanted != 0 && wanted != 1) ||
        loaded.health < 0 || loaded.health > 100 ||
        loaded.hunger < 0 || loaded.hunger > 100 ||
        loaded.money < 0 || loaded.days_survived < 0 ||
        loaded.stamina < 0 || loaded.stamina > 100) {
        std::cerr << "Invalid or unsupported save file: " << filename << std::endl;
        return false;
    }
    file >> std::ws;
    if (file.bad() || !file.eof()) {
        std::cerr << "Invalid or unsupported save file: " << filename << std::endl;
        return false;
    }
    loaded.wanted = wanted == 1;
    player = std::move(loaded);
    return true;
}
