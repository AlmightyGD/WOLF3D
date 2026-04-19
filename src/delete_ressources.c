/*
** EPITECH PROJECT, 2025
** delete_linked_lists.c
** File description:
** delete_linked_lists.c
*/

#include "../include/wolf3d.h"

void delete_page(page_t **page)
{
    page_t *temp;

    while (*page != NULL) {
        temp = (*page)->next;
        free((*page)->name);
        free((*page));
        *page = temp;
    }
    return;
}

void elements_freer_destroyer(sfRenderWindow **window, init_t *init,
    button_t **button, page_t **page)
{
    sfRenderWindow_destroy(*window);
    sfMusic_destroy(init->music);
    sfTexture_destroy(init->texture);
    sfSprite_destroy(init->sprite_logo);
    sfTexture_destroy(init->texture_logo);
    sfSprite_destroy(init->sprite);
    sfTexture_destroy(init->select_texture);
    sfSprite_destroy(init->select_sprite);
    sfRectangleShape_destroy(init->rect);
    sfSound_destroy(init->hover);
    sfSoundBuffer_destroy(init->hover_buffer);
    sfClock_destroy(init->input_cooldown);
    sfClock_destroy(init->intro);
    sfSprite_destroy(init->sprite_intro);
    sfTexture_destroy(init->texture_intro);
    delete_button(button);
    delete_page(page);
    return;
}

void delete_button(button_t **button)
{
    button_t *temp;

    while (*button != NULL) {
        temp = (*button)->next;
        sfSprite_destroy((*button)->all->sprite);
        sfTexture_destroy((*button)->all->texture);
        free((*button)->all);
        free(*button);
        *button = temp;
    }
    return;
}

void delete_volume_buttons(init_t *init)
{
    sfCircleShape_destroy(init->btn_minus);
    sfCircleShape_destroy(init->btn_plus);
    sfRectangleShape_destroy(init->plus_v);
    sfRectangleShape_destroy(init->plus_h);
    sfRectangleShape_destroy(init->minus);
    return;
}
