/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** bfs_algorithm
*/

#include "my.h"
#include "struct.h"

static int *make_parent_array(core_t *core)
{
    int *parent = malloc(sizeof(int) * (core->num_of_nodes + 1));

    for (int i = 0; i < core->num_of_nodes; i++)
        parent[i] = -1;
    return parent;
}

static bool *make_visited_array(core_t *core)
{
    bool *visited = malloc(sizeof(bool) * (core->num_of_nodes + 1));

    for (int i = 0; i < core->num_of_nodes; i++)
        visited[i] = false;
    return visited;
}

void checking_connections(core_t *core, bool *visited, int *queue, int *parent)
{
    for (int i = 0; i < core->num_of_nodes; i++) {
        if (core->bfs_handle.current != i &&
        core->matrix.matrix[core->bfs_handle.current][i] == 1 && !visited[i]) {
            queue[core->bfs_handle.back] = i;
            core->bfs_handle.back++;
            visited[i] = true;
            parent[i] = core->bfs_handle.current;
        }
    }
}

int error_message(core_t *core, int *parent)
{
    my_cooler_putstr("No path found\n");
    my_cooler_putstr("starting node = ");
    my_cooler_putstr(core->matrix.arr_name[core->matrix.index_start]->name);
    my_cooler_putstr("\n");
    my_cooler_putstr("ending node = ");
    my_cooler_putstr(core->matrix.arr_name[core->matrix.index_start]->name);
    my_cooler_putstr("\n");
    core->error_ocurred = true;
    free(parent);
    return -84;
}

/*
 **how this works:
 ** we run everything at the same time in one loop
 ** we keep track of which nodes we've already been to
 so that we don't go core->bfs_handle.back there
 **
*/
int bfs_pathfinder(core_t *core)
{
    int *queue = malloc(sizeof(int) * (core->num_of_nodes + 1));
    bool *visited = make_visited_array(core);
    int *parent = make_parent_array(core);
    bool found = false;

    queue[core->bfs_handle.back] = core->matrix.index_start;
    core->bfs_handle.back++;
    visited[core->matrix.index_start] = true;
    while (core->bfs_handle.front < core->bfs_handle.back) {
        core->bfs_handle.current = queue[core->bfs_handle.front];
        core->bfs_handle.front++;
        if (core->bfs_handle.current == core->matrix.index_end) {
            found = true;
            break;
        }
        checking_connections(core, visited, queue, parent);
    }
    free(visited);
    free(queue);
    return path_printer(core, found, parent);
}
