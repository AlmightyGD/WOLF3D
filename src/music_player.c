/*
** EPITECH PROJECT, 2025
** music_player.c
** File description:
** music_player.c
*/

#include "../include/wolf3d.h"

void my_music_player(sfMusic *music)
{
    sfMusic_play(music);
    sfMusic_setLoop(music, sfTrue);
    sfMusic_getLoop(music);
    return;
}

void init_hover_sound(init_t *init)
{
    init->music = sfMusic_createFromFile("ressources/sounds/output.flac");
    init->hover_buffer = sfSoundBuffer_createFromFile
    ("ressources/sounds/dstelept.wav");
    init->hover = sfSound_create();
    sfSound_setBuffer(init->hover, init->hover_buffer);
    sfSound_setVolume(init->hover, 30.0f);
    return;
}
