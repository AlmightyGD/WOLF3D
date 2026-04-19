/*
** EPITECH PROJECT, 2025
** draw_buttons.c
** File description:
** buttons.c
*/

#include "../include/wolf3d.h"


void handle_hover_state(init_t *init,
    sfRenderWindow **window, button_t *temp)
{
    if (sfSound_getStatus(init->hover) != sfPlaying)
        sfSound_play(init->hover);
    init->bounds = sfSprite_getGlobalBounds(temp->all->sprite);
    sfRectangleShape_setPosition(init->rect,
    (sfVector2f){init->bounds.left - 3, init->bounds.top - 3});
    sfRectangleShape_setSize(init->rect,
    (sfVector2f){init->bounds.width + 6, init->bounds.height + 6});
    sfRectangleShape_setFillColor(init->rect, sfTransparent);
    sfRectangleShape_setOutlineColor(init->rect,
    sfColor_fromRGB(255, 215, 0));
    sfRectangleShape_setOutlineThickness(init->rect, 3.0);
    sfRenderWindow_drawRectangleShape(*window, init->rect, NULL);
    sfRectangleShape_setPosition(init->rect, (sfVector2f)
    {init->bounds.left - 6, init->bounds.top - 6});
    sfRectangleShape_setSize(init->rect, (sfVector2f)
    {init->bounds.width + 12, init->bounds.height + 12});
    sfRectangleShape_setOutlineColor(init->rect, sfColor_fromRGB(0, 50, 100));
    sfRectangleShape_setOutlineThickness(init->rect, 2.0);
    sfRenderWindow_drawRectangleShape(*window, init->rect, NULL);
    return;
}

void cut_if_buttons(button_t *temp, sfRenderWindow **window,
    unsigned int size, init_t *init)
{
    if (temp->all->idle == true)
        sfSprite_setTexture(temp->all->sprite, temp->all->texture, sfTrue);
    sfRenderWindow_drawSprite(*window, temp->all->sprite, NULL);
    if (temp->all->hover == true) {
        handle_hover_state(init, window, temp);
        temp->all->hover = false;
    }
    if (temp->all->selected == true) {
        handle_buttons_actions(temp, init, window);
        if (temp->all->id == 4)
            sfRenderWindow_close(*window);
        if (temp->all->id == 5 && init->current_page == 1)
            window_size(window, init, init->md);
        if (temp->all->id == 0 && init->current_page == 0)
            in_game(*window);
    }
    return;
}

void draw_buttons(button_t **button, sfRenderWindow **window,
    unsigned int size, init_t *init)
{
    button_t *temp = *button;

    while (temp != NULL) {
        if ((temp->all->page_id == init->current_page))
            cut_if_buttons(temp, window, size, init);
        temp = temp->next;
    }
    return;
}
