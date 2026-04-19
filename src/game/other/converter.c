/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Permits to convert the data from the minimap to the real map and vice versa
*/

#include "../include/game.h"
#include <math.h>

sfVector2f mini_to_map(sfVector2f coord,
    minimap_feat_t *minimap, sfBool revert)
{
    sfVector2f conv = {-1, -1};
    sfVector2f origin;
    sfVector2f scale;

    origin = (minimap->zoom) ? minimap->zoom_origin : minimap->norm_origin;
    scale = (minimap->zoom) ? minimap->zoom_scale : minimap->norm_scale;
    if (revert == sfFalse) {
	conv.x = (coord.x - origin.x) / scale.x;
	conv.y = (coord.y - origin.y) / scale.y;
    } else {
	conv.x = (origin.x + coord.x * scale.x);
	conv.y = (origin.y + coord.y * scale.y);
    }
    return conv;
}
