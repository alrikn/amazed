/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** matrix_maker
*/

#include <stdlib.h>

void matrix_free(int **matrix, int width)
{
    if (!matrix)
        return;
    for (int i = 0; i < width; i++)
        free(matrix[i]);
    free(matrix);
}

/*
** this only does square matrixes
*/
int **matrix_maker(int width)
{
    int **matrix = malloc(width * sizeof(int *));

    if (matrix == NULL)
        return NULL;
    for (int i = 0; i < width; i++) {
        matrix[i] = malloc(width * sizeof(int));
        if (matrix[i] == NULL) {
            free(matrix);
            return NULL;
        }
        for (int j = 0; j < width; j++) {
            matrix[i][j] = 0;
        }
    }
    return matrix;
}
