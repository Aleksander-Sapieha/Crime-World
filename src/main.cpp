// File: Aleksander-Sapieha/Crime-World/src/main.cpp
// COPYRIGHT: Public domain
// PURPOSE: Define the main function, and the game logic
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifndef __cplusplus
#error This file requires a C++ compiler.
#endif

// Standard includes
#include <iostream>
#include <filesystem>
#include <print>
#include <cstdlib>
#include <string>
#include <utility>

// Custom includes
#include "player.hpp"
#include "save.hpp"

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
// This function takes command line arguments and starts the game loop
int main(int argc, char **argv) {
    std::string name;
    std::string input;
    // Main menu
    while (true) {
        std::println("=== CRIME WORLD ===");
        std::println("1. Play");
        std::println("2. Quit");
        std::print("> ");
        std::cin >> input;
        if (std::cmp_equal(std::stoi(input), 1)) { // If player chooses 1...
            std::string save_path;
            if (!get_save_path(save_path)) {
                return EXIT_FAILURE;
            }
            std::error_code error;
            bool save_exists = std::filesystem::exists(save_path, error);
            if (error) {
                std::cerr << "Failed to check save file: " << error.message() << std::endl;
                return EXIT_FAILURE;
            }
            Player player;
            if (save_exists) {
                if (!load_player(player, save_path)) {
                    return EXIT_FAILURE;
                }
            }
            else{
                if (argc > 1) {
                    name = argv[1];
                } else {
                    std::println("What is your name?");
                    std::print("> "); // ...ask for his name...

                    std::cin >> name;
                }
                player = create_player(name); // ...initialize the player...
            }
            while (true) {
                // ...and start the game!
                print_player_info(&player);
                if (!save_player(&player, save_path)) {
                    return EXIT_FAILURE;
                }
                std::println("1. Eat");
                std::println("2. Sleep");
                std::println("3. Work");
                std::println("4. Commit Crime");
                std::println("5. Quit");
                std::print("> ");
                std::cin >> input;

                if (std::cmp_equal(std::stoi(input), 1)) {
                    if (player.hunger <= 0) {
                        std::println("You are not hungry.");
                        continue;
                    }
                    if (std::cmp_less(player.money, 5)) {
                        std::println("You don't have enough money to eat.");
                        continue;
                    }
                    player.hunger -= 10;
                    player.money -= 5;
                    clamp_stats(&player);
                }
                else if (std::cmp_equal(std::stoi(input), 2)) {
                    if (player.stamina >= 100) {
                        std::println("You are already fully rested.");
                        continue;
                    }
                    player.stamina += 20;
                    player.health += 10;
                    clamp_stats(&player);
                }
                else if (std::cmp_equal(std::stoi(input),3)) {
                    if (player.stamina < 10) {
                        std::println("You are too tired to work.");
                        continue;
                    }
                    player.money += 1;
                    player.stamina -= 10;
                    clamp_stats(&player);
                }
                else if (std::cmp_equal(std::stoi(input), 4)) {
                    if (player.stamina < 10) {
                        std::println("You are too tired to commit a crime.");
                        continue;
                    }
                    player.wanted = true;
                    player.money += 50;
                    player.stamina -= 5;
                    clamp_stats(&player);
                }
                else if (std::cmp_equal(std::stoi(input), 5)) {
                    break;
                } else {
                    std::println("Please choose an option from 1 to 5.");
                    continue;
                }

                player.days_survived++;

                // Take away hunger and health each day.
                player.hunger += 5;
                player.health -= 2;
                clamp_stats(&player);

                if (player.wanted) {
                    std::println("You are wanted by the police!");
                    if (rand() % 50 > 45) {
                        std::println("The police have caught you. Game over.");
                        break;
                    }
                }
                if (std::cmp_less(player.health, 1)) {
                    std::println("You have died. Game over.");
                    break;
                }
                if (std::cmp_greater_equal(player.hunger, 100)) {
                    std::println("You have starved to death. Game over.");
                    break;
                }
                if (std::cmp_equal(player.days_survived, 5) && player.wanted) {
                    std::println("You start feeling like you're being watched.");
                    std::println("Press enter to continue...");
                    std::cin.get();
                }
                if (std::cmp_equal(player.days_survived, 10) && player.wanted) {
                    std::println("The police have caught you. Game over.");
                    break;
                }
                if (std::cmp_equal(player.days_survived, 10) && !player.wanted) {
                    std::println("You have survived for 10 days without getting caught. You feel safe.");
                }
                if (std::cmp_equal(player.days_survived, 15)) {
                    std::println("You have survived for 15 days. You feel accomplished.");
                    if (player.wanted) {
                        std::println("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (std::cmp_equal(player.days_survived, 20)) {
                    std::println("You have survived for 20 days. You feel like a true survivor.");
                    if (player.wanted) {
                        std::println("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (std::cmp_equal(player.days_survived, 30)) {
                    std::println("You have survived for 30 days. You win!");
                    std::println("Press enter to exit...");
                    std::cin.get();
                    break;
                }
            }

            break;
        }
        // If the player chose 2, quit the game
        else if (input == "2") {
            break;
        } else {
            std::println("Please choose 1 or 2.");
        }
    }
    // Exit successfully
    return EXIT_SUCCESS;
}
