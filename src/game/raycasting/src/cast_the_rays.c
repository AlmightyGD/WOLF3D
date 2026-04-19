/*
** EPITECH PROJECT, 2025
** WOLF3d
** File description:
** Permits to cast the rays
*/

#include "../../include/game.h"

sfVector2f cast_single_ray(float ray_angle, int *hit)
{
    sfVector2f Ivrt = vrt_intersection(game_base.player, ray_angle);
    sfVector2f Ihrz = hrz_intersection(game_base.player, ray_angle);
    sfVector2f I = {-84, -84};
    double vrt_dist = -1;
    double hrz_dist = -1;
    sfVector2f real_pos =
    (sfVector2f){game_base.player.x, game_base.player.y};

    if (Ivrt.x != -84)
        vrt_dist = compute_dist(real_pos, Ivrt);
    if (Ihrz.x != -84)
        hrz_dist = compute_dist(real_pos, Ihrz);
    if (vrt_dist != -1 && vrt_dist > hrz_dist) {
        I = (hrz_dist != -1) ? Ihrz : Ivrt;
	*hit = (hrz_dist != -1) ?
	(int)Ihrz.x % TILE_SIZE : (int)Ivrt.y % TILE_SIZE;
    }
    if (hrz_dist != -1 && hrz_dist > vrt_dist) {
        I = (vrt_dist != -1) ? Ivrt : Ihrz;
	*hit = (vrt_dist != -1) ?
	(int)Ivrt.y % TILE_SIZE : (int)Ihrz.x % TILE_SIZE;
    }
    return I;
}

void cast_all_rays(sfRenderWindow *window, minimap_feat_t *minimap, Player_t player)
{
    double diff = DEG(FOV) / NUM_RAYS;
    double start = player.angle - 30;
    sfVector2f collision = {0, 0};
    int column = 1;
    double dist = 0.0;
    float raw_dist = 0.0;
    float corrected_dist = 0.0;
    float wall_height = 0.0;
    int hit = 0;

    while (start < player.angle + 30) {
	collision = cast_single_ray(start, &hit);
        raw_dist = compute_dist((sfVector2f){player.x, player.y}, collision);
	corrected_dist = raw_dist * cos(RAD(abs(start - player.angle)));
	wall_height = (TILE_SIZE / corrected_dist) * 
	(game_base.win_info.window_size.y / 2);
	render_wall_column(window, column, wall_height, hit);
	start += diff;
	column++;
    }
}
