// File: Aleksander-Sapieha/Crime-World/src/player.c
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in player.h
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include "player.h"

#include "crime_bool.h"
#include "crime_str.h"
#include "crime_io.h"

// Initialize the player with default stats
// This function takes one argument: Player's name,
// and returns the player object
Player create_player(const char *name) {
    Player player;
    _strcpy(player.name, name);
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
    char buffer[12]; // Buffer to hold string representation of integers
    write("Player Info:\n");
    write("Name: ");
    write(player->name);
    write("\nHealth: ");
    itob(player->health, buffer);
    write(buffer);
    write("\nHunger: ");
    itob(player->hunger, buffer);
    write(buffer);
    write("\nMoney: ");
    itob(player->money, buffer);
    write(buffer);
    write("\nWanted: ");
    write(player->wanted ? "Yes" : "No");
    write("\nDays Survived: ");
    itob(player->days_survived, buffer);
    write(buffer);
    write("\nStamina: ");
    itob(player->stamina, buffer);
    write(buffer);
    write("\n");
}

#ifdef __cplusplus
}
#endif // __cplusplus
