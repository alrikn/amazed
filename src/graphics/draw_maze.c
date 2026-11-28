/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** draw_maze - rooms and tunnels
*/

#include <math.h>
#include "my.h"
#include "graphics.h"

static void draw_line(gfx_t *gfx, sfVector2f a, sfVector2f b, sfColor color)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = sqrtf(dx * dx + dy * dy);
    sfVector2f size = {len, sfRectangleShape_getSize(gfx->line).y};

    sfRectangleShape_setSize(gfx->line, size);
    sfRectangleShape_setOrigin(gfx->line, (sfVector2f){0, size.y / 2});
    sfRectangleShape_setPosition(gfx->line, a);
    sfRectangleShape_setRotation(gfx->line, atan2f(dy, dx) * 180 / M_PI);
    sfRectangleShape_setFillColor(gfx->line, color);
    sfRenderWindow_drawRectangleShape(gfx->win, gfx->line, NULL);
}

static void draw_path_tunnels(gfx_t *gfx, core_t *core)
{
    sfColor gold = sfColor_fromRGB(240, 190, 60);

    sfRectangleShape_setSize(gfx->line, (sfVector2f){1, 4});
    for (int i = 0; i + 1 < core->path_len; i++)
        draw_line(gfx, node_pos(gfx, core, core->path[i]),
            node_pos(gfx, core, core->path[i + 1]), gold);
}

static void draw_tunnels(gfx_t *gfx, core_t *core)
{
    sfColor grey = sfColor_fromRGB(80, 80, 95);

    sfRectangleShape_setSize(gfx->line, (sfVector2f){1, 2});
    for (int i = 0; i < core->num_of_nodes; i++) {
        for (int j = i + 1; j < core->num_of_nodes; j++) {
            if (core->matrix.matrix[i][j] == 1)
                draw_line(gfx, node_pos(gfx, core, i),
                    node_pos(gfx, core, j), grey);
        }
    }
    draw_path_tunnels(gfx, core);
}

static sfColor room_color(core_t *core, int index)
{
    if (index == core->matrix.index_start)
        return sfColor_fromRGB(70, 200, 110);
    if (index == core->matrix.index_end)
        return sfColor_fromRGB(70, 140, 230);
    return sfColor_fromRGB(170, 170, 185);
}

void draw_maze(gfx_t *gfx, core_t *core)
{
    sfVector2f pos;
    sfVector2f label;

    draw_tunnels(gfx, core);
    sfCircleShape_setRadius(gfx->circle, NODE_RADIUS);
    sfCircleShape_setOrigin(gfx->circle,
        (sfVector2f){NODE_RADIUS, NODE_RADIUS});
    for (int i = 0; i < core->num_of_nodes; i++) {
        pos = node_pos(gfx, core, i);
        sfCircleShape_setPosition(gfx->circle, pos);
        sfCircleShape_setFillColor(gfx->circle, room_color(core, i));
        sfRenderWindow_drawCircleShape(gfx->win, gfx->circle, NULL);
        label = (sfVector2f){pos.x + NODE_RADIUS, pos.y - 2.5f * NODE_RADIUS};
        draw_label(gfx, core->matrix.arr_name[i]->name, label, sfWhite);
    }
}
