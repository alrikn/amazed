##
## EPITECH PROJECT, 2024
## amazed
## File description:
## Makefile
##

LIB_NAME = libmy.a
NAME = amazed

SRC = ./main.c \
	./src/finding_end/bfs_algorithm.c \
	./src/finding_end/printing_path.c \
	./src/graphics/graphics.c \
	./src/graphics/layout.c \
	./src/graphics/draw_maze.c \
	./src/graphics/draw_robots.c \
	./src/making_matrix/parsing_file.c \
	./src/making_matrix/parsing_links.c \
	./src/making_matrix/making_nodes/add_node.c \
	./src/making_matrix/making_nodes/add_to_node_array.c \
	./src/making_matrix/making_nodes/print_nodes.c \
	./src/making_matrix/parsing_line.c \
	./src/utils/str_to_word_array_specific.c \
	./src/utils/first_char.c \
	./src/utils/my_cooler_putstr.c \
	./src/utils/my_put_nbr.c \
	./src/utils/str_to_word_array.c \
	./src/utils/last_char.c \
	./src/utils/my_num_to_str.c \
	./src/utils/my_numlen.c \
	./src/utils/my_revstr.c \
	./src/utils/my_strcat.c \
	./src/utils/my_strcpy.c \
	./src/utils/my_str_to_int.c \
	./src/utils/my_strlen.c \
	./src/utils/my_strncpy.c \
	./src/utils/my_str_to_float.c \
	./src/utils/my_strncmp.c \
	./src/utils/my_move_to_char.c \
	./src/utils/my_strtok.c \
	./src/utils/my_int_to_str.c \
	./src/utils/ascii_to_sum.c \
	./src/utils/my_strcmp.c \
	./src/utils/my_strdup.c \
	./src/utils/free_array.c \
	./src/utils/print_array.c \
	./src/utils/add_to_array.c \
	./src/utils/contains.c \
	./src/utils/my_puts_flush.c \
	./src/utils/matrix_maker.c \

CC = gcc
OBJ = $(SRC:.c=.o)
CFLAGS = -Wall -g
INCLUDE_PATH = ./include/
LDFLAGS = -I$(INCLUDE_PATH)
CSFML = -lcsfml-graphics -lcsfml-window -lcsfml-system -lm
DESTINATION = -I$(INCLUDE_PATH) -L. -lmy $(CSFML)

all: $(NAME)

$(NAME): $(LIB_NAME)
	$(CC) $(CFLAGS) -o $(NAME) $(SRC) $(DESTINATION)

$(LIB_NAME): $(OBJ)
	ar -rc $(LIB_NAME) $(OBJ)

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(LDFLAGS)

clean:
	rm -f $(OBJ)
	rm -f *.gc*

fclean: clean
	rm -f $(LIB_NAME)
	rm -f $(NAME)

re: fclean $(LIB_NAME) $(NAME)

compile:
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS)

coverage: tests_run
	gcovr -r .
	gcovr -r . --branches

.PHONY: all re compile coverage fclean clean tester
