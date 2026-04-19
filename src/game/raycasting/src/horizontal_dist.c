/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Is a part of the DDA algorithm
*/

#include "../../include/game.h"

void hrz_up(sfVector2f *I, Player_t player, double ray_angle, sfVector2f *steps)
{
    sfBool Is_Right = (ray_angle < 90 || ray_angle > 270) ? sfTrue : sfFalse;
    double angle = (Is_Right) ? 360 - ray_angle : ray_angle - 180;
    double adj = 0;

    steps->x = (int)(TILE_SIZE / tan((double)RAD(angle)));
    I->y = (player.y - ((int)player.y % TILE_SIZE)) - 1;
    steps->y = -TILE_SIZE;
    adj = (player.y - I->y) / tan((double)RAD(angle)) * ((Is_Right) ? 1 : -1);
    I->x = player.x + adj;
    if (!Is_Right)
        steps->x *= -1;
}

void hrz_down(sfVector2f *I, Player_t player, double ray_angle, sfVector2f *steps)
{
    sfBool Is_Right = (ray_angle < 90 || ray_angle > 270) ? sfTrue : sfFalse;
    double angle = (Is_Right) ? ray_angle : 180 - ray_angle;
    double adj = 0;

    steps->x = (int)(TILE_SIZE / tan((double)RAD(angle)));
    I->y = (player.y - ((int)player.y % TILE_SIZE)) + 64;
    steps->y = TILE_SIZE;
    adj = ((TILE_SIZE - (int)player.y % TILE_SIZE)  / tan((double)RAD(angle))) * ((Is_Right) ? 1 : -1);
    I->x = player.x + adj;
    if (!Is_Right)
        steps->x *= -1;
}

sfVector2f hrz_intersection(Player_t player, double ray_angle)
{
    sfVector2f I = {0, 0};
    sfVector2f steps = {0, 0};
    sfBool Is_Up = (ray_angle > 0 && ray_angle < 180) ? sfFalse : sfTrue;
    sfVector2f err = {-84, -84};

    if (Is_Up)
        hrz_up(&I, player, ray_angle, &steps);
    else
        hrz_down(&I, player, ray_angle, &steps);
    while (!is_wall(I.x, I.y) && is_wall(I.x, I.y) != 84) {
        I.x += steps.x;
        I.y += steps.y;
    }
    return ((is_wall(I.x, I.y) == 84) ? err : I);
}
