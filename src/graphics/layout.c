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

static void find_bounds(core_t *core, sfFloatRect *box)
{
    float max_x = core->matrix.arr_name[0]->x_pos;
    float max_y = core->matrix.arr_name[0]->y_pos;
    node_t *node = NULL;

    box->left = max_x;
    box->top = max_y;
    for (int i = 0; core->matrix.arr_name[i]; i++) {
        node = core->matrix.arr_name[i];
        box->left = node->x_pos < box->left ? node->x_pos : box->left;
        box->top = node->y_pos < box->top ? node->y_pos : box->top;
        max_x = node->x_pos > max_x ? node->x_pos : max_x;
        max_y = node->y_pos > max_y ? node->y_pos : max_y;
    }
    box->width = max_x - box->left;
    box->height = max_y - box->top;
}

/*
 ** fits every room inside the window while keeping the aspect ratio
*/
void compute_layout(gfx_t *gfx, core_t *core)
{
    sfFloatRect box;
    float avail_w = WIN_W - 2 * MARGIN;
    float avail_h = WIN_H - 2 * MARGIN;
    float sx = 1;
    float sy = 1;

    find_bounds(core, &box);
    sx = box.width > 0 ? avail_w / box.width : avail_w;
    sy = box.height > 0 ? avail_h / box.height : avail_h;
    gfx->scale = sx < sy ? sx : sy;
    gfx->min_x = box.left;
    gfx->min_y = box.top;
    gfx->off_x = MARGIN + (avail_w - box.width * gfx->scale) / 2;
    gfx->off_y = MARGIN + (avail_h - box.height * gfx->scale) / 2;
}
