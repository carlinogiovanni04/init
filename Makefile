CC = clang
SRC = examples/example.c
CFLAGS = -std=c99 -fsanitize=address -Iinclude -g -O0 -Wall -Wextra -Werror  

all:
	@mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o bin/example
