/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Permits to find the lenght of a ray using the DDA
*/


#include "../../include/game.h"

void vrt_right(sfVector2f *I, Player_t player, double ray_angle, sfVector2f *steps)
{
    sfBool Is_Up = (ray_angle > 0 && ray_angle < 180) ? sfFalse : sfTrue;
    double angle = (Is_Up) ? 360 - ray_angle : ray_angle;
    double opp = 0;

    I->x = (player.x - ((int)player.x % TILE_SIZE)) + 64;
    steps->x = TILE_SIZE;
    steps->y = (int)(TILE_SIZE * tan((double)RAD((angle))));
    opp = tan((double)RAD(angle)) * (TILE_SIZE - ((int)player.x % TILE_SIZE));
    I->y = player.y + ((Is_Up) ? -1 * opp : opp);
    if (Is_Up)
        steps->y *= -1;
}

void vrt_left(sfVector2f *I, Player_t player, double ray_angle, sfVector2f *steps)
{
    sfBool Is_Up = (ray_angle > 0 && ray_angle < 180) ? sfFalse : sfTrue;
    double angle = (Is_Up) ? ray_angle - 180 : 180 - ray_angle;
    double opp = 0;

    I->x = (player.x - ((int)player.x % TILE_SIZE)) - 1;
    steps->x = -TILE_SIZE;
    steps->y = (int)(TILE_SIZE * tan((double)RAD((angle))));
    opp = (tan((double)RAD((angle))) * (((int)player.x % TILE_SIZE)));
    I->y = player.y + ((Is_Up) ? -opp : opp);
    if (Is_Up)
        steps->y *= -1;
}

sfVector2f vrt_intersection(Player_t player, double ray_angle)
{
    sfVector2f I = {0, 0};
    sfVector2f steps = {0, 0};
    sfBool Is_Right = (ray_angle < 90 || ray_angle > 270) ? sfTrue : sfFalse;
    sfVector2f err = {-84, -84};

    if (Is_Right)
        vrt_right(&I, player, ray_angle, &steps);
    else
        vrt_left(&I, player, ray_angle, &steps);
    while (!is_wall(I.x, I.y) && is_wall(I.x, I.y) != 84) {
        I.x += steps.x;
        I.y += steps.y;
    }
    return (is_wall(I.x, I.y) == 84) ? err : I;
}
