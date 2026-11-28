/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** draw_robots - moves the robots along the path, one turn at a time
*/

#include "my.h"
#include "graphics.h"

void draw_label(gfx_t *gfx, const char *str, sfVector2f pos, sfColor color)
{
    if (!gfx->text)
        return;
    sfText_setString(gfx->text, str);
    sfText_setPosition(gfx->text, pos);
    sfText_setFillColor(gfx->text, color);
    sfRenderWindow_drawText(gfx->win, gfx->text, NULL);
}

static sfColor robot_color(int robot)
{
    static const sfColor palette[] = {
        {66, 165, 245, 255}, {171, 71, 188, 255}, {255, 167, 38, 255},
        {38, 198, 218, 255}, {236, 64, 122, 255}, {156, 204, 101, 255},
    };

    return palette[robot % 6];
}

/*
 ** robot n leaves the start on turn n + 1 (same as the terminal output),
 ** so its progress along the path is just (turn - robot) clamped
*/
static sfVector2f robot_pos(gfx_t *gfx, core_t *core, int robot, float turn)
{
    float progress = turn - robot;
    int last = core->path_len - 1;
    int step = 0;
    float frac = 0;
    sfVector2f a;
    sfVector2f b;

    progress = progress < 0 ? 0 : progress;
    progress = progress > last ? last : progress;
    step = (int)progress;
    frac = progress - step;
    a = node_pos(gfx, core, core->path[step]);
    if (step == last)
        return a;
    b = node_pos(gfx, core, core->path[step + 1]);
    return (sfVector2f){a.x + (b.x - a.x) * frac, a.y + (b.y - a.y) * frac};
}

static void draw_hud(gfx_t *gfx, core_t *core, float turn)
{
    int total = core->num_of_robots + core->path_len - 2;
    int shown = (int)turn > total ? total : (int)turn;
    char buffer[128];

    snprintf(buffer, sizeof(buffer),
        "turn %d / %d   robots %d   [space] restart  [esc] quit",
        shown, total, core->num_of_robots);
    draw_label(gfx, buffer, (sfVector2f){15, 15}, sfWhite);
}

/*
 ** drawn last robot first so P1 is always on top of the pile
*/
void draw_robots(gfx_t *gfx, core_t *core, float turn)
{
    char name[16];
    sfVector2f pos;

    sfCircleShape_setRadius(gfx->circle, ROBOT_RADIUS);
    sfCircleShape_setOrigin(gfx->circle,
        (sfVector2f){ROBOT_RADIUS, ROBOT_RADIUS});
    for (int r = core->num_of_robots - 1; r >= 0; r--) {
        pos = robot_pos(gfx, core, r, turn);
        sfCircleShape_setPosition(gfx->circle, pos);
        sfCircleShape_setFillColor(gfx->circle, robot_color(r));
        sfRenderWindow_drawCircleShape(gfx->win, gfx->circle, NULL);
        snprintf(name, sizeof(name), "P%d", r + 1);
        draw_label(gfx, name, (sfVector2f){pos.x - 8, pos.y + 8},
            robot_color(r));
    }
    draw_hud(gfx, core, turn);
}
