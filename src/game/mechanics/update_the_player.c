/*
** EPITECH PROJECT, 2025
** update_the_plqyer
** File description:
** Permits to update the position of the player in real time and on the minimap
*/

#include "../include/game.h"
#include <math.h>


void update_player_rotation(void)
{
   if (sfKeyboard_isKeyPressed(sfKeyQ))
	 game_base.player.angle -= ROTATION_SPEED;
   if (sfKeyboard_isKeyPressed(sfKeyE))
	 game_base.player.angle += ROTATION_SPEED;
   game_base.player.angle = fmod(game_base.player.angle, 360);   
}

void update_player(void)
{    
    sfBool Is_Up = (game_base.player.angle > 0 &&
		    game_base.player.angle < 180) ? sfFalse : sfTrue;
    sfBool Is_Right =
	(game_base.player.angle < 90 ||
	 game_base.player.angle > 270) ? sfTrue : sfFalse;
    double angle = 0;

    if (!Is_Up && Is_Right)
        angle = game_base.player.angle;
    if (!Is_Up && !Is_Right)
	angle = 180 - game_base.player.angle;
    if (Is_Up && !Is_Right)
	angle = game_base.player.angle - 180;
    if (Is_Up && Is_Right)
	angle = 360 - game_base.player.angle;
    if (sfKeyboard_isKeyPressed(sfKeyW)) {
	if (!is_wall(game_base.player.x -
	 (cos(angle) * PLAYER_SPEED + TILE_SIZE / 2),
	 game_base.player.y - (sin(angle) *
	 PLAYER_SPEED + TILE_SIZE / 2))) {
	 game_base.player.x += cos(angle) * PLAYER_SPEED;
         game_base.player.y += sin(angle) * PLAYER_SPEED;
	}
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        if (!is_wall(game_base.player.x + (cos(angle) *
    PLAYER_SPEED + TILE_SIZE / 2),
    game_base.player.y + (sin(angle) * PLAYER_SPEED +
    TILE_SIZE / 2))) {
    game_base.player.x -= cos(angle) * PLAYER_SPEED;
    game_base.player.y -= sin(angle) * PLAYER_SPEED;
	}
    }
    update_player_rotation();
    mark_player_setup(&game_base.minimap_info,
    game_base.player);
}
