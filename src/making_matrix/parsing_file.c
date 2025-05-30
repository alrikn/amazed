/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** parsing_file
*/

#include "my.h"
#include "struct.h"

static void printing_robots(core_t *core)
{
    my_cooler_putstr("#number_of_robots\n");
    my_put_nbr(core->num_of_robots);
    my_cooler_putstr("\n");
}

int num_of_robots(core_t *core, char *line)
{
    char *copy = my_strdup(line);
    char *num_str = my_strtok(copy, "\n");
    int num = -1;

    if (!num_str) {
        core->error_ocurred = true;
        free(copy);
        return 84;
    }
    num = my_str_to_int(copy);
    if (num < 1) {
        core->error_ocurred = true;
        free(copy);
        return 84;
    }
    core->num_of_robots = num;
    free(copy);
    printing_robots(core);
    return 0;
}

/*
** we assume previous line was ##start
*/
int get_start(core_t *core, char **line, size_t *n)
{
    int index_pos = 0;
    int read = getline(line, n, stdin);

    while (read != -1) {
        if (*line[0] != '#')
            break;
        read = getline(line, n, stdin);
    }
    if (read < 0) {
        core->error_ocurred = true;
        return -1;
    }
    parse_line(core, *line);
    while (core->matrix.arr_name[index_pos] != NULL)
        index_pos++;
    index_pos--;
    core->matrix.index_start = index_pos;
    return getline(line, n, stdin);
}

/*
 ** we assume previous line was ##end
*/
int get_end(core_t *core, char **line, size_t *n)
{
    int read = getline(line, n, stdin);
    int index_pos = 0;

    while (read != -1) {
        if (*line[0] != '#')
            break;
        read = getline(line, n, stdin);
    }
    if (read < 0) {
        core->error_ocurred = true;
        return -1;
    }
    parse_line(core, *line);
    while (core->matrix.arr_name[index_pos] != NULL)
        index_pos++;
    index_pos--;
    core->matrix.index_end = index_pos;
    return getline(line, n, stdin);
}

static int process_file(core_t *core, char **line, size_t *n)
{
    if (my_strcmp("##start\n", *line) == 0) {
        if (core->init.start_init)
            core->error_ocurred = true;
        core->init.start_init = true;
        return get_start(core, line, n);
    }
    if (my_strcmp("##end\n", *line) == 0) {
        if (core->init.end_init)
            core->error_ocurred = true;
        core->init.end_init = true;
        return get_end(core, line, n);
    }
    return -1;
}

static int do_checks(core_t *core, char **line, size_t *n)
{
    if (my_strcmp("##start\n", *line) == 0 ||
    my_strcmp("##end\n", *line) == 0) {
        process_file(core, line, n);
    } else
        return getline(line, n, stdin);
    return 0;
}

static int updating_robots(core_t *core, char **line, size_t *n)
{
    int read;

    read = getline(line, n, stdin);
    while (read != -1) {
        if (*line[0] != '#') {
            break;
        }
        read = getline(line, n, stdin);
    }
    if (read == -1) {
        core->error_ocurred = true;
        return -1;
    }
    num_of_robots(core, *line);
    read = getline(line, n, stdin);
    return read;
}

static int error_checker(core_t *core, char **line, size_t *n, int read)
{
    if (*line[0] == '#') {
        return do_checks(core, line, n);
    }
    if (*line[0] == '\n') {
        core->error_ocurred = true;
        return -1;
    }
    if (!contains(*line, "-")) {
        parse_line(core, *line);
    } else {
        if ((!core->init.end_init || !core->init.start_init) ||
        (going_through_links(core, line, n) == -84)) {
            core->error_ocurred = true;
        }
        return -1;
    }
    read = getline(line, n, stdin);
    return read;
}

int parse_file(core_t *core)
{
    char *line = NULL;
    size_t n;
    int read = updating_robots(core, &line, &n);

    while (read != -1) {
        read = error_checker(core, &line, &n, read);
        if (core->error_ocurred)
            break;
    }
    if (!core->links_exist || !core->init.end_init || !core->init.start_init) {
        core->error_ocurred = true;
        print_node_array(core);
    }
    return free(line), 0;
}
