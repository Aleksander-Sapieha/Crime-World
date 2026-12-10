// File: Aleksander-Sapieha/Crime-World/src/save.hpp
// COPYRIGHT: Public domain
// PURPOSE: Define functions for saving and loading player data
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifndef __cplusplus
#error This file requires a C++ compiler.
#endif

// Make sure the header is included only once
#pragma once

// Standard includes
#include <string>

// Custom includes
#include "player.hpp"

// Function declarations for saving and loading player data
bool get_save_path(std::string &filename);

bool save_player(const Player *player, const std::string &filename);

bool load_player(Player &player, const std::string &filename);