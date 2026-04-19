/*
** EPITECH PROJECT, 2025
** WOLF3D
** File description:
** load the game from a file
*/

#include "../include/game.h"

void free_map_feat(map_feat_t *map_feat)
{
    if (map_feat == NULL)
        return;
    if (map_feat->map) {
        for (int i = 0; map_feat->map[i]; i++)
            free(map_feat->map[i]);
        free(map_feat->map);
    }
    if (map_feat->info_file)
        fclose(map_feat->info_file);
    free(map_feat);
}

static int load_map_error_start(map_feat_t *map_feat, FILE *stream)
{
    FILE *error_stream = fopen("load_error.txt", "w");

    if (!map_feat) {
        fwrite("Insuffisant memory\n", 1, 19, error_stream);
        free_map_feat(map_feat);
        fclose(error_stream);
        return 0;
    }
    if (!stream) {
        fwrite("Inexistant file\n", 1, 17, error_stream);
        free_map_feat(map_feat);
        fclose(error_stream);
        return 0;
    }
    fclose(error_stream);
    return 1;
}

static int load_map_error_end(map_feat_t *map_feat)
{
    FILE *error_stream = fopen("load_error.txt", "w");

    if (!map_feat->height || !map_feat->width) {
        fwrite("Corrupted save\n", 1, 15, error_stream);
        free_map_feat(map_feat);
        fclose(error_stream);
        return 0;
    }
    for (int i = 0; map_feat->map[i]; i++) {
        if (strspn(map_feat->map[i], "102") != map_feat->width) {
            fwrite("Corrupted save\n", 1, 15, error_stream);
            free_map_feat(map_feat);
            fclose(error_stream);
            return 0;
        }
    }
    fclose(error_stream);
    return 1;
}

static void set_map_size(FILE *stream, map_feat_t *map_feat)
{
    FILE *error_stream = fopen("load_error.txt", "w");
    char *height_line = NULL;
    char *width_line = NULL;
    long int size = 0;

    getline(&height_line, &size, map_feat->info_file);
    size = 0;
    getline(&width_line, &size, map_feat->info_file);
    if (strncmp(height_line, "height : ", 9) != 0 ||
        strncmp(width_line, "width : ", 8) != 0) {
        fwrite("Corrupted save\n", 1, 15, error_stream);
        free_map_feat(map_feat);
        fclose(error_stream);
        return;
    }
    map_feat->width = atoi(width_line + 8);
    map_feat->height = atoi(height_line + 9);
    free(height_line);
    free(width_line);
    fclose(error_stream);
}

void map_idx(char **map, int *idx, char *line)
{
    if (line[strlen(line) - 1] == '\n')
        line[strlen(line) - 1] = '\0';
    map[*idx] = strdup(line);
    if (!map[*idx]) {
        for (int j = 0; j < *idx; j++)
            free(map[j]);
        free(map);
        free(line);
        return;
    }
    return;
}

static char **read_map(FILE *stream)
{
    char *line = NULL;
    int idx = 0;
    size_t size = 0;
    char **map = malloc(sizeof(char *) * 1);

    if (!map)
        return NULL;
    while (getline(&line, &size, stream) != -1) {
        map_idx(map, &idx, line);
        idx++;
        map = realloc(map, sizeof(char *) * (idx + 1));
        if (!map) {
            free(line);
            return NULL;
        }
    }
    free(line);
    map[idx] = NULL;
    return map;
}

map_feat_t *load_game(char *filename)
{
    FILE *stream = fopen(filename, "r");
    map_feat_t *map_feat = (map_feat_t *)malloc(sizeof(map_feat_t) * 2);

    if (!load_map_error_start(map_feat, stream))
        return NULL;
    map_feat->info_file = stream;
    set_map_size(stream, map_feat);
    map_feat->map = read_map(map_feat->info_file);
    if (!load_map_error_end(map_feat))
        return NULL;
    return map_feat;
}
