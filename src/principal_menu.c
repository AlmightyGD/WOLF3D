/*
** EPITECH PROJECT, 2025
** principal_menu.c
** File description:
** principal_menu.c
*/

#include "../include/wolf3d.h"

void text(init_t *init, sfRenderWindow **window)
{
    sfVector2f scale = {2.6, 2.6};
    sfVector2f position = {830, 150};

    sfSprite_setTexture(init->sprite_logo, init->texture_logo, sfTrue);
    sfSprite_setScale(init->sprite_logo, scale);
    sfSprite_setPosition(init->sprite_logo, position);
    sfRenderWindow_drawSprite(*window, init->sprite_logo, NULL);
}

void start_button(sfRenderWindow **window, init_t *init)
{
    sfVector2f scale = {3.1, 3.1};

    sfSprite_setTexture(init->sprite, init->texture, sfTrue);
    sfSprite_setScale(init->sprite, scale);
    sfRenderWindow_drawSprite(*window, init->sprite, NULL);
    text(init, window);
}
