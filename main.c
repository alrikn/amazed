/*
** EPITECH PROJECT, 2025
** bsminishell1
** File description:
** main
*/

#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "my.h"
#include "struct.h"

/*
         node1 node2 node3 node4 node5
    node1  1     0     1     1     0
    node2  0     1     1     0     1
    node3  1     1     1     1     0
    node4  1     0     1     1     0
    node5  0     1     0     0     1

    node1-node3
    node2-node3
    node3-node4
    node4-node1
    node5-node2


*/


void free_core(core_t *core)
{
    if (core->matrix.arr_name) {
        for (int i = 0; core->matrix.arr_name[i]; i++) {
            free(core->matrix.arr_name[i]->name);
            free(core->matrix.arr_name[i]);
        }
        free(core->matrix.arr_name);
    }
    matrix_free(core->matrix.matrix, core->num_of_nodes);
}

int main(int argc, char **argv, char **env)
{
    core_t core = {0};

    parse_file(&core);
    if (core.error_ocurred) {
        free_core(&core);
        return 84;
    }
    bfs_pathfinder(&core);
    free_core(&core);
    if (core.error_ocurred)
        return 84;
    return 0;
}
