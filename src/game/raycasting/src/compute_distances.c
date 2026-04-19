/*
** EPITECH PROJECT, 2025
** WOLFD
** File description:
** Compute distances
*/

#include "../../include/game.h"

double compute_dist(sfVector2f start, sfVector2f end)
{
    return sqrt(pow(end.x - start.x, 2) + pow(end.y - start.y, 2));
}
