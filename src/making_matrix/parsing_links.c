/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** make_links
*/

#include "my.h"
#include "struct.h"

int node_counter(core_t *core)
{
    int i = 0;

    if (!core->matrix.arr_name) {
        core->error_ocurred = true;
        return -84;
    }
    while (core->matrix.arr_name[i] != NULL)
        i++;
    return i;
}

int find_index_position(core_t *core, char *name)
{
    int index_pos = 0;

    while (core->matrix.arr_name[index_pos] != NULL &&
    my_strcmp(name, core->matrix.arr_name[index_pos]->name) != 0)
        index_pos++;
    if (core->matrix.arr_name[index_pos]) {
        return index_pos;
    }
    core->error_ocurred = true;
    return -84;
}

void update_matrix(core_t *core, int pos_1, int pos_2)
{
    core->matrix.matrix[pos_1][pos_2] = 1;
    core->matrix.matrix[pos_2][pos_1] = 1;
}

static int print_link(char *line)
{
    int i = 0;

    while (line[i] && line[i] != '\n')
        i++;
    if (line[i] == '\n')
        line[i] = '\0';
    my_puts_flush(line);
    return 0;
}

/*
**To do:
**Remove my_strtok and replace it with a func for this use case
*/
static int make_link(core_t *core, char *line)
{
    char *copy = my_strdup(line);
    int fake_num = print_link(copy);
    char *first_name = my_strtok(copy, "-");
    char *last_name = my_strtok(NULL, "\n\0");
    int index_one = find_index_position(core, first_name);
    int index_two = find_index_position(core, last_name);

    if (index_one < 0 || index_two < 0 || index_one == index_two) {
        core->error_ocurred = true;
        free(copy);
        return -84;
    }
    if (fake_num != 0)
        return -84;
    update_matrix(core, index_one, index_two);
    free(copy);
    return 0;
}

static void initializing(core_t *core)
{
    core->num_of_nodes = node_counter(core);
    if (core->num_of_nodes < 1) {
        core->error_ocurred = true;
        return;
    }
    core->matrix.matrix = matrix_maker(core->num_of_nodes);
    print_node_array(core);
    core->links_exist = true;
}

int going_through_links(core_t *core, char **line, size_t *n)
{
    int read = 0;

    initializing(core);
    if (core->error_ocurred)
        return -84;
    my_cooler_putstr("#tunnels\n");
    while (read != -1) {
        if (*line[0] == '#') {
            read = getline(line, n, stdin);
            continue;
        }
        if (*line[0] == '\n')
            return -84;
        if (!contains(*line, "-")) {
            return -84;
        } else
            make_link(core, *line);
        read = getline(line, n, stdin);
    }
    return 0;
}
