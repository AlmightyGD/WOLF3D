/*
** EPITECH PROJECT, 2025
** save system
** File description:
** save system
*/

#ifndef SAVE_SYSTEM_H
    #define SAVE_SYSTEM_H
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include "../../include/game.h"

map_feat_t *load_game(char *filename);
int save_game(map_feat_t *map_feat, const char *filename);
#endif
