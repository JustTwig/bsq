CC=cc
CFLAGS=-Wall -Wextra -Werror

CFILES= main.c read_file.c process_file.c grid_helpers.c map_data_getting.c char_checkers.c get_header.c solver.c solver_helpers.c

OBJECTS = $(CFILES:.c=.o)

NAME=bsq

all:$(NAME)

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

%.o:%.c bsq.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re