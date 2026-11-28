/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** graphics - window setup and main loop
*/

#include "my.h"
#include "graphics.h"

/*
 ** the robots are big red squares with a white border
*/
static sfRectangleShape *make_robot_square(void)
{
    sfRectangleShape *square = sfRectangleShape_create();

    sfRectangleShape_setSize(square, (sfVector2f){ROBOT_SIZE, ROBOT_SIZE});
    sfRectangleShape_setOrigin(square,
        (sfVector2f){ROBOT_SIZE / 2, ROBOT_SIZE / 2});
    sfRectangleShape_setFillColor(square, sfColor_fromRGB(220, 30, 30));
    sfRectangleShape_setOutlineColor(square, sfWhite);
    sfRectangleShape_setOutlineThickness(square, 2);
    return square;
}

static int init_gfx(gfx_t *gfx, core_t *core)
{
    sfVideoMode mode = {{WIN_W, WIN_H}, 32};

    gfx->win = sfRenderWindow_create(mode, "amazed", sfClose, sfWindowed,
        NULL);
    if (!gfx->win)
        return 84;
    sfRenderWindow_setFramerateLimit(gfx->win, 60);
    gfx->font = sfFont_createFromFile(FONT_PATH);
    if (gfx->font) {
        gfx->text = sfText_create(gfx->font);
        sfText_setCharacterSize(gfx->text, 13);
    }
    gfx->clock = sfClock_create();
    gfx->circle = sfCircleShape_create();
    gfx->line = sfRectangleShape_create();
    gfx->square = make_robot_square();
    compute_layout(gfx, core);
    return 0;
}

static void destroy_gfx(gfx_t *gfx)
{
    if (gfx->text)
        sfText_destroy(gfx->text);
    if (gfx->font)
        sfFont_destroy(gfx->font);
    sfRectangleShape_destroy(gfx->line);
    sfRectangleShape_destroy(gfx->square);
    sfCircleShape_destroy(gfx->circle);
    sfClock_destroy(gfx->clock);
    sfRenderWindow_destroy(gfx->win);
}

static void handle_events(gfx_t *gfx)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(gfx->win, &event)) {
        if (event.type == sfEvtClosed ||
        (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape))
            sfRenderWindow_close(gfx->win);
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeySpace)
            sfClock_restart(gfx->clock);
    }
}

/*
 ** opens a window and animates the robots going from ##start to ##end
*/
int run_graphics(core_t *core)
{
    gfx_t gfx = {0};
    float turn = 0;

    if (init_gfx(&gfx, core) != 0)
        return 84;
    while (sfRenderWindow_isOpen(gfx.win)) {
        handle_events(&gfx);
        turn = sfTime_asSeconds(sfClock_getElapsedTime(gfx.clock)) /
            TURN_TIME;
        sfRenderWindow_clear(gfx.win, sfColor_fromRGB(25, 25, 35));
        draw_maze(&gfx, core);
        draw_robots(&gfx, core, turn);
        sfRenderWindow_display(gfx.win);
    }
    destroy_gfx(&gfx);
    return 0;
}
