// File: Aleksander-Sapieha/Crime-World/src/player.h
// COPYRIGHT: Public domain
// PURPOSE: Create the player struct, and create functions defined in player.c
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Make sure the header is included one once
#ifndef _PLAYER_H
#define _PLAYER_H 1

#include "crime_bool.h"

// Define the Player type
typedef struct {
    char name[50];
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
Player create_player(const char *name);

// Print stats to the player
// This function takes one argument: A pointer to the player
void print_player_info(const Player *player);

#endif // _PLAYER_H

#ifdef __cplusplus
}
#endif // __cplusplus
