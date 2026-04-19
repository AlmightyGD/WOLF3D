/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Permits to destroy the ressources of the minimap
*/

#include "../include/game.h"

void minimap_tear_down(minimap_feat_t *minimap)
{
    sfTexture_destroy(minimap->p_marker_txt);
    sfSprite_destroy(minimap->p_marker_spt);
    sfTexture_destroy(minimap->norm_txt);
    sfSprite_destroy(minimap->norm_spt);
    sfTexture_destroy(minimap->zoom_txt);
    sfSprite_destroy(minimap->zoom_spt);
    sfRectangleShape_destroy(minimap->walls);
    sfVertexArray_destroy(minimap->fov);
}
