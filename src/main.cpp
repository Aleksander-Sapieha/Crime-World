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
#include <cstdlib>
#include <string>
#include <utility>
#include <sourceguy/print.hpp>
#include <sourceguy/terminal.hpp>
#include <sourceguy/input.hpp>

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

bool parse_choice(const std::string &input, int &choice) {
    try {
        size_t parsed;
        choice = std::stoi(input, &parsed);
        return parsed == input.size();
    }
    catch (const std::invalid_argument &) {
        return false;
    }
    catch (const std::out_of_range &) {
        return false;
    }
}

// Main logic of the game
// This function takes command line arguments and starts the game loop
int main(int argc, char **argv) {
    std::string name;
    std::string input;
    int choice;

    // Main menu
    while (true) {
        terminal::clear_terminal();
        terminal::set_text_style(TERMINAL_TEXT_BOLD);
        print::println("=== CRIME WORLD ===");
        terminal::set_text_style(TERMINAL_TEXT_DEFAULT);
        print::println("1. Play");
        print::println("2. Quit");
        input = input::get_input("> ");
        if (parse_choice(input, choice) && std::cmp_equal(choice, 1)) { // If player chooses 1...
            std::string save_path;
            if (!get_save_path(save_path)) {
                return EXIT_FAILURE;
            }
            std::error_code error;
            bool save_exists = std::filesystem::exists(save_path, error);
            if (error) {
                terminal::set_color(TERMINAL_COLOR_RED);
                terminal::set_text_style(TERMINAL_TEXT_BOLD);
                print::errorln("Failed to check save file: ", error.message());
                terminal::set_color(TERMINAL_COLOR_DEFAULT);
                terminal::set_text_style(TERMINAL_TEXT_DEFAULT);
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
                    print::println("What is your name?");
                    name = input::get_input("> "); // ...ask for his name...

                }
                player = create_player(name); // ...initialize the player...
            }
            while (true) {
                // ...and start the game!
                terminal::clear_terminal();
                print_player_info(&player);
                if (!save_player(&player, save_path)) {
                    return EXIT_FAILURE;
                }
                print::println("1. Eat");
                print::println("2. Sleep");
                print::println("3. Work");
                print::println("4. Commit Crime");
                print::println("5. Quit");
                input = input::get_input("> ");

                if (parse_choice(input, choice) && std::cmp_equal(choice, 1)) {
                    if (player.hunger <= 0) {
                        print::println("You are not hungry.");
                        continue;
                    }
                    if (std::cmp_less(player.money, 5)) {
                        print::println("You don't have enough money to eat.");
                        continue;
                    }
                    player.hunger -= 10;
                    player.money -= 5;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, choice) && std::cmp_equal(choice, 2)) {
                    if (player.stamina >= 100) {
                        print::println("You are already fully rested.");
                        continue;
                    }
                    player.stamina += 20;
                    player.health += 10;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, choice) && std::cmp_equal(choice, 3)) {
                    if (player.stamina < 10) {
                        print::println("You are too tired to work.");
                        continue;
                    }
                    player.money += 1;
                    player.stamina -= 10;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, choice) && std::cmp_equal(choice, 4)) {
                    if (player.stamina < 10) {
                        print::println("You are too tired to commit a crime.");
                        continue;
                    }
                    player.wanted = true;
                    player.money += 50;
                    player.stamina -= 5;
                    clamp_stats(&player);
                }
                else if (parse_choice(input, choice) && std::cmp_equal(choice, 5)) {
                    break;
                } else {
                    print::println("Please choose an option from 1 to 5.");
                    continue;
                }

                player.days_survived++;

                // Take away hunger and health each day.
                player.hunger += 5;
                player.health -= 2;
                clamp_stats(&player);

                if (player.wanted) {
                    print::println("You are wanted by the police!");
                    if (rand() % 50 > 45) {
                        print::println("The police have caught you. Game over.");
                        break;
                    }
                }
                if (std::cmp_less(player.health, 1)) {
                    print::println("You have died. Game over.");
                    break;
                }
                if (std::cmp_greater_equal(player.hunger, 100)) {
                    print::println("You have starved to death. Game over.");
                    break;
                }
                if (std::cmp_equal(player.days_survived, 5) && player.wanted) {
                    print::println("You start feeling like you're being watched.");
                    print::println("Press enter to continue...");
                    std::cin.get();
                }
                if (std::cmp_equal(player.days_survived, 10) && player.wanted) {
                    print::println("The police have caught you. Game over.");
                    break;
                }
                if (std::cmp_equal(player.days_survived, 10) && !player.wanted) {
                    print::println("You have survived for 10 days without getting caught. You feel safe.");
                }
                if (std::cmp_equal(player.days_survived, 15)) {
                    print::println("You have survived for 15 days. You feel accomplished.");
                    if (player.wanted) {
                        print::println("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (std::cmp_equal(player.days_survived, 20)) {
                    print::println("You have survived for 20 days. You feel like a true survivor.");
                    if (player.wanted) {
                        print::println("However, you are still wanted by the police. Be careful.");
                    }
                }
                if (std::cmp_equal(player.days_survived, 30)) {
                    print::println("You have survived for 30 days. You win!");
                    print::println("Press enter to exit...");
                    std::cin.get();
                    break;
                }
            }

            break;
        }
        // If the player chose 2, quit the game
        else if (parse_choice(input, choice) && std::cmp_equal(choice, 2)) {
            break;
        } else {
            print::println("Please choose 1 or 2.");
        }
    }
    // Exit successfully
    return EXIT_SUCCESS;
}
