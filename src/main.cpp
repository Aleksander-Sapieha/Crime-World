// File: Aleksander-Sapieha/Crime-World/src/main.cpp
// COPYRIGHT: Public domain
// PURPOSE: Define the main function, and the game logic
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Defined in assembly. Reads input from the user into a buffer.
// Parameters:
//   buffer - pointer to the buffer where input will be stored
//   size - size of the buffer

// Standard includes
#include <iostream>
#include <cstdlib>

// Custom includes
#include "player.hpp"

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
    std::string name;
    std::string input;
    // Main menu
    while (true) {
        std::cout << "=== CRIME WORLD ===" << std::endl;
        std::cout << "1. Play" << std::endl;
        std::cout << "2. Quit" << std::endl;
        std::cout << "> ";
        std::cin >> input;
        if (input == "1") { // If player chooses 1...
            if (argc > 1) {
                name = argv[1];
            } else {
                std::cout << "What is your name?" << std::endl;
                std::cout << "> "; // ...ask for his name...

                std::cin >> name;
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
                std::cin >> input;

                if (input == "1") {
                    if (player.hunger <= 0) {
                        std::cout << "You are not hungry." << std::endl;
                        continue;
                    }
                    if (player.money < 5) {
                        std::cout << "You don't have enough money to eat." << std::endl;
                        continue;
                    }
                    player.hunger -= 10;
                    player.money -= 5;
                    clamp_stats(&player);
                }
                else if (input == "2") {
                    if (player.stamina >= 100) {
                        std::cout << "You are already fully rested." << std::endl;
                        continue;
                    }
                    player.stamina += 20;
                    player.health += 10;
                    clamp_stats(&player);
                }
                else if (input == "3") {
                    if (player.stamina < 10) {
                        std::cout << "You are too tired to work." << std::endl;
                        continue;
                    }
                    player.money += 1;
                    player.stamina -= 10;
                    clamp_stats(&player);
                }
                else if (input == "4") {
                    if (player.stamina < 10) {
                        std::cout << "You are too tired to commit a crime." << std::endl;
                        continue;
                    }
                    player.wanted = true;
                    player.money += 50;
                    player.stamina -= 5;
                    clamp_stats(&player);
                }
                else if (input == "5") {
                    break;
                } else {
                    std::cout << "Please choose an option from 1 to 5." << std::endl;
                    continue;
                }

                player.days_survived++;

                // Take away hunger and health each day.
                player.hunger += 5;
                player.health -= 2;
                clamp_stats(&player);

                if (player.wanted) {
                    std::cout << "You are wanted by the police!" << std::endl;
                    if (rand() % 50 > 45) {
                        std::cout << "The police have caught you. Game over." << std::endl;
                        break;
                    }
                }
                if (player.health <= 0) {
                    std::cout << "You have died. Game over." << std::endl;
                    break;
                }
                if (player.hunger >= 100) {
                    std::cout << "You have starved to death. Game over." << std::endl;
                    break;
                }
                if (player.days_survived == 5 && player.wanted) {
                    std::cout << "You start feeling like you're being watched." << std::endl;
                    std::cout << "Press enter to continue..." << std::endl;
                    std::cin.get();
                }
                if (player.days_survived == 10 && player.wanted) {
                    std::cout << "The police have caught you. Game over." << std::endl;
                    break;
                }
                if (player.days_survived == 10 && !player.wanted) {
                    std::cout << "You have survived for 10 days without getting caught. You feel safe." << std::endl;
                }
                if (player.days_survived == 15) {
                    std::cout << "You have survived for 15 days. You feel accomplished." << std::endl;
                    if (player.wanted) {
                        std::cout << "However, you are still wanted by the police. Be careful." << std::endl;
                    }
                }
                if (player.days_survived == 20) {
                    std::cout << "You have survived for 20 days. You feel like a true survivor." << std::endl;
                    if (player.wanted) {
                        std::cout << "However, you are still wanted by the police. Be careful." << std::endl;
                    }
                }
                if (player.days_survived == 30) {
                    std::cout << "You have survived for 30 days. You win!" << std::endl;
                    std::cout << "Press enter to exit..." << std::endl;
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
            std::cout << "Please choose 1 or 2." << std::endl;
        }
    }
    // Exit successfully
    return EXIT_SUCCESS;
}
