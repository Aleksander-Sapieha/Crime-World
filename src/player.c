// File: Aleksander-Sapieha/Crime-World/src/player.c
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in player.hpp
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifdef __cplusplus
extern "C" {
#endif

// Standard includes and third-party includes
#include <string.h>
#include <stdio.h>
#include <sourceguy/print.h>

// Custom includes
#include "player.h"

// Initialize the player with default stats
// This function takes one argument: Player's name,
// and returns the player object
Player create_player(const char *name) {
    Player player;
    player.name = name != NULL ? strdup(name) : NULL;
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
    println("Player Info:");
    println("Name: ", player->name);
    println("Health:  ", player->health);
    println("Hunger: ", player->hunger);
    println("Money: ", player->money);
    println("Wanted: ", player->wanted ? "Yes" : "No");
    println("Days Survived: ", player->days_survived);
    println("Stamina: ", player->stamina);
}

#ifdef __cplusplus
}
#endif