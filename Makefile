CC = gcc

CFLAGS = -Wall -Wextra -Werror -I.

NAME = crashTech

SRC = main.c \
      $(wildcard Age_data/*.c) \
      $(wildcard Crash_data/*.c) \
      $(wildcard Year_data/*.c)

all: $(NAME)

$(NAME): $(SRC) projet.h
	$(CC) $(CFLAGS) $(SRC) -o $(NAME)

clean:
	rm -f $(NAME)

re: clean all

.PHONY: all clean re