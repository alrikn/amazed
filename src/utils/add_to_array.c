/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** add_to_array
*/

#include <stdlib.h>
#include <string.h>

char **new_array_maker(char *new_str)
{
    char **new_array = malloc(2 * sizeof(char *));

    if (!new_array)
        return NULL;
    new_array[0] = new_str;
    new_array[1] = NULL;
    return new_array;
}

/*
 ** reallocates array so that it fits a new str
 ** the new_str should be malloced as well
*/
char **add_to_array(char **array, char *new_str)
{
    int count = 0;
    char **new_array = NULL;

    if (array == NULL) {
        return new_array_maker(new_str);
    }
    while (array[count] != NULL)
        count++;
    new_array = malloc((count + 2) * sizeof(char *));
    if (!new_array)
        return NULL;
    for (int i = 0; i < count; i++) {
        new_array[i] = array[i];
    }
    new_array[count] = new_str;
    new_array[count + 1] = NULL;
    free(array);
    return new_array;
}
