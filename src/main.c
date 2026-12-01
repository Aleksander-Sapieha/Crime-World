extern long read_input(char *buffer, long size);

#include "crime_io.h"
#include "crime_bool.h"
#include "player.h"
#include "crime_time.h"
#include "crime_random.h"
#include "crime_lib.h"

void clamp_stats(Player *player) {
    if (player->health < 0) player->health = 0;
    if (player->health > 100) player->health = 100;
    if (player->hunger < 0) player->hunger = 0;
    if (player->hunger > 100) player->hunger = 100;
    if (player->money < 0) player->money = 0;
    if (player->stamina < 0) player->stamina = 0;
    if (player->stamina > 100) player->stamina = 100;
}

int crime_main(){
    char input[2];
    while (true){
        write("=== CRIME WORLD ===\n");
        write("1. Play\n");
        write("2. Quit\n");
        write("> ");
        size_t input_size = 2;
        long choice = read_input(input, input_size);
        if (choice > 0 && input[choice - 1] == '\n') {
            input[choice - 1] = '\0';
        }
        if (input[0] == '1') {
            write("What is your name?\n> ");
            char name[100];
            size_t name_size = sizeof(name);
            choice = read_input(name, name_size);
            if (choice > 0 && name[choice - 1] == '\n') {
                name[choice - 1] = '\0';
            }
            Player player = create_player(name);
            while(true){
                player.hunger += 5;
                player.health -= 2;
                clamp_stats(&player);
                if (player.wanted) {
                    write("You are wanted by the police!\n");
                    if(random_int(1, 50, current_time()) > 45) {
                        write("The police have caught you. Game over.\n");
                        break;
                    }
                }
                if (player.health <= 0) {
                    write("You have died. Game over.\n");
                    break;
                }
                if (player.hunger >= 100) {
                    write("You have starved to death. Game over.\n");
                    break;
                }
                if (player.days_survived == 5 && player.wanted) {
                    write("You start feeling like you're being watched.\n");
                    write("Press enter to continue...\n");
                    char input[2];
                    size_t input_size = sizeof(input);
                    read_input(input, input_size); // Wait for user input
                }
                if (player.days_survived == 10 && player.wanted) {
                    write("The police have caught you. Game over.\n");
                    break;
                }
                if (player.days_survived == 10 && !player.wanted) {
                    write("You have survived for 10 days without getting caught. You feel safe.\n");
                    break;
                }
                if (player.days_survived == 15) {
                    write("You have survived for 15 days. You feel accomplished.\n");
                    if (player.wanted) {
                        write("However, you are still wanted by the police. Be careful.\n");
                    }
                    break;
                }
                if (player.days_survived == 20) {
                    write("You have survived for 20 days. You feel like a true survivor.\n");
                    if (player.wanted) {
                        write("However, you are still wanted by the police. Be careful.\n");
                    }
                    break;
                }
                if (player.days_survived == 30) {
                    write("You have survived for 30 days. You win!\n");
                    break;
                }
                print_player_info(&player);
                write("1. Eat\n");
                write("2. Sleep\n");
                write("3. work\n");
                write("4. Commit Crime\n");
                write("5. Quit\n");
                write("> ");
                size_t input_size = 2;
                choice = read_input(input, input_size);
                if (choice > 0 && input[choice - 1] == '\n') {
                    input[choice - 1] = '\0';
                }
                if (input[0] == '1') {
                    if (player.hunger <= 0) {
                        write("You are not hungry.\n");
                        continue;
                    }
                    if (player.money < 5) {
                        write("You don't have enough money to eat.\n");
                        continue;
                    }
                    player.hunger -= 10;
                    player.money -= 5;
                    clamp_stats(&player);


                }
                else if (input[0] == '2') {
                    if (player.stamina >= 100) {
                        write("You are already fully rested.\n");
                        continue;
                    }
                    player.stamina += 20;
                    player.health += 10;
                    clamp_stats(&player);

                }
                else if (input[0] == '3') {
                    if (player.stamina < 10) {
                        write("You are too tired to work.\n");
                        continue;
                    }
                    player.money += 1;
                    player.stamina -= 10;
                    clamp_stats(&player);

                }
                else if (input[0] == '4') {
                    if (player.stamina < 10) {
                        write("You are too tired to commit a crime.\n");
                        continue;
                    }
                    player.wanted = true;
                    player.money += 50;
                    player.stamina -= 5;
                    clamp_stats(&player);

                }
                else if (input[0] == '5') {
                    break;
                }
                player.days_survived++;
            }

            break;
        }
        else if (input[0] == '2') {
            break;
        }
    }
    return 0;
}
