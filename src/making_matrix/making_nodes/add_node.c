/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** add_node
*/

#include "my.h"
#include "struct.h"

node_t *add_node(char *name, int x, int y)
{
    node_t *new_node = malloc(sizeof(node_t));

    if (!new_node)
        return NULL;
    new_node->name = my_strdup(name);
    new_node->x_pos = x;
    new_node->y_pos = y;
    return new_node;
}
