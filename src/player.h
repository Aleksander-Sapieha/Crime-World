// File: Aleksander-Sapieha/Crime-World/src/player.h
// COPYRIGHT: Public domain
// PURPOSE: Create the player struct, and create functions defined in player.c
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Make sure the header is included one once
#ifndef _PLAYER_H
#define _PLAYER_H 1

#include "crime_bool.h"
typedef struct {
    char name[50];
    int health;
    int hunger;
    int money;
    bool wanted;
    int days_survived;
    int stamina;
} Player;

Player create_player(const char *name);

void print_player_info(const Player *player);

#endif // _PLAYER_H
