/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** graphics - csfml visualizer for the robots
*/

#ifndef GRAPHICS_H
    #define GRAPHICS_H
    #include <CSFML/Graphics.h>
    #include "struct.h"

    #define WIN_W 1000
    #define WIN_H 800
    #define MARGIN 60.0f
    #define NODE_RADIUS 9.0f
    #define ROBOT_SIZE 26.0f
    #define TURN_TIME 1.5f
    #define FONT_PATH "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"

typedef struct gfx {
    sfRenderWindow *win;
    sfFont *font;
    sfText *text;
    sfClock *clock;
    sfCircleShape *circle;
    sfRectangleShape *line;
    sfRectangleShape *square;
    float scale;
    float min_x;
    float min_y;
    float off_x;
    float off_y;
} gfx_t;

sfVector2f node_pos(gfx_t *gfx, core_t *core, int index);
void compute_layout(gfx_t *gfx, core_t *core);
void draw_maze(gfx_t *gfx, core_t *core);
void draw_robots(gfx_t *gfx, core_t *core, float turn);
void draw_label(gfx_t *gfx, const char *str, sfVector2f pos, sfColor color);

#endif
