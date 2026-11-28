/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** just a place to hold structs so that my.h is'nt bloated
*/

#ifndef STRUCT_H
    #define STRUCT_H
    #include <stdbool.h>
    #include <time.h>


/*
 ** we are not acrually using x_pos and y_pos but please fill them anyways,
 or if the don't specify them make them equal to -84
*/
typedef struct node {
    char *name;
    int x_pos;
    int y_pos;
} node_t;

typedef struct error_checker {
    bool start_init;
    bool end_init;
} error_checker_t;

/*
 **the matrix will always be symmetric cus biderctional
 **you go through it with indexes
 **index start and end keep where the end and start of the maze is.
 **the info about the nodes is kept in array_names.
 ** please NULL terminate it.
*/
typedef struct matrix {
    node_t **arr_name;
    int **matrix;
    int index_start;
    int index_end;
} matrix_t;

typedef struct bfs {
    int front;
    int back;
    int current;
} bfs_t;

typedef struct core {
    int num_of_nodes;
    int num_of_robots;
    matrix_t matrix;
    bool error_ocurred;
    bfs_t bfs_handle;
    bool links_exist;
    error_checker_t init;
    bool graphic;
    int *path;
    int path_len;
} core_t;

#endif
