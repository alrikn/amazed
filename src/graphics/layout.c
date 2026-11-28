/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** layout - maps the room coordinates to the window
*/

#include "my.h"
#include "graphics.h"

sfVector2f node_pos(gfx_t *gfx, core_t *core, int index)
{
    node_t *node = core->matrix.arr_name[index];
    sfVector2f pos;

    pos.x = gfx->off_x + (node->x_pos - gfx->min_x) * gfx->scale;
    pos.y = gfx->off_y + (node->y_pos - gfx->min_y) * gfx->scale;
    return pos;
}

/*
 ** fills min with the smallest x / y and size with the width / height
*/
static void find_bounds(core_t *core, sfVector2f *min, sfVector2f *size)
{
    float max_x = core->matrix.arr_name[0]->x_pos;
    float max_y = core->matrix.arr_name[0]->y_pos;
    node_t *node = NULL;

    min->x = max_x;
    min->y = max_y;
    for (int i = 0; core->matrix.arr_name[i]; i++) {
        node = core->matrix.arr_name[i];
        min->x = node->x_pos < min->x ? node->x_pos : min->x;
        min->y = node->y_pos < min->y ? node->y_pos : min->y;
        max_x = node->x_pos > max_x ? node->x_pos : max_x;
        max_y = node->y_pos > max_y ? node->y_pos : max_y;
    }
    size->x = max_x - min->x;
    size->y = max_y - min->y;
}

/*
 ** fits every room inside the window while keeping the aspect ratio
*/
void compute_layout(gfx_t *gfx, core_t *core)
{
    sfVector2f min;
    sfVector2f size;
    float avail_w = WIN_W - 2 * MARGIN;
    float avail_h = WIN_H - 2 * MARGIN;
    float sx = 1;
    float sy = 1;

    find_bounds(core, &min, &size);
    sx = size.x > 0 ? avail_w / size.x : avail_w;
    sy = size.y > 0 ? avail_h / size.y : avail_h;
    gfx->scale = sx < sy ? sx : sy;
    gfx->min_x = min.x;
    gfx->min_y = min.y;
    gfx->off_x = MARGIN + (avail_w - size.x * gfx->scale) / 2;
    gfx->off_y = MARGIN + (avail_h - size.y * gfx->scale) / 2;
}
