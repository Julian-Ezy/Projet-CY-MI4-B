CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -I.
TARGET  = crashTech
SRC     = main.c stat.c choix_utilisateur.c
OBJ     = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c projet.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean