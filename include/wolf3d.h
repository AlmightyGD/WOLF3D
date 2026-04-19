/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** wolf3d
*/

#ifndef WOLF
   #define WOLF
   #include <SFML/Graphics.h>
   #include <SFML/Window.h>
   #include <SFML/System.h>
   #include <SFML/Graphics/Rect.h>
   #include <SFML/System/Clock.h>
   #include <SFML/Audio.h>
   #include <math.h>
   #include <unistd.h>
   #include <stdio.h>
   #include <stdarg.h>
   #include <stdlib.h>
   #include <stdbool.h>
   #include <string.h>
   #include <fcntl.h>
   #include <sys/stat.h>
   #include "../src/game/include/game.h"
//#define TILE_SIZE 64
//#define MAP_WIDTH 30
//#define MAP_HEIGHT 30
//#define FOV (M_PI / 3)
// #define NUM_RAYS 800
//#define RAD(angle) (angle * M_PI / 180)
   #define BUF "The Bikini"
   #define STR1 "Bottom"
   #define STR2 "MASSACRE"
   #define NEW_GAME "NEW GAME"
   #define OPTIONS "OPTIONS"
   #define LOAD_GAME "LOAD GAME"
   #define SAVE_GAME "SAVE GAME"
   #define QUIT_GAME "QUIT GAME"
   #define ADD_VOL "+"
   #define SUB_VOL "-"
   #define NBR_COLORS  5
   #define SFNEPHRITIS 0
   #define SFBELIZEHOLE 1
   #define SFPOMEGRANATE 2
   #define SFMIDNIGHTBLUE 3
   #define SFSHADEOFGREEN1 4
/*typedef struct {
    float x;
    float y;
    float angle;
    } Player_t;*/
typedef struct {
    unsigned int size;
    sfMusic *music;
    sfFloatRect coordinate;
    sfFloatRect coordinate_select;
    sfVector2i pos_select;
    sfVector2i pos;
    sfTexture *texture;
    sfSprite *sprite;
    sfTexture *select_texture;
    sfSprite *select_sprite;
    sfFont *font;
    sfText *text;
    sfText *text1;
    sfText *text2;
    sfEvent event;
    int selector;
    int current_page;
    sfSprite *sprite_logo;
    sfTexture *texture_logo;
    sfShader *hovershader;
    sfRectangleShape *rect;
    sfFloatRect bounds;
    sfSound *hover;
    sfSoundBuffer *hover_buffer;
    int sound_initialized;
    bool key_processed;
    bool ctrl_held;
    bool backspace_held;
    sfClock *input_cooldown;
    sfClock *intro;
    sfTexture *texture_intro;
    sfSprite *sprite_intro;
    sfIntRect rec;
    int framewidth;
    int frameheight;
    int framecount;
    int currentframe;
    float frameduration;
    int clickCount;
    sfVideoMode md;
    sfCircleShape *btn_plus;
    sfCircleShape *btn_minus;
    sfRectangleShape *plus_v;
    sfRectangleShape *plus_h;
    sfRectangleShape *minus;
    int initialized;
    sfVector2i mouse;
    sfFloatRect plus_bounds;
    sfFloatRect minus_bounds;
    float volume;
} init_t;
typedef struct all {
    bool activated;
    bool idle;
    bool hover;
    bool selected;
    sfText *text;
    sfFont *font;
    sfSprite *sprite;
    sfTexture *texture;
    int id;
    int page_id;
    sfVector2f original_position;
} all_t;
typedef struct page {
    int page_num;
    char *name;
    struct page *next;
}page_t;
typedef struct button {
    all_t *all;
    struct button *next;
}button_t;
typedef struct constant {
    sfVector2f position;
    sfVector2f scale;
    char *filepath;
} constant_t;
extern int my_id;
extern char map[MAP_HEIGHT][MAP_WIDTH];
void init_player(Player_t *player);
int is_wall(int x, int y);
void draw_floor_and_ceiling(sfRenderWindow *window);
void minimap(sfRenderWindow *window, sfColor *palette);
void palette_color(sfColor **palette);
char *open_file(char const *filepath);
button_t *create_and_add_button(button_t **button,
    int page_id, constant_t *constant);
void update_value(button_t **button, init_t *init, sfRenderWindow **window);
void draw_buttons(button_t **button, sfRenderWindow **window,
    unsigned int size, init_t *init);
void start_button(sfRenderWindow **window, init_t *init);
char **formatting(char *str, char *c);
void delete_button(button_t **button);
void select_button(init_t *init, sfRenderWindow **window);
void text(init_t *init, sfRenderWindow **window);
void move_selector(init_t *init, sfRenderWindow **window);
void create_elements(init_t *init);
void game_loop(init_t *init, sfRenderWindow **window,
    button_t **button);
void elements_freer_destroyer(sfRenderWindow **window, init_t *init,
    button_t **button, page_t **page);
void my_music_player(sfMusic *music);
page_t *create_page(page_t **page, int page_num, char *str);
void handle_buttons_actions(button_t *temp,
    init_t *init, sfRenderWindow **window);
void handle_fps_change(init_t *init, sfRenderWindow *window);
void init_hover_sound(init_t *init);
void init_clock(init_t *init);
void set_current_page(init_t *init, int page_id);
void init_intro(init_t *init);
void move_sprite_sheet(init_t *init);
void play_intro(init_t *init, sfRenderWindow **window);
void loop_event_for_selector(init_t *init, sfRenderWindow **window);
void window_size(sfRenderWindow **window,
    init_t *init, sfVideoMode originalMode);
//void handle_volume_buttons(sfRenderWindow *window, sfMusic *music);
void create_volume_buttons(sfRenderWindow *window, init_t *init);
void update_hover_volume_state(init_t *init, sfRenderWindow *window);
void delete_volume_buttons(init_t *init);
#endif
