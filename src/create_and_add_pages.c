/*
** EPITECH PROJECT, 2025
** create_and_add_pages.c
** File description:
** create_and_add_pages.c
*/
#include "../include/wolf3d.h"

int cut_page(page_t *temp, page_t **page, page_t *new_node)
{
    if (*page == NULL) {
        *page = new_node;
    } else {
        temp = *page;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

page_t *create_page(page_t **page, int page_num, char *str)
{
    page_t *new_node = malloc(sizeof(page_t));
    page_t *temp = NULL;

    if (!new_node)
        return NULL;
    new_node->page_num = page_num;
    new_node->name = strdup(str);
    new_node->next = NULL;
    cut_page(temp, page, new_node);
    return *page;
}
