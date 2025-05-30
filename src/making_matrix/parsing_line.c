/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** parsing_line
*/

#include "my.h"
#include "struct.h"

static void add_to_matrix(core_t *core, char *node_name, int x, int y)
{
    node_t *node = NULL;

    node = add_node(node_name, x, y);
    core->matrix.arr_name = to_node_array(core->matrix.arr_name, node);
    free(node_name);
}

void parse_line(core_t *core, char *line)
{
    int x = 0;
    int y = 0;
    char *node_name = NULL;
    char *copy = my_strdup(line);
    char *x_str = NULL;
    char *y_str = NULL;

    node_name = my_strdup(my_strtok(copy, " \n"));
    x_str = my_strtok(NULL, " ");
    y_str = my_strtok(NULL, " \n");
    if (!x_str || !y_str) {
        x = -84;
        y = -84;
        core->error_ocurred = true;
    } else {
        x = my_str_to_int(x_str);
        y = my_str_to_int(y_str);
    }
    add_to_matrix(core, node_name, x, y);
    free(copy);
}
