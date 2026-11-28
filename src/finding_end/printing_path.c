/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** printing_pathc
*/

#include "my.h"
#include "struct.h"

static bool print_robot(core_t *core, int array_pos, const int robot_num)
{
    if (robot_num >= core->num_of_robots)
        return false;
    my_cooler_putstr("P");
    my_put_nbr(robot_num + 1);
    my_cooler_putstr("-");
    my_cooler_putstr(core->matrix.arr_name[array_pos]->name);
    my_cooler_putstr(" ");
    return true;
}

void robots_moving(core_t *core, const int *path, int updater, int g)
{
    while (g >= 0 && updater >= 0) {
        print_robot(core, path[g], updater);
        updater--;
        g--;
    }
}

/*
** there is not the same
*/
void print_staccato_robot(core_t *core, const int *path, const int path_len)
{
    int updater = 0;
    int g = 0;

    for (int i = 0; i < core->num_of_robots + path_len; i++) {
        updater = i;
        g = path_len - 1;
        robots_moving(core, path, updater, g);
        if (i + 1 != core->num_of_robots + path_len)
            my_cooler_putstr("\n");
    }
}

/*
 ** keeps a copy of the path (start -> end) for the graphic mode
*/
static void save_path(core_t *core, const int *path, const int path_len)
{
    core->path = malloc(sizeof(int) * path_len);
    if (!core->path)
        return;
    for (int i = 0; i < path_len; i++)
        core->path[i] = path[path_len - 1 - i];
    core->path_len = path_len;
}

/*
 ** we start at the end, and since there is only one path per node
 we just move up until we find the start
*/
int path_printer(core_t *core, bool found, int *parent)
{
    int path[core->num_of_nodes + 1];
    int path_len = 0;
    int node = core->matrix.index_end;

    if (!found)
        return error_message(core, parent);
    while (node != -1) {
        path[path_len] = node;
        path_len++;
        node = parent[node];
    }
    save_path(core, path, path_len);
    my_cooler_putstr("#moves\n");
    print_staccato_robot(core, path, path_len - 1);
    free(parent);
    return 0;
}
