/*
** EPITECH PROJECT, 2025
** update_mouse_values.c
** File description:
** update_mouse_values.c
*/

#include "../include/wolf3d.h"

void select_button(init_t *init, sfRenderWindow **window)
{
    int select = 0;
    sfVector2f scale = {3.1, 3.1};

    sfSprite_setTexture(init->select_sprite, init->select_texture, sfTrue);
    sfSprite_setScale(init->select_sprite, scale);
    return;
}

void move_selector(init_t *init, sfRenderWindow **window)
{
    sfVector2f table[5];

    table[0] = (sfVector2f){720, 380};
    table[1] = (sfVector2f){720, 435};
    table[2] = (sfVector2f){720, 490};
    table[3] = (sfVector2f){720, 545};
    table[4] = (sfVector2f){720, 600};
    sfSprite_setPosition(init->select_sprite, table[init->selector]);
    sfRenderWindow_drawSprite(*window, init->select_sprite, NULL);
    return;
}

void handle_mouse_click(button_t *btn, init_t *init)
{
    if (sfMouse_isButtonPressed(sfMouseLeft)) {
        if (init->clickCount == 0) {
            btn->all->selected = true;
            init->clickCount = 1;
        }
    } else {
        btn->all->selected = false;
        init->clickCount = 0;
    }
    return;
}

void update_button_state(button_t *btn, init_t *init)
{
    init->coordinate = sfSprite_getGlobalBounds(btn->all->sprite);
    if (sfFloatRect_contains(&init->coordinate, init->pos.x, init->pos.y) &&
        btn->all->page_id == init->current_page) {
        btn->all->hover = true;
        btn->all->idle = false;
        handle_mouse_click(btn, init);
    } else {
        btn->all->hover = false;
        btn->all->idle = true;
        btn->all->selected = false;
    }
    return;
}

void update_value(button_t **button, init_t *init, sfRenderWindow **window)
{
    button_t *temp = *button;

    init->pos = sfMouse_getPositionRenderWindow(*window);
    while (temp != NULL) {
        update_button_state(temp, init);
        temp = temp->next;
    }
    return;
}
