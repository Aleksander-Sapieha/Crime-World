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
#include <sourceguy/print.h>
#include <sourceguy/terminal.h>
#include <sourceguy/input.h>

// Custom includes
#include "player.h"
#include "save.h"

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
        set_text_style(TERMINAL_TEXT_BOLD);
        println("=== CRIME WORLD ===");
        set_text_style(TERMINAL_TEXT_DEFAULT);
        println("1. Play");
        println("2. Quit");
        println("3. Credits");
        input = get_input("> ");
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
                    println("What is your name?");
                    name = get_input("> "); // ...ask for his name...

                }
                player = create_player(name); // ...initialize the player...
                if (player.name == NULL) {
                    set_color(TERMINAL_COLOR_RED);
                    set_text_style(TERMINAL_TEXT_BOLD);
                    errorln("Failed to create player.");
                    set_color(TERMINAL_COLOR_DEFAULT);
                    set_text_style(TERMINAL_TEXT_DEFAULT);
                    free(save_path);
                    return EXIT_FAILURE;
                }
            }
            while (true) {
                // ...and start the game!
                clear_terminal();
                print_player_info(&player);
                println("");
                if (!save_player(&player, save_path)) {
                    free(player.name);
                    free(save_path);
                    return EXIT_FAILURE;
                }
                println("1. Eat");
                println("2. Sleep");
                println("3. Work");
                println("4. Commit Crime");
                println("5. Quit");
                input = get_input("> ");

                if (parse_choice(input, &choice) && choice == 1) {
                    if (player.hunger <= 0) {
                        println("You are not hungry.");
                        continue;
                    }
                    if (player.money < 5) {
                        println("You don't have enough money to eat.");
                        continue;
                    }
                    player.hunger -= 10;
                    player.money -= 5;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, &choice) && choice == 2) {
                    if (player.stamina >= 100) {
                        println("You are already fully rested.");
                        continue;
                    }
                    player.stamina += 20;
                    player.health += 10;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, &choice) && choice == 3) {
                    if (player.stamina < 10) {
                        println("You are too tired to work.");
                        continue;
                    }
                    player.money += 1;
                    player.stamina -= 10;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, &choice) && choice == 4) {
                    if (player.stamina < 10) {
                        println("You are too tired to commit a crime.");
                        continue;
                    }
                    player.wanted = true;
                    player.money += 50;
                    player.stamina -= 5;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, &choice) && choice == 5) {
                    free(player.name);
                    free(save_path);
                    break;
                } else {
                    println("Please choose an option from 1 to 5.");
                    continue;
                }

                player.days_survived++;

                // Take away hunger and health each day.
                player.hunger += 5;
                player.health -= 2;
                clamp_stats(&player);

                if (player.wanted) {
                    println("You are wanted by the police!");
                    if (rand() % 50 > 45) {
                        println("The police have caught you. Game over.");
                        break;
                    }
                }
                if (player.health < 1) {
                    println("You have died. Game over.");
                    break;
                }
                if (player.hunger >= 100) {
                    println("You have starved to death. Game over.");
                    break;
                }
                if (player.days_survived == 5 && player.wanted) {
                    println("You start feeling like you're being watched.");
                    println("Press enter to continue...");
                    scanf("%*c");
                }
                if (player.days_survived == 10 && player.wanted) {
                    println("The police have caught you. Game over.");
                    break;
                }
                if (player.days_survived == 10 && !player.wanted) {
                    println("You have survived for 10 days without getting caught. You feel safe.");
                }
                if (player.days_survived == 15) {
                    println("You have survived for 15 days. You feel accomplished.");
                    if (player.wanted) {
                        println("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (player.days_survived == 20) {
                    println("You have survived for 20 days. You feel like a true survivor.");
                    if (player.wanted) {
                        println("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (player.days_survived == 30) {
                    println("You have survived for 30 days. You win!");
                    println("Press enter to exit...");
                    scanf("%*c");
                    break;
                }
            }

            break;
        }
        else if (parse_choice(input, &choice) && choice == 3) { // If player chooses 3...
            clear_terminal();
            println("=== CREDITS ===");
            println("Crime World developed by Aleksander Sapieha.");
            println("Press Enter to return to the main menu.");
            get_input("");
        }
        // If the player chose 2, quit the game
        else if (parse_choice(input, &choice) && choice == 2) {
            break;
        } else {
            println("Please choose 1, 2, or 3.");
        }
    }
    // Exit successfully
    return 0;
}

#ifdef __cplusplus
}
#endif
