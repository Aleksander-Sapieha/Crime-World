// File: Aleksander-Sapieha/Crime-World/src/main.c
// COPYRIGHT: Public domain
// PURPOSE: Define the main function, and the gamed logic
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Defined in assembly. Reads input from the user into a buffer.
// Parameters:
//   buffer - pointer to the buffer where input will be stored
//   size - size of the buffer


#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Standard includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom includes
#include "player.h"

static bool read_line(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return false;
    }

    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else if (!feof(stdin)) {
        int character;
        while ((character = getchar()) != '\n' && character != EOF) {
        }
        buffer[0] = '\0';
    }

    return true;
}

// Makes sure stats don't go above 100 or below 0
// This function takes a single argument: A pointer to the player
void clamp_stats(Player *player) {
    if (player->health < 0) player->health = 0;
    if (player->health > 100) player->health = 100;
    if (player->hunger < 0) player->hunger = 0;
    if (player->hunger > 100) player->hunger = 100;
    if (player->money < 0) player->money = 0;
    if (player->stamina < 0) player->stamina = 0;
    if (player->stamina > 100) player->stamina = 100;
}


// Main logic of the game
// This function takes no arguments
int main(int argc, char **argv) {
    char name[100];
    char input[16];
    // Main menu
    while (true) {
        puts("=== CRIME WORLD ===");
        puts("1. Play");
        puts("2. Quit");
        printf("> ");
        if (!read_line(input, sizeof(input))) {
            break;
        }
        if (strcmp(input, "1") == 0) { // If player chooses 1...
            if (argc > 1) {
                strncpy(name, argv[1], sizeof(name) - 1);
                name[sizeof(name) - 1] = '\0';
            } else {
                puts("What is your name?");
                printf("> "); // ...ask for his name...

                if (!read_line(name, sizeof(name))) {
                    break;
                }
                if (name[0] == '\0') {
                    puts("Please enter a name.");
                    continue;
                }
            }
            Player player = create_player(name); // ...initialize the player...
            while (true) {
                // ...and start the game!
                print_player_info(&player);
                puts("1. Eat");
                puts("2. Sleep");
                puts("3. Work");
                puts("4. Commit Crime");
                puts("5. Quit");
                printf("> ");
                if (!read_line(input, sizeof(input))) {
                    return EXIT_SUCCESS;
                }

                if (strcmp(input, "1") == 0) {
                    if (player.hunger <= 0) {
                        puts("You are not hungry.");
                        continue;
                    }
                    if (player.money < 5) {
                        puts("You don't have enough money to eat.");
                        continue;
                    }
                    player.hunger -= 10;
                    player.money -= 5;
                    clamp_stats(&player);
                }
                else if (strcmp(input, "2") == 0) {
                    if (player.stamina >= 100) {
                        puts("You are already fully rested.");
                        continue;
                    }
                    player.stamina += 20;
                    player.health += 10;
                    clamp_stats(&player);
                }
                else if (strcmp(input, "3") == 0) {
                    if (player.stamina < 10) {
                        puts("You are too tired to work.");
                        continue;
                    }
                    player.money += 1;
                    player.stamina -= 10;
                    clamp_stats(&player);
                }
                else if (strcmp(input, "4") == 0) {
                    if (player.stamina < 10) {
                        puts("You are too tired to commit a crime.");
                        continue;
                    }
                    player.wanted = true;
                    player.money += 50;
                    player.stamina -= 5;
                    clamp_stats(&player);
                }
                else if (strcmp(input, "5") == 0) {
                    break;
                } else {
                    puts("Please choose an option from 1 to 5.");
                    continue;
                }

                player.days_survived++;

                // Take away hunger and health each day.
                player.hunger += 5;
                player.health -= 2;
                clamp_stats(&player);

                if (player.wanted) {
                    puts("You are wanted by the police!");
                    if (rand() % 50 > 45) {
                        puts("The police have caught you. Game over.");
                        break;
                    }
                }
                if (player.health <= 0) {
                    puts("You have died. Game over.");
                    break;
                }
                if (player.hunger >= 100) {
                    puts("You have starved to death. Game over.");
                    break;
                }
                if (player.days_survived == 5 && player.wanted) {
                    puts("You start feeling like you're being watched.");
                    puts("Press enter to continue...");
                    if (!read_line(input, sizeof(input))) {
                        return EXIT_SUCCESS;
                    }
                }
                if (player.days_survived == 10 && player.wanted) {
                    puts("The police have caught you. Game over.");
                    break;
                }
                if (player.days_survived == 10 && !player.wanted) {
                    puts("You have survived for 10 days without getting caught. You feel safe.");
                    break;
                }
                if (player.days_survived == 15) {
                    puts("You have survived for 15 days. You feel accomplished.");
                    if (player.wanted) {
                        puts("However, you are still wanted by the police. Be careful.");
                    }
                    break;
                }
                if (player.days_survived == 20) {
                    puts("You have survived for 20 days. You feel like a true survivor.");
                    if (player.wanted) {
                        puts("However, you are still wanted by the police. Be careful.");
                    }
                    break;
                }
                if (player.days_survived == 30) {
                    puts("You have survived for 30 days. You win!");
                    break;
                }
            }

            break;
        }
        // If the player chose 2, quit the game
        else if (strcmp(input, "2") == 0) {
            break;
        } else {
            puts("Please choose 1 or 2.");
        }
    }
    // Exit successfully
    return EXIT_SUCCESS;
}

#ifdef __cplusplus
}
#endif // __cplusplus
