// File: Aleksander-Sapieha/Crime-World/src/save.hpp
// COPYRIGHT: Public domain
// PURPOSE: Define functions for saving and loading player data
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifdef __cplusplus
extern "C" {
#endif

// Make sure the header is included only once
#pragma once

// Standard includes
#include <string.h>

// Custom includes
#include "player.h"

// Function declarations for saving and loading player data
bool get_save_path(char **filename);

bool save_player(const Player *player, const char *filename);

bool load_player(Player *player, const char *filename);

#ifdef __cplusplus
}
#endif