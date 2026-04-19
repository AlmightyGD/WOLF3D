/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** Contain all the functions that modify the state of the map
*/


#include "../include/game.h"

void zoom_minimap(win_manager_t *win, minimap_feat_t *minimap)
{
    if (win->event.key.control == sfTrue) {
        if (minimap->zoom == sfFalse && win->event.key.code == sfKeyAdd) {
            minimap->zoom = sfTrue;
            minimap->to_draw = minimap->zoom_spt;
        }
        if (minimap->zoom == sfTrue &&
        win->event.key.code == sfKeySubtract) {
            minimap->zoom = sfFalse;
            minimap->to_draw = minimap->norm_spt;
        }
    }
}

void hide_minimap(win_manager_t *win, minimap_feat_t *minimap)
{
    static sfSprite *minimap_state = NULL;

    if (win->event.key.control == sfTrue &&
        win->event.key.code == sfKeyNumpad0) {
        if (minimap->hide == sfFalse) {
            minimap->hide = sfTrue;
            minimap_state = minimap->to_draw;
            minimap->to_draw = NULL;
        } else {
            minimap->hide = sfFalse;
            minimap->to_draw = minimap_state;
        }
    }
}

void minimap_event_manager(win_manager_t *win, minimap_feat_t *minimap)
{
    zoom_minimap(win, minimap);
    hide_minimap(win, minimap);
}
