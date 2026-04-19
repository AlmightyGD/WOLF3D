/*
** EPITECH PROJECT, 2025
** resize_window.c
** File description:
** resize_window.c
*/

#include "../include/wolf3d.h"

void window_size(sfRenderWindow **window,
    init_t *init, sfVideoMode originalMode)
{
    sfVideoMode newMode;
    sfRenderWindow *newWindow = NULL;

    init->clickCount++;
    if (init->clickCount % 3 == 1)
        newMode = (sfVideoMode){1280, 720, 32};
    else if (init->clickCount % 3 == 2)
        newMode = (sfVideoMode){1920, 1080, 32};
    else
        newMode = originalMode;
    newWindow = sfRenderWindow_create
        (newMode, "Wolf3d", sfResize | sfClose, NULL);
    if (!newWindow)
        return;
    init->md = newMode;
    sfRenderWindow_destroy(*window);
    *window = newWindow;
}
