#ifndef _PLAYER_H
#define _PLAYER_H 1

#include "crime_bool.h"

typedef struct {
    char name[50];
    int health;
    int hunger;
    int money;
    _bool wanted;
    int days_survived;
    int stamina;
} Player;

Player create_player(const char *name);

void print_player_info(const Player *player);

#endif // _PLAYER_H