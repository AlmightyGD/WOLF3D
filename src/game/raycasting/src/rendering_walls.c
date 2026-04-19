/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Render wallls
*/

#include "../../include/game.h"

void render_wall_column(sfRenderWindow *window, int column,
    float wall_height, int hit)
{
    sfRectangleShape *ray = game_base.ray;
    sfIntRect rect = {hit, 0, 1, TILE_SIZE};
    sfTexture *txt = sfTexture_createFromFile("src/game/ressources/sqblwall.png", NULL);

    sfRectangleShape_setTextureRect(ray, rect);
    sfRectangleShape_setTexture(ray, txt, sfFalse);
    sfRectangleShape_setPosition(ray, (sfVector2f){column,
    (game_base.win_info.window_size.y / 2) - (wall_height / 2)});
    sfRectangleShape_setSize(ray, (sfVector2f){1, wall_height});
    sfRectangleShape_setTexture(ray, txt, sfFalse);
    sfRenderWindow_drawRectangleShape(window, ray, NULL);
    sfTexture_destroy(txt);
}
