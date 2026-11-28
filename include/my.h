/*
** EPITECH PROJECT, 2024
** fake_my_hunter
** File description:
** my
*/

#ifndef INCLUDED_MY_H
    #define INCLUDED_MY_H
    #include <stdlib.h>
    #include "struct.h"
    #include <unistd.h>
    #include <fcntl.h>
    #include <dirent.h>
    #include <string.h>
    #include <string.h>
    #include <sys/types.h>
    #include <time.h>
    #include <sys/wait.h>
    #include <stdbool.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <sys/stat.h>

    #define READ 0
    #define WRITE 1


char *num_to_str(int num);
int num_len(int nb);
char *my_revstr(char *str);
int my_cooler_putstr(char const *str);
char *my_strcat(char *dest, char const *str);
char *my_strcpy(char *dest, char const *src);
int my_strncmp(char const *s1, char const *s2, int n);
char *my_strncpy(char *dest, char const *src, int n);
char *my_move_to_char(const char *str, int c);
char *my_strncpy(char *dest, char const *src, int n);
int my_strlen(char const *str);
int my_str_to_int(const char *str);
int my_strcmp(const char *str1, const char *str2);
char *my_strdup(char const *src);
char *my_get_time(void);
double my_str_to_float(const char *str, char **endptr);
char *my_strtok(char *str, const char *delim);
char *my_int_to_str(long int num);
int my_puts_flush(char const *str);
int ascci_to_sum(const char *str);
char **my_str_to_word_array(char const *str);
char *last_char(const char *str, char character);
long my_put_nbr(long nb);
int **matrix_maker(int width);
int argc_counter(char **array);
int print_array(char **array);
int free_array(char **array);
void matrix_free(int **matrix, int width);
void matrix_print(int **matrix, int width);
bool contains(const char *big, const char *small);
char **my_str_to_word_array_specific(char const *str, char spec_letter);
char *first_char(const char *str, const char c);
char **add_to_array(char **array, char *new_str);
node_t **to_node_array(node_t **array, node_t *new_node);
node_t *add_node(char *name, int x, int y);
void parse_line(core_t *core, char *line);
int parse_file(core_t *core);
int print_node_array(core_t *core);
int going_through_links(core_t *core, char **line, size_t *n);
int node_counter(core_t *core);
int bfs_pathfinder(core_t *core);
int error_message(core_t *core, int *parent);
int path_printer(core_t *core, bool found, int *parent);
int run_graphics(core_t *core);
#endif
