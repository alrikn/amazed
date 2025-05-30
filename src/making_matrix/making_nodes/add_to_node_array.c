/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** add_to_node_array
*/

#include "my.h"
#include "struct.h"

node_t **new_node_array_maker(node_t *new_node)
{
    node_t **new_array = malloc(2 * sizeof(node_t *));

    if (!new_array)
        return NULL;
    new_array[0] = new_node;
    new_array[1] = NULL;
    return new_array;
}

/*
 **new node should be already malloced
*/
node_t **to_node_array(node_t **array, node_t *new_node)
{
    int count = 0;
    node_t **new_array = NULL;

    if (array == NULL) {
        return new_node_array_maker(new_node);
    }
    while (array[count] != NULL)
        count++;
    new_array = malloc((count + 2) * sizeof(node_t *));
    if (!new_array)
        return NULL;
    for (int i = 0; i < count; i++) {
        new_array[i] = array[i];
    }
    new_array[count] = new_node;
    new_array[count + 1] = NULL;
    free(array);
    return new_array;
}
