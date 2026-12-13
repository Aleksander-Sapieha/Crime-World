// File: Aleksander-Sapieha/Crime-World/src/save.cpp
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in save.hpp
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Check for C++ compiler
#ifdef __cplusplus
extern "C" {

#endif

// Standard includes and third-party includes
#include <sourceguy/print.h>
#include <sourceguy/terminal.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>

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
    if (base == nullptr || *base == '\0') {
        set_color(TERMINAL_COLOR_RED);
        set_text_style(TERMINAL_TEXT_BOLD);
        errorln("Cannot locate save file: ", variable, " is not set.");
        set_color(TERMINAL_COLOR_DEFAULT);
        set_text_style(TERMINAL_TEXT_DEFAULT);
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
        errorln("Failed to allocate save path.");
        return false;
    }
    memcpy(*filename, base, base_length);
    memcpy(*filename + base_length, suffix, suffix_length + 1);
    return true;
}

bool save_player(const Player *player, const char *filename) {
    char *parent = strdup(filename);
    if (parent == NULL) {
        errorln("Failed to allocate save directory path.");
        return false;
    }
    char *last_slash = strrchr(parent, '/');
    if (last_slash != nullptr) {
        *last_slash = '\0';
    } else {
        last_slash = strrchr(parent, '\\');
        if (last_slash != nullptr) {
            *last_slash = '\0';
        }
    }
    if (*parent != '\0') {
        if (mkdir(parent, 0755) != 0 && errno != EEXIST) {
            set_color(TERMINAL_COLOR_RED);
            set_text_style(TERMINAL_TEXT_BOLD);
            errorln("Failed to create save directory: ", strerror(errno));
            set_color(TERMINAL_COLOR_DEFAULT);
            set_text_style(TERMINAL_TEXT_DEFAULT);
            free(parent);
            return false;
        }
    }
    free(parent);

    FILE *file = fopen(filename, "w");
    if (file == nullptr) {
        set_color(TERMINAL_COLOR_RED);
        set_text_style(TERMINAL_TEXT_BOLD);
        errorln("Failed to open file for saving: ", filename);
        set_color(TERMINAL_COLOR_DEFAULT);
        set_text_style(TERMINAL_TEXT_DEFAULT);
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
        set_color(TERMINAL_COLOR_RED);
        set_text_style(TERMINAL_TEXT_BOLD);
        errorln("Failed to write save file: ", filename);
        set_color(TERMINAL_COLOR_DEFAULT);
        set_text_style(TERMINAL_TEXT_DEFAULT);
        return false;
    }
    return true;
}

static char *read_player_name(FILE *file) {
    size_t length = 0;
    size_t capacity = 32;
    char *name = malloc(capacity);
    if (name == NULL) {
        errorln("Failed to allocate player name.");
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
                errorln("Player name is too long.");
                free(name);
                return NULL;
            }
            capacity *= 2;
            char *larger = realloc(name, capacity);
            if (larger == NULL) {
                errorln("Failed to allocate player name.");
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
    if (file == nullptr) {
        set_color(TERMINAL_COLOR_RED);
        set_text_style(TERMINAL_TEXT_BOLD);
        errorln("Failed to open file for loading: ", filename);
        set_color(TERMINAL_COLOR_DEFAULT);
        set_text_style(TERMINAL_TEXT_DEFAULT);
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
        set_color(TERMINAL_COLOR_RED);
        set_text_style(TERMINAL_TEXT_BOLD);
        errorln("Invalid or unsupported save file: ", filename);
        set_color(TERMINAL_COLOR_DEFAULT);
        set_text_style(TERMINAL_TEXT_DEFAULT);
        free(loaded.name);
        fclose(file);
        return false;
    }
    int c;
    do {
        c = fgetc(file);
    } while (c != EOF && isspace((unsigned char)c));
    if (c != EOF || ferror(file)) {
        set_color(TERMINAL_COLOR_RED);
        set_text_style(TERMINAL_TEXT_BOLD);
        errorln("Invalid or unsupported save file: ", filename);
        set_color(TERMINAL_COLOR_DEFAULT);
        set_text_style(TERMINAL_TEXT_DEFAULT);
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