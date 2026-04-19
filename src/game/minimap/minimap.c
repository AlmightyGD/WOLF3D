/*
** EPITECH PROJECT, 2025
** minimap
** File description:
** minimap
*/

#include "../include/game.h"

void init_wall_feats(minimap_feat_t *minimap_feat)
{
    double tile = (minimap_feat->zoom) ?
    minimap_feat->tile_size_zoom : minimap_feat->tile_size_norm;

    sfRectangleShape_setSize(minimap_feat->walls,
    (sfVector2f){tile, tile});
    sfRectangleShape_setFillColor(minimap_feat->walls, sfWhite);
    sfRectangleShape_setOutlineColor(minimap_feat->walls, sfBlack);
}

void mark_player_setup(minimap_feat_t *minimap, Player_t player)
{
    sfVector2f p_mark_pos = {0, 0};
    float tile =
    (minimap->zoom) ? minimap->tile_size_zoom / 256 :
    minimap->tile_size_norm / 256;

    p_mark_pos = 
    mini_to_map((sfVector2f){player.x, player.y}, minimap, sfTrue); 
    sfSprite_setScale(minimap->p_marker_spt, (sfVector2f){tile, tile});
    sfSprite_setPosition(minimap->p_marker_spt, p_mark_pos);
    sfSprite_setRotation(minimap->p_marker_spt, player.angle);
}

void minimap_set_up_ressources(minimap_feat_t *minimap)
{
    minimap->norm_txt =
    sfTexture_createFromFile("src/game/minimap/ressources/minimap.png", NULL);
    minimap->norm_spt = sfSprite_create();
    minimap->zoom_txt =
    sfTexture_createFromFile("src/game/minimap/ressources/minimap_zoom.png", NULL);
    minimap->zoom_spt = sfSprite_create();
    minimap->p_marker_txt =
    sfTexture_createFromFile("src/game/minimap/ressources/player_marker.png", NULL);
    minimap->p_marker_spt = sfSprite_create();
    minimap->walls = sfRectangleShape_create();
    minimap->fov = sfVertexArray_create();
    sfSprite_setTexture(minimap->norm_spt, minimap->norm_txt, sfTrue);
    sfSprite_setTexture(minimap->zoom_spt, minimap->zoom_txt, sfTrue);
    sfSprite_setTexture(minimap->p_marker_spt, minimap->p_marker_txt, sfTrue);
    sfSprite_setOrigin(minimap->norm_spt, (sfVector2f){128, 128});
    sfSprite_setOrigin(minimap->zoom_spt, (sfVector2f){256, 256});
    sfSprite_setOrigin(minimap->p_marker_spt, (sfVector2f){128, 128});
    sfSprite_setPosition(minimap->norm_spt, minimap->norm_pos);
    sfSprite_setPosition(minimap->zoom_spt, minimap->zoom_pos);
    minimap->to_draw = minimap->norm_spt;
}

void minimap_set_up_data(minimap_feat_t *minimap,
    sfVector2u win_size, map_feat_t map)
{
    minimap->zoom = sfFalse;
    minimap->hide = sfFalse;
    minimap->norm_scale =
    (sfVector2f){248 / (double)(TILE_SIZE * map.width),
    248 / (double)(TILE_SIZE * map.height)};
    minimap->zoom_scale =
    (sfVector2f){496 / (double)(TILE_SIZE * map.width),
    494 / (double)(TILE_SIZE * map.height)};
    minimap->tile_size_norm = TILE_SIZE * minimap->norm_scale.x;
    minimap->tile_size_zoom = TILE_SIZE * minimap->zoom_scale.x;
    minimap->zoom_pos = (sfVector2f){win_size.x / 2, win_size.y / 2};
    minimap->norm_pos = (sfVector2f){153, 153};
    minimap->norm_origin =
    (sfVector2f){minimap->norm_pos.x - 124,
    minimap->norm_pos.y - 124};
    minimap->zoom_origin =
    (sfVector2f){minimap->zoom_pos.x - 248,
    minimap->zoom_pos.y - 248};
}

void minimap_set_up(minimap_feat_t *minimap,
    sfVector2u win_size, map_feat_t map)
{
    minimap_set_up_data(minimap, win_size, map);
    minimap_set_up_ressources(minimap);
    init_wall_feats(minimap);
    mark_player_setup(minimap, game_base.player);
}
