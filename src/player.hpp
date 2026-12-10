// File: Aleksander-Sapieha/Crime-World/src/player.h
// COPYRIGHT: Public domain
// PURPOSE: Create the player struct, and create functions defined in player.cpp
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifndef __cplusplus
#error This file requires a C++ compiler.
#endif

// Make sure the header is included only once
#pragma once

// Standard includes
#include <string>

// Define the Player type
typedef struct {
    std::string name;
    int health;
    int hunger;
    int money;
    bool wanted;
    int days_survived;
    int stamina;
} Player;


// Initialize the player with default stats
// This function takes one argument: Player's name,
// and returns the player object
Player create_player(std::string name);

// Print stats to the player
// This function takes one argument: A pointer to the player
void print_player_info(const Player *player);
