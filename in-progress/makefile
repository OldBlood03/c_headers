CC := gcc

INCLUDES := ..

LFLAGS := -fsanitize=undefined,address -lm
CFLAGS := -Wall -Wextra -Werror\
		  -fsanitize=undefined,address $(addprefix -I, $(INCLUDES))\
          -g

CFILES := $(wildcard *.c)
BINS := $(CFILES:.c=.o)

all:
	$(CC) $(CFLAGS) renderer.c -o renderer.o $(LFLAGS)

run: all
	./renderer.o
debug: all
	gdb ./renderer.o
