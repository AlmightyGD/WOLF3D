/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init the game loop
*/

#include "include/game.h"

game_engine_t game_base;

void game_engine_set_up(sfRenderWindow *window)
{
    static sfBool init = sfFalse;

    if (init == sfFalse) {
	game_base.ray = sfRectangleShape_create();
	game_base.win_info.window = window;
	game_base.win_info.full = sfFalse;
	game_base.win_info.fps = 60;
	sfRenderWindow_setFramerateLimit(window,
	game_base.win_info.fps);
	game_base.win_info.window_size =
	sfRenderWindow_getSize(game_base.win_info.window); 
	game_base.map_info =
	load_game("src/game/save_system/save/map.txt");
	wall_pos(game_base.map_info);
	minimap_set_up(&game_base.minimap_info,
	game_base.win_info.window_size,
	*(game_base.map_info));
	game_base.wall_txt;
	game_base.player.x = 160;
	game_base.player.y = 160;
	game_base.player.angle = 90;
    }
    init = sfTrue;
}

void game_engine_tear_down(void)
{
    sfRectangleShape_destroy(game_base.ray);
    //    sfRenderWindow_destroy(game_base.win_info.window);
    minimap_tear_down(&game_base.minimap_info);
    free(game_base.map_info->wall_pos);
    for (int i = 0; game_base.map_info->map[i]; i++)
	free(game_base.map_info->map[i]);
    free(game_base.map_info->map);
    if (game_base.map_info->info_file)
	fclose(game_base.map_info->info_file);
    free(game_base.map_info);
    sfTexture_destroy(game_base.wall_txt);
}


void in_game(sfRenderWindow *window)
{
    /*map_feat_t map_info = *(game_base.map_info);
    minimap_feat_t minimap = game_base.minimap_info;
    win_manager_t win_feat = game_base.win_info;*/

    game_engine_set_up(window);
    map_feat_t map_info = *(game_base.map_info);
    minimap_feat_t minimap = game_base.minimap_info;
    win_manager_t win_feat = game_base.win_info;
    while (sfRenderWindow_isOpen(window)) {
	while (sfRenderWindow_pollEvent(win_feat.window, &(win_feat.event)))
	    windows_event_manager(&win_feat, &minimap);
	sfRenderWindow_clear(win_feat.window, sfBlack);
	update_player();
	cast_all_rays(win_feat.window, &minimap, game_base.player);
	if (minimap.to_draw) {
	    sfRenderWindow_drawSprite(win_feat.window, minimap.to_draw, NULL);
	    set_wall(&map_info, &minimap, win_feat.window);
	    sfRenderWindow_drawSprite(win_feat.window, minimap.p_marker_spt, NULL);
	}
	sfRenderWindow_display(win_feat.window);
    }
    save_game(game_base.map_info, "src/game/save_system/save/map.txt");
    game_engine_tear_down();
}
