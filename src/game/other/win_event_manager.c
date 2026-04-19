/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Contain the functions that permits to modify the states of the window
*/

#include "../include/game.h"

void switch_fps(int fps, win_manager_t *win)
{
    win->fps = fps;
    sfRenderWindow_setFramerateLimit(win->window, win->fps);
}

void switch_win_size(win_manager_t *win, minimap_feat_t *minimap)
{
    sfVideoMode mode = {1920, 1080, 32};
    sfVector2u win_size = {0, 0};

    if (win->event.key.code == sfKeyF2) {
        win->full = (win->full == sfFalse) ? sfTrue : sfFalse;
        sfRenderWindow_destroy(win->window);
        win->window = sfRenderWindow_create(mode, "WOLF",
        (win->full) ? sfFullscreen : sfDefaultStyle, NULL);
        win_size = sfRenderWindow_getSize(win->window);
        sfSprite_setPosition(minimap->zoom_spt,
        (sfVector2f){win_size.x / 2, win_size.y / 2});
    }
}

void windows_event_manager(win_manager_t *win,
    minimap_feat_t *minimap)
{
    if (win->event.type == sfEvtClosed)
        sfRenderWindow_close(win->window);
    if (win->event.type == sfEvtKeyPressed) {
        minimap_event_manager(win, minimap);
        switch_win_size(win, minimap);
    }
}
