// File: Aleksander-Sapieha/Crime-World/src/player.c
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in player.h
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Standard includes
#include <string.h>
#include <stdio.h>

// Custom includes
#include "player.h"

// Initialize the player with default stats
// This function takes one argument: Player's name,
// and returns the player object
Player create_player(const char *name) {
    Player player;
    strncpy(player.name, name, sizeof(player.name) - 1);
    player.name[sizeof(player.name) - 1] = '\0'; // Ensure null-termination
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
    puts("Player Info:");
    printf("Name: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Hunger: %d\n", player->hunger);
    printf("Money: %d\n", player->money);
    printf("Wanted: %s\n", player->wanted ? "Yes" : "No");
    printf("Days Survived: %d\n", player->days_survived);
    printf("Stamina: %d\n", player->stamina);
}

#ifdef __cplusplus
}
#endif // __cplusplus
