# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -c

# Executable name
TARGET = app

# Source and object files
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Link object files into final executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# Pattern rule: build .o from .c (in root directory)
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

# Clean object files
clean:
	rm -f $(OBJS)

# Full clean (objects + executable)
fclean: clean
	rm -f $(TARGET)

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re
