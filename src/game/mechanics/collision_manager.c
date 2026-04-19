/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Contains the functions that permits to check the collisions
*/

#include "../include/game.h"

int is_wall(int x, int y)
{
    if (y / TILE_SIZE > (game_base.map_info->height - 1) ||
	x < 0 || y < 0 ||
	x / TILE_SIZE > (game_base.map_info->width - 1))
        return 84;
    return (game_base.map_info->map[(int)(y / TILE_SIZE)]
    [(int)(x / TILE_SIZE)] == '1');
}
