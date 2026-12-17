// File: Aleksander-Sapieha/Crime-World/src/main.c
// COPYRIGHT: Public domain
// PURPOSE: Define the main function, and the game logic
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifdef __cplusplus
extern "C" {
#endif

#define TERMINAL_H_IMPLEMENTATION

// Standard includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Custom includes
#include "player.h"
#include "save.h"

void clear_terminal() {
    printf("\033[2J\033[H");
}

bool file_exists(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return true;
    }
    return false;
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

bool parse_choice(const char *input, int *choice) {
    char *end;

    if (input == NULL || *input == '\0') {
        return false;
    }

    errno = 0;
    long parsed = strtol(input, &end, 10);
    if (errno == ERANGE || end == input || *end != '\0') {
        return false;
    }
    if (parsed < 0 || parsed > 2147483647L) {
        return false;
    }

    *choice = (int)parsed;
    return true;
}

// Main logic of the game
// This function takes command line arguments and starts the game loop
int main(int argc, char **argv) {
    char *name;
    char *input;
    int choice;
    char *save_path;

    // Main menu
    while (true) {
        clear_terminal();
        printf("\033[1m");
        puts("=== CRIME WORLD ===");
        printf("\033[0m"); // Reset text style after the title
        puts("1. Play");
        puts("2. Quit");
        puts("3. Credits");
        char input_buffer[32];
        scanf("%31s", input_buffer);
        input = input_buffer;
        if (parse_choice(input, &choice) && choice == 1) { // If player chooses 1...
            if (!get_save_path(&save_path)) {
                return EXIT_FAILURE;
            }
            bool save_exists = file_exists(save_path);
            Player player;
            if (save_exists) {
                if (!load_player(&player, save_path)) {
                    free(save_path);
                    return EXIT_FAILURE;
                }
            }
            else{
                if (argc > 1) {
                    name = argv[1];
                } else {
                    puts("What is your name?");
                    scanf("%31s", input_buffer);
                    name = input_buffer; // ...ask for his name...

                }
                player = create_player(name); // ...initialize the player...
                if (player.name == NULL) {
                    printf("\033[41m"); // Set text color to red
                    printf("\033[1m");  // Set text style to bold
                    fprintf(stderr, "Failed to create player.\n");
                    printf("\033[0m"); // Reset text style and color
                    free(save_path);
                    return EXIT_FAILURE;
                }
            }
            while (true) {
                // ...and start the game!
                clear_terminal();
                print_player_info(&player);
                puts("");
                if (!save_player(&player, save_path)) {
                    free(player.name);
                    free(save_path);
                    return EXIT_FAILURE;
                }
                puts("1. Eat");
                puts("2. Sleep");
                puts("3. Work");
                puts("4. Commit Crime");
                puts("5. Quit");
                scanf("%31s", input_buffer);

                if (parse_choice(input_buffer, &choice) && choice == 1) {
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
                else if (parse_choice(input_buffer, &choice) && choice == 2) {
                    if (player.stamina >= 100) {
                        puts("You are already fully rested.");
                        continue;
                    }
                    player.stamina += 20;
                    player.health += 10;
                    clamp_stats(&player);
                }
                else if (parse_choice(input_buffer, &choice) && choice == 3) {
                    if (player.stamina < 10) {
                        puts("You are too tired to work.");
                        continue;
                    }
                    player.money += 1;
                    player.stamina -= 10;
                    clamp_stats(&player);
                }
                else if (parse_choice(input_buffer, &choice) && choice == 4) {
                    if (player.stamina < 10) {
                        puts("You are too tired to commit a crime.");
                        continue;
                    }
                    player.wanted = true;
                    player.money += 50;
                    player.stamina -= 5;
                    clamp_stats(&player);
                }
                else if (parse_choice(input_buffer, &choice) && choice == 5) {
                    free(player.name);
                    free(save_path);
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
                if (player.health < 1) {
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
                    scanf("%*c");
                }
                if (player.days_survived == 10 && player.wanted) {
                    puts("The police have caught you. Game over.");
                    break;
                }
                if (player.days_survived == 10 && !player.wanted) {
                    puts("You have survived for 10 days without getting caught. You feel safe.");
                }
                if (player.days_survived == 15) {
                    puts("You have survived for 15 days. You feel accomplished.");
                    if (player.wanted) {
                        puts("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (player.days_survived == 20) {
                    puts("You have survived for 20 days. You feel like a true survivor.");
                    if (player.wanted) {
                        puts("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (player.days_survived == 30) {
                    puts("You have survived for 30 days. You win!");
                    puts("Press enter to exit...");
                    scanf("%*c");
                    break;
                }
            }

            break;
        }
        else if (parse_choice(input, &choice) && choice == 3) { // If player chooses 3...
            clear_terminal();
            puts("=== CREDITS ===");
            puts("Crime World developed by Aleksander Sapieha.");
            puts("Press Enter to return to the main menu.");
            getchar();
        }
        // If the player chose 2, quit the game
        else if (parse_choice(input, &choice) && choice == 2) {
            break;
        } else {
            puts("Please choose 1, 2, or 3.");
        }
    }
    // Exit successfully
    return 0;
}

#ifdef __cplusplus
}
#endif
