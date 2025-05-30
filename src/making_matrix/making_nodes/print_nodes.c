/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** print_nodes
*/

#include "my.h"
#include "struct.h"


void matrix_print(int **matrix, int width)
{
    if (matrix == NULL)
        return;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < width; j++) {
            my_put_nbr(matrix[i][j]);
            my_cooler_putstr(" ");
        }
        my_cooler_putstr("\n");
    }
}

static void print_node(core_t *core, int index)
{
    my_cooler_putstr(core->matrix.arr_name[index]->name);
    my_cooler_putstr(" ");
    my_put_nbr(core->matrix.arr_name[index]->x_pos);
    my_cooler_putstr(" ");
    my_put_nbr(core->matrix.arr_name[index]->y_pos);
    my_cooler_putstr("\n");
}

static void error_helper(core_t *core, int index, error_checker_t temp_err)
{
    while (core->matrix.arr_name[index]) {
        if (core->matrix.arr_name[index]->y_pos < 0 ||
        core->matrix.arr_name[index]->x_pos < 0)
            break;
        if (index == core->matrix.index_end && core->init.end_init) {
            my_cooler_putstr("##end\n");
            temp_err.end_init = true;
        }
        if (index == core->matrix.index_start && core->init.start_init) {
            my_cooler_putstr("##start\n");
            temp_err.start_init = true;
        }
        print_node(core, index);
        index++;
    }
    if (!temp_err.end_init)
        core->error_ocurred = true;
    if (!temp_err.start_init)
        core->error_ocurred = true;
}

/*
 ** this is just for error checking
*/
int print_node_array(core_t *core)
{
    int index = 0;
    error_checker_t temp_err = {0};

    my_cooler_putstr("#rooms\n");
    if (!core->matrix.arr_name) {
        core->error_ocurred = true;
        return -1;
    }
    error_helper(core, index, temp_err);
    return 0;
}
