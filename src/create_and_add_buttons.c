/*
** EPITECH PROJECT, 2025
** create_and_buttons.c
** File description:
** create_and_add_buttons.c
*/

#include "../include/wolf3d.h"

int fill_list(button_t *temp, button_t **button, button_t *new_node)
{
    if (*button == NULL) {
        *button = new_node;
    } else {
        temp = *button;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

constant_t *init_linked_list(button_t *new_node, constant_t *constant)
{
    new_node->all->original_position = constant->position;
    new_node->all->hover = false;
    new_node->all->idle = true;
    new_node->all->selected = false;
    new_node->all->activated = false;
    new_node->all->sprite = sfSprite_create();
    new_node->all->texture = sfTexture_createFromFile
    (constant->filepath, NULL);
    sfSprite_setTexture(new_node->all->sprite, new_node->all->texture, sfTrue);
    sfSprite_setScale(new_node->all->sprite, constant->scale);
    sfSprite_setPosition(new_node->all->sprite, constant->position);
    return constant;
}

button_t *create_and_add_button(button_t **button,
    int page_id, constant_t *constant)
{
    button_t *new_node = NULL;
    button_t *temp = NULL;

    new_node = malloc(sizeof(button_t));
    new_node->all = malloc(sizeof(all_t));
    if (!new_node || !new_node->all)
    return NULL;
    constant = init_linked_list(new_node, constant);
    new_node->all->id = my_id;
    new_node->all->page_id = page_id;
    my_id++;
    new_node->next = NULL;
    fill_list(temp, button, new_node);
    return *button;
}
