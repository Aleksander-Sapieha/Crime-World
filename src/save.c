// File: Aleksander-Sapieha/Crime-World/src/save.c
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in save.hpp
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifdef __cplusplus
extern "C" {
#endif

// Standard includes and third-party includes
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define mkdir(path, mode) _mkdir(path)
#endif

// Custom includes
#include "save.h"

bool get_save_path(char **filename) {
#ifndef _WIN32
    const char *base = getenv("HOME");
    const char *variable = "HOME";
#else
    const char *base = getenv("APPDATA");
    const char *variable = "APPDATA";
#endif
if (base == NULL || *base == '\0') {
    printf("\033[1m"); // Set text style to bold
    fprintf(stderr, "Cannot locate save file: %s is not set.\n", variable);
    printf("\033[0m"); // Reset text style and color
    return false;
}
#ifndef _WIN32
    const char *suffix = "/.crime-world/save.dat";
#else
    const char *suffix = "\\Crime-World\\save.dat";
#endif
    size_t base_length = strlen(base);
    size_t suffix_length = strlen(suffix);
    if (base_length > SIZE_MAX - suffix_length - 1 ||
        (*filename = malloc(base_length + suffix_length + 1)) == NULL) {
        fprintf(stderr, "Failed to allocate save path.\n");
        return false;
    }
    memcpy(*filename, base, base_length);
    memcpy(*filename + base_length, suffix, suffix_length + 1);
    return true;
}

bool save_player(const Player *player, const char *filename) {
    char *parent = strdup(filename);
    if (parent == NULL) {
        fprintf(stderr, "Failed to allocate save directory path.\n");
        return false;
    }
    char *last_slash = strrchr(parent, '/');
    if (last_slash != NULL) {
        *last_slash = '\0';
    } else {
        last_slash = strrchr(parent, '\\');
        if (last_slash != NULL) {
            *last_slash = '\0';
        }
    }
    if (*parent != '\0') {
        if (mkdir(parent, 0755) != 0 && errno != EEXIST) {
            printf("\033[41m"); // Set text color to red
            printf("\033[1m"); // Set text style to bold
            fprintf(stderr, "Failed to create save directory: %s\n", strerror(errno));
            printf("\033[0m"); // Reset text style and color
            free(parent);
            return false;
        }
    }
    free(parent);

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("\033[41m"); // Set text color to red
        printf("\033[1m"); // Set text style to bold
        fprintf(stderr, "Failed to open file for saving: %s\n", filename);
        printf("\033[0m"); // Reset text style and color
        return false;
    }
    fprintf(file, "CRIME_WORLD_SAVE 1\n");
    fputc('"', file);
    for (const char *p = player->name; *p != '\0'; p++) {
        if (*p == '"' || *p == '\\') {
            fputc('\\', file);
        }
        fputc(*p, file);
    }
    fprintf(file, "\"\n%d %d %d %d %d %d\n", player->health, player->hunger, player->money,
            player->wanted ? 1 : 0, player->days_survived, player->stamina);

    bool write_failed = ferror(file);
    if (fclose(file) != 0 || write_failed) {
        printf("\033[41m"); // Set text color to red
        printf("\033[1m"); // Set text style to bold
        fprintf(stderr, "Failed to write save file: %s\n", filename);
        printf("\033[0m"); // Reset text style and color
        return false;
    }
    return true;
}

static char *read_player_name(FILE *file) {
    size_t length = 0;
    size_t capacity = 32;
    char *name = malloc(capacity);
    if (name == NULL) {
        fprintf(stderr, "Failed to allocate player name.\n");
        return NULL;
    }

    int c;
    do {
        c = fgetc(file);
    } while (c != EOF && isspace((unsigned char)c));
    bool quoted = c == '"';
    if (quoted) {
        c = fgetc(file);
    }
    while (c != EOF && (quoted ? c != '"' : !isspace((unsigned char)c))) {
        if (quoted && c == '\\') {
            c = fgetc(file);
            if (c == EOF) break;
        }
        if (length == capacity - 1) {
            if (capacity > SIZE_MAX / 2) {
                fprintf(stderr, "Player name is too long.\n");
                free(name);
                return NULL;
            }
            capacity *= 2;
            char *larger = realloc(name, capacity);
            if (larger == NULL) {
                fprintf(stderr, "Failed to allocate player name.\n");
                free(name);
                return NULL;
            }
            name = larger;
        }
        name[length++] = (char)c;
        c = fgetc(file);
    }
    if (c == EOF) {
        free(name);
        return NULL;
    }
    name[length] = '\0';
    return name;
}

bool load_player(Player *player, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("\033[41m"); // Set text color to red
        printf("\033[1m"); // Set text style to bold
        fprintf(stderr, "Failed to open file for loading: %s\n", filename);
        printf("\033[0m"); // Reset text style and color
        return false;
    }

    char magic[32] = {'\0'};
    int version;
    int wanted;
    Player loaded = {0};
    if (fscanf(file, "%31s %d", magic, &version) != 2 || strcmp(magic, "CRIME_WORLD_SAVE") != 0 || version != 1 ||
        (loaded.name = read_player_name(file)) == NULL ||
        fscanf(file, "%d %d %d %d %d %d", &loaded.health, &loaded.hunger, &loaded.money,
               &wanted, &loaded.days_survived, &loaded.stamina) != 6 ||
        (wanted != 0 && wanted != 1) ||
        loaded.health < 0 || loaded.health > 100 ||
        loaded.hunger < 0 || loaded.hunger > 100 ||
        loaded.money < 0 || loaded.days_survived < 0 ||
        loaded.stamina < 0 || loaded.stamina > 100) {
        printf("\033[41m"); // Set text color to red
        printf("\033[1m"); // Set text style to bold
        fprintf(stderr, "Invalid or unsupported save file: %s\n", filename);
        printf("\033[0m"); // Reset text style and color
        free(loaded.name);
        fclose(file);
        return false;
    }
    int c;
    do {
        c = fgetc(file);
    } while (c != EOF && isspace((unsigned char)c));
    if (c != EOF || ferror(file)) {
        printf("\033[41m"); // Set text color to red
        printf("\033[1m"); // Set text style to bold
        fprintf(stderr, "Invalid or unsupported save file: %s\n", filename);
        printf("\033[0m"); // Reset text style and color
        free(loaded.name);
        fclose(file);
        return false;
    }
    loaded.wanted = wanted == 1;
    *player = loaded;
    fclose(file);
    return true;
}

#ifdef __cplusplus
}
#endif