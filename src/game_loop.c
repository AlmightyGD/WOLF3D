/*
** EPITECH PROJECT, 2025
** game_loop.c
** File description:
** game_loop.c
*/

#include "../include/wolf3d.h"

void cut_if(init_t *init, sfRenderWindow **window)
{
    if (init->event.key.code == sfKeyUp && init->selector > 0)
        init->selector--;
    if (init->event.key.code == sfKeyDown && init->selector < 4)
        init->selector++;
    if (init->event.key.code == sfKeyEnter && init->selector == 4)
    return;
}

void update_key_states(init_t *init)
{
    init->ctrl_held = sfKeyboard_isKeyPressed(sfKeyLControl) ||
        sfKeyboard_isKeyPressed(sfKeyRControl);
    init->backspace_held = sfKeyboard_isKeyPressed(sfKeyBackspace);
}

void change_page_looping(init_t *init)
{
    if (init->current_page > 0) {
        set_current_page(init, init->current_page - 1);
        sfClock_restart(init->input_cooldown);
    }
    return;
}

void loop_event_for_selector(init_t *init, sfRenderWindow **window)
{
    init->key_processed = false;
    update_key_states(init);
    if (init->event.type == sfEvtClosed) {
        sfRenderWindow_close(*window);
        return;
    }
    if (init->ctrl_held && init->backspace_held) {
        if (sfTime_asMilliseconds(sfClock_getElapsedTime
            (init->input_cooldown)) > 300)
            change_page_looping(init);
        return;
    }
    if (init->event.key.code == sfKeyEscape)
        sfRenderWindow_close(*window);
    return;
}

void game_loop(init_t *init, sfRenderWindow **window, button_t **button)
{
    init_clock(init);
    create_volume_buttons(*window, init);
    while (sfRenderWindow_isOpen(*window)) {
        while (sfRenderWindow_pollEvent(*window, &init->event))
            loop_event_for_selector(init, window);
        update_value(button, init, window);
        sfRenderWindow_clear(*window, sfBlack);
        start_button(window, init);
        draw_buttons(button, window, init->size, init);
        update_hover_volume_state(init, *window);
        sfRenderWindow_display(*window);
    }
    delete_volume_buttons(init);
    return;
}
