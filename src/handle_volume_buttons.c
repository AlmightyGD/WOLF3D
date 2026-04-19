/*
** EPITECH PROJECT, 2025
** handle_volume_buttons.c
** File description:
** handl_volume_buttons
*/
#include "../include/wolf3d.h"

void cut_create_volume_buttons(init_t *init)
{
    sfRectangleShape_setSize(init->plus_v, (sfVector2f){6, 20});
    sfRectangleShape_setSize(init->plus_h, (sfVector2f){20, 6});
    sfRectangleShape_setFillColor(init->plus_v, sfWhite);
    sfRectangleShape_setFillColor(init->plus_h, sfWhite);
    sfRectangleShape_setPosition(init->plus_v,
    (sfVector2f){1800 + 25 - 3, 980 + 25 - 10});
    sfRectangleShape_setPosition(init->plus_h,
    (sfVector2f){1800 + 25 - 10, 980 + 25 - 3});
    init->minus = sfRectangleShape_create();
    sfRectangleShape_setSize(init->minus,
    (sfVector2f){20, 6});
    sfRectangleShape_setFillColor(init->minus, sfWhite);
    sfRectangleShape_setPosition(init->minus,
    (sfVector2f){1720 + 25 - 10, 980 + 25 - 3});
    init->initialized = 1;
}

void create_volume_buttons(sfRenderWindow *window, init_t *init)
{
    init->initialized = 0;
    if (init->initialized == 0) {
        init->btn_plus = sfCircleShape_create();
        init->btn_minus = sfCircleShape_create();
        sfCircleShape_setRadius(init->btn_plus, 25);
        sfCircleShape_setRadius(init->btn_minus, 25);
        sfCircleShape_setPosition(init->btn_plus,
        (sfVector2f){1800, 980});
        sfCircleShape_setPosition(init->btn_minus,
        (sfVector2f){1720, 980});
        sfCircleShape_setFillColor(init->btn_plus,
        sfColor_fromRGB(30, 144, 255));
        sfCircleShape_setFillColor(init->btn_minus,
        sfColor_fromRGB(255, 69, 58));
        init->plus_v = sfRectangleShape_create();
        init->plus_h = sfRectangleShape_create();
        cut_create_volume_buttons(init);
    }
    return;
}

void cut_draw_volume_buttons(init_t *init, sfRenderWindow *window)
{
    if (sfFloatRect_contains(&init->plus_bounds,
        init->mouse.x, init->mouse.y) &&
        sfMouse_isButtonPressed(sfMouseLeft) && init->volume < 100) {
        sfMusic_setVolume(init->music, fmin(init->volume + 1, 100));
    }
    if (sfFloatRect_contains(&init->minus_bounds,
        init->mouse.x, init->mouse.y) &&
        sfMouse_isButtonPressed(sfMouseLeft) && init->volume > 0) {
        sfMusic_setVolume(init->music, fmax(init->volume - 1, 0));
    }
    sfRenderWindow_drawCircleShape(window, init->btn_plus, NULL);
    sfRenderWindow_drawRectangleShape(window, init->plus_v, NULL);
    sfRenderWindow_drawRectangleShape(window, init->plus_h, NULL);
    sfRenderWindow_drawCircleShape(window, init->btn_minus, NULL);
    sfRenderWindow_drawRectangleShape(window, init->minus, NULL);
    return;
}

void update_hover_volume_state(init_t *init, sfRenderWindow *window)
{
    init->mouse = sfMouse_getPositionRenderWindow(window);
    init->plus_bounds = sfCircleShape_getGlobalBounds(init->btn_plus);
    init->minus_bounds = sfCircleShape_getGlobalBounds(init->btn_minus);
    init->volume = sfMusic_getVolume(init->music);
    if (sfFloatRect_contains(&init->plus_bounds,
        init->mouse.x, init->mouse.y))
        sfCircleShape_setFillColor(init->btn_plus,
        sfColor_fromRGB(100, 180, 255));
    else
        sfCircleShape_setFillColor(init->btn_plus,
        sfColor_fromRGB(30, 144, 255));
    if (sfFloatRect_contains(&init->minus_bounds,
        init->mouse.x, init->mouse.y))
        sfCircleShape_setFillColor(init->btn_minus,
        sfColor_fromRGB(255, 120, 100));
    else
        sfCircleShape_setFillColor(init->btn_minus,
        sfColor_fromRGB(255, 69, 58));
    cut_draw_volume_buttons(init, window);
}
