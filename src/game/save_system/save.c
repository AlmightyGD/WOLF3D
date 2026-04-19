/*
** EPITECH PROJECT, 2025
** Wolf3d
** File description:
** Permits to save the current state of the game
*/
#include "../include/game.h"

int save_game(map_feat_t *map_feat, const char *filename)
{
    FILE *file = map_feat->info_file;

    if (!map_feat || !map_feat->map
        || map_feat->width <= 0 || map_feat->height <= 0)
        return 0;
    if (!file) {
	printf("yo");
        return 0;
    }
    fprintf(file, "height : %d\n", map_feat->height);
    fprintf(file, "width : %d\n", map_feat->width);
    for (int i = 0; i < map_feat->height; i++)
        fprintf(file, "%s\n", map_feat->map[i]);
    //fclose(file);
    return 1;
}
