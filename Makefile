# Compiler and flags
CC = gcc
# J'ai retiré le -c et ajouté -I./src pour qu'il trouve toujours tes fichiers .h
CFLAGS = -Wall -Wextra -Werror -I./include

# Executable name
TARGET = Flip7

# Source files : On cherche à la racine ET dans le dossier src
SRCS = main.c $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Link object files into final executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

	Symboles

	Pour trouver les définitions et les références des fonctions et autres symboles de ce fichier, cliquez sur un symbole ci-dessous ou dans le code.


	r
	R
	fonction
	demanderNumberPlayers
	fonction
	initPlayers
# Pattern rule: build .o from .c
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean object files
clean:
	rm -f $(OBJS)

# Full clean (objects + executable)
fclean: clean
	rm -f $(TARGET)

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re
