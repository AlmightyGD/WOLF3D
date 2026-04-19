/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** permits to setup the feats of the map
*/

#include "../include/game.h"

void wall_pos_part(map_feat_t *the_map, int x, int y)
{
    if (game_base.map_info->map[y][x] == '1') {
        the_map->wall_pos[the_map->nb_walls - 1].x = x * TILE_SIZE;
        the_map->wall_pos[the_map->nb_walls - 1].y = y * TILE_SIZE;
        the_map->wall_pos = reallocarray(the_map->wall_pos,
        the_map->nb_walls + 1, sizeof(sfVector2f));
        the_map->nb_walls++;
    }
}

void wall_pos(map_feat_t *the_map)
{
    the_map->wall_pos = (sfVector2f *)malloc(sizeof(sfVector2f));
    the_map->nb_walls = 1;
    for (int y = 0; y < the_map->height; y++)
        for (int x = 0; x < the_map->width; x++)
            wall_pos_part(the_map, x, y);
    the_map->nb_walls--;
}

void set_wall(map_feat_t *map_info, minimap_feat_t *minimap_feat, sfRenderWindow *window)
{
    sfVector2f origin = minimap_feat->norm_origin;
    sfVector2f scale = minimap_feat->norm_scale;
    
    if (minimap_feat->zoom) {
	origin = minimap_feat->zoom_origin;
	scale = minimap_feat->zoom_scale;
    }
    init_wall_feats(minimap_feat);
    mark_player_setup(minimap_feat, game_base.player);
    for (int i = 0; i < map_info->nb_walls; i++) {
        sfRectangleShape_setPosition(minimap_feat->walls,
	(sfVector2f){origin.x +
        map_info->wall_pos[i].x * scale.x,
	origin.y + map_info->wall_pos[i].y * scale.y});
        sfRenderWindow_drawRectangleShape(window,
        minimap_feat->walls, NULL);
    }
}
