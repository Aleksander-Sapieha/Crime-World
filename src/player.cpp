// File: Aleksander-Sapieha/Crime-World/src/player.cpp
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in player.hpp
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifndef __cplusplus
#error This file requires a C++ compiler.
#endif

// Standard includes
#include <string>
#include <iostream>
#include <print>

// Custom includes
#include "player.hpp"

// Initialize the player with default stats
// This function takes one argument: Player's name,
// and returns the player object
Player create_player(std::string name) {
    Player player;
    player.name = name;
    player.health = 100;
    player.hunger = 0;
    player.money = 0;
    player.wanted = false;
    player.days_survived = 0;
    player.stamina = 90; // Initialize stamina to 90
    return player;
}

// Print stats to the player
// This function takes one argument: A pointer to the player
void print_player_info(const Player *player) {
    std::println("Player Info:");
    std::println("Name: {0}", player->name);
    std::println("Health: {0} ", std::to_string(player->health));
    std::println("Hunger: {0}", std::to_string(player->hunger));
    std::println("Money: {0}", std::to_string(player->money));
    std::println("Wanted: {0}", std::string(player->wanted ? "Yes" : "No"));
    std::println("Days Survived: {0}", std::to_string(player->days_survived));
    std::println("Stamina: {0}", std::to_string(player->stamina));
}

