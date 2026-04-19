/*
** EPITECH PROJECT, 2025
** wolf3d.c
** File description:
** Contain the main of the entirety of my prog
*/

#include "../include/wolf3d.h"
int my_id;

void set_current_page(init_t *init, int page_id)
{
    init->current_page = page_id;
    return;
}

void handle_buttons_actions(button_t *temp, init_t *init,
    sfRenderWindow **window)
{
    if (temp->all->selected) {
        if (temp->all->id == 1)
            set_current_page(init, 1);
        if (temp->all->id == 6)
            set_current_page(init, 0);
    }
    return;
}

void init_structure_cutting(button_t *temp,
    constant_t *constant, button_t **button)
{
    constant->scale = (sfVector2f){3.0, 3.0};
    constant->position = (sfVector2f){820, 380};
    constant->filepath = "ressources/images/m_ngame.png";
    temp = create_and_add_button(button, 0, constant);
    constant->scale = (sfVector2f){3.0, 3.0};
    constant->position = (sfVector2f){820, 435};
    constant->filepath = "ressources/images/m_option.png";
    temp = create_and_add_button(button, 0, constant);
    constant->scale = (sfVector2f){3.0, 3.0};
    constant->position = (sfVector2f){820, 490};
    constant->filepath = "ressources/images/m_loadg.png";
    temp = create_and_add_button(button, 0, constant);
    constant->scale = (sfVector2f){3.0, 3.0};
    constant->position = (sfVector2f){820, 545};
    constant->filepath = "ressources/images/m_sgttl.png";
    temp = create_and_add_button(button, 0, constant);
    constant->scale = (sfVector2f){3.0, 3.0};
    constant->position = (sfVector2f){820, 600};
    constant->filepath = "ressources/images/m_quitg.png";
    temp = create_and_add_button(button, 0, constant);
}

void init_structure(init_t *init, button_t **button,
    page_t **page, constant_t *constant)
{
    page_t *current = *page;
    button_t *temp = *button;

    init->current_page = 0;
    init->rect = sfRectangleShape_create();
    current = create_page(page, 0, "Main Menu");
    current = create_page(page, 1, "Options");
    current = create_page(page, 2, "Load game");
    init_structure_cutting(temp, constant, button);
    constant->scale = (sfVector2f){3.0, 3.0};
    constant->position = (sfVector2f){820, 435};
    constant->filepath = "ressources/images/m_scrnsz.png";
    temp = create_and_add_button(button, 1, constant);
    init_hover_sound(init);
    return;
}

int main(int argc, char **argv)
{
    sfRenderWindow *window = NULL;
    button_t *button = NULL;
    page_t *page = NULL;
    init_t init;
    constant_t constant;
    Player_t player;

    my_id = 0;
    init.md = (sfVideoMode){1920, 1080, 32};
    window = sfRenderWindow_create
    (init.md, "Wolf3d", sfClose, NULL);
    init.clickCount = 0;
    create_elements(&init);
    init_structure(&init, &button, &page, &constant);
    my_music_player(init.music);
    sfRenderWindow_setFramerateLimit(window, 60);
    init_intro(&init);
    play_intro(&init, &window);
    game_loop(&init, &window, &button);
    elements_freer_destroyer(&window, &init, &button, &page);
}
