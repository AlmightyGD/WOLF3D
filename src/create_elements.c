/*
** EPITECH PROJECT, 2025
** create_elemets.c
** File description:
** create_elemts.c
*/

#include "../include/wolf3d.h"

void init_clock(init_t *init)
{
    init->input_cooldown = sfClock_create();
    init->key_processed = false;
    init->ctrl_held = false;
    init->backspace_held = false;
    return;
}

void create_elements(init_t *init)
{
    init->intro = sfClock_create();
    init->sprite_logo = sfSprite_create();
    init->texture_logo = sfTexture_createFromFile
    ("ressources/images/m_doom.png", NULL);
    init->texture = sfTexture_createFromFile
    ("ressources/images/credit.png", NULL);
    init->sprite = sfSprite_create();
    init->select_texture = sfTexture_createFromFile
    ("ressources/images/m_skull1.png", NULL);
    init->select_sprite = sfSprite_create();
    return;
}

void init_intro(init_t *init)
{
    init->texture_intro = sfTexture_createFromFile
    ("ressources/images/sprite_sheet.jpg", NULL);
    init->sprite_intro = sfSprite_create();
    sfSprite_setTexture(init->sprite_intro, init->texture_intro, sfTrue);
    init->framewidth = 1920;
    init->frameheight = 1080;
    init->framecount = 5;
    init->currentframe = 0;
    init->frameduration = 5.0f;
    init->rec = (sfIntRect){0, 0, init->framewidth, init->frameheight};
    sfSprite_setTextureRect(init->sprite_intro, init->rec);
    return;
}

void move_sprite_sheet(init_t *init)
{
    int col = 0;
    int row = 0;

    if (sfTime_asSeconds(sfClock_getElapsedTime(init->intro))
        >= init->frameduration) {
        init->currentframe++;
        if (init->currentframe >= init->framecount)
            init->currentframe = init->framecount - 1;
        col = init->currentframe;
        row = 0;
        init->rec.left = col * init->framewidth;
        init->rec.top = row * init->frameheight;
        sfSprite_setTextureRect(init->sprite_intro, init->rec);
        sfClock_restart(init->intro);
    }
    return;
}

void play_intro(init_t *init, sfRenderWindow **window)
{
    while (sfRenderWindow_isOpen(*window)) {
        while (sfRenderWindow_pollEvent(*window, &init->event))
            loop_event_for_selector(init, window);
        move_sprite_sheet(init);
        sfRenderWindow_clear(*window, sfBlack);
        sfRenderWindow_drawSprite(*window, init->sprite_intro, NULL);
        sfRenderWindow_display(*window);
        if (init->currentframe >= init->framecount - 1) {
            sfSleep(sfSeconds(1));
            return;
        }
    }
}
