/*
** Epitech PROJECT, 2025
** WOLFD
** File description:
** game
*/

#ifndef GAME_H
    #define GAME_H
    #include <math.h>
    #include <SFML/Graphics.h>
    #include <SFML/Window.h>
    #include <SFML/System.h>
    #include <SFML/Graphics/Rect.h>
    #include <SFML/System/Clock.h>
    #include <SFML/Audio.h>
    #include <unistd.h>
    #include <stdio.h>
    #include <stdarg.h>
    #include <stdlib.h>
    #include <stdbool.h>
    #include <string.h>
    #include <fcntl.h>
    #include <sys/stat.h>
    #define TILE_SIZE 64
    #define PLAYER_SPEED 10
    #define ROTATION_SPEED 5
    #define FOV (M_PI / 3)
    #define NUM_RAYS 1920
    #define MAP_HEIGHT 8
    #define MAP_WIDTH 8
    #define PROJ_DIST(screen_width) tan(M_PI / 6) * (screen_width / 2)
    #define DELTA_TIME(dep, fps) dep / fps
    #define ROTATE(fps)  25 / fps
    #define RAD(x) (x * M_PI / 180)
    #define DEG(ang) (ang * 180) / M_PI


typedef struct {
    float x;
    float y;
    float angle;
} Player_t;

typedef struct {
    int width;
    int height;
    int nb_walls;
    char **map;
    FILE *info_file;
    sfVector2f *wall_pos;
} map_feat_t;

typedef struct {
    int id;
    sfTexture *map_txt;
    sfSprite *map_spt;
    sfBool vert_hit;
    sfVector2f *wall_pos;
} wall_feats_t;

typedef struct {
    sfBool full;
    int fps;
    sfRenderWindow *window;
    sfVector2u window_size;
    sfEvent event;
} win_manager_t;

typedef struct minimap_feat_s {
    sfTexture *norm_txt;
    sfSprite *norm_spt;
    sfTexture *p_marker_txt;
    sfSprite *p_marker_spt;
    sfTexture *zoom_txt;
    sfSprite *zoom_spt;
    sfVertexArray *fov;
    sfVector2f norm_pos;
    sfVector2f zoom_pos;
    sfVector2f norm_scale;
    sfVector2f zoom_scale;
    sfVector2f zoom_origin;
    sfVector2f norm_origin;
    float player_scale;
    float tile_size_norm;
    float tile_size_zoom;
    sfRectangleShape *walls;
    sfBool zoom;
    sfBool hide;
    sfSprite *to_draw;
    wall_feats_t wall_feats;
} minimap_feat_t;

typedef struct {
    sfRectangleShape *ray;
    map_feat_t *map_info;
    minimap_feat_t minimap_info;
    win_manager_t win_info;
    Player_t player;
    sfTexture *wall_txt;
} game_engine_t;

void in_game(sfRenderWindow *window);
void wall_pos(map_feat_t *the_map);
void mark_player_setup(minimap_feat_t *minimap, Player_t player);
void init_wall_feats(minimap_feat_t *minimap_feat);
sfVector2f raycasting(Player_t player, minimap_feat_t *minimap,
    sfRenderWindow *window);
void update_player();
void set_wall(map_feat_t *map_info,
    minimap_feat_t *minimap_feat, sfRenderWindow *window);
void win_init(win_manager_t *win);
void switch_fps(int fps, win_manager_t *win);
void init_player(Player_t *player);
int is_wall(int x, int y);
void draw_floor_and_ceiling(sfRenderWindow *window);
void cast_all_rays(sfRenderWindow *window,
     minimap_feat_t *minimap, Player_t player);
void render_wall_column(sfRenderWindow *window,
    int column, float wall_height, int hit);
void set_up_wall(minimap_feat_t *minimap_feat,
    map_feat_t *map_info, sfRenderWindow *window);
void windows_event_manager(win_manager_t *win, minimap_feat_t *minimap);
void minimap_event_manager(win_manager_t *win, minimap_feat_t *minimap);
sfVector2f cast_single_ray(float ray_angle, int *hit);
sfVector2f mini_to_map(sfVector2f coord,
    minimap_feat_t *minimap, sfBool revert);
double all_wall_collision(Player_t player,
    sfRenderWindow *window, minimap_feat_t *minimap);
int is_wall(int x, int y);
double wall_collision(Player_t player, double ray_angle,
    sfRenderWindow *window, minimap_feat_t *minimap);
void minimap_set_up(minimap_feat_t *minimap,
    sfVector2u win_size, map_feat_t map);
void minimap_tear_down(minimap_feat_t *minimap);
void draw_fov(sfVector2f *I, sfRenderWindow *window,
    minimap_feat_t *minimap, sfColor color);
sfVector2f hrz_intersection(Player_t player, double ray_angle);
sfVector2f vrt_intersection(Player_t player, double ray_angle);
void init_map_info(map_feat_t *map_info);
double compute_dist(sfVector2f start, sfVector2f end);
map_feat_t *load_game(char *filename);
int save_game(map_feat_t *map_feat, const char *filename);
extern game_engine_t game_base;
extern char map[MAP_HEIGHT][MAP_WIDTH];
#endif
