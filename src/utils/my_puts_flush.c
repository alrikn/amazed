/*
** EPITECH PROJECT, 2025
** amazed
** File description:
** my_puts_flush
*/

#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

static int my_strlen(char const *str)
{
    char const *ptr = str;
    int len = 0;

    if (!str)
        return 0;
    while (*ptr != '\0') {
        ptr++;
        len++;
    }
    return (len);
}

static char *my_strcpy(char *dest, char const *src)
{
    char *dest_start = dest;
    char const *src_start = src;

    while (*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
    dest = dest_start;
    src = src_start;
    return dest;
}

/*
** linke the normal my_putstr but it strcat \n at the end of the copy
** create a malloc and add one extra byte
** replace the old '\0' with a '\n', and add the '\0' at the end
*/
int my_puts_flush(char const *str)
{
    int len;
    int written;
    char *copy = NULL;

    if (!str) {
        write(1, "(null)", 6);
        return -1;
    }
    len = my_strlen(str);
    copy = malloc(sizeof(char) * (len + 2));
    if (!copy)
        return -84;
    my_strcpy(copy, str);
    copy[len] = '\n';
    copy[len + 1] = '\0';
    written = write(1, copy, len + 1);
    free(copy);
    if (written != len)
        return -1;
    return 0;
}
