CC := gcc

INCLUDES := ..

LFLAGS := -fsanitize=undefined,address
CFLAGS := -Wall -Wextra -Wpedantic -Werror -Wformat=2 -Wshadow\
          -Wlogical-op -Wshift-overflow=2 -Wduplicated-cond -Wcast-align\
          -Wcast-qual -Wconversion -Wundef -Wstrict-prototypes -Wmissing-prototypes\
          -Wmissing-declarations -Wvla -Wfloat-equal -Wunreachable-code\
          -fanalyzer -fno-analyzer-state-merge -fno-analyzer-state-purge\
		  --param=analyzer-max-recursion-depth=1000\
		  -fsanitize=undefined,address $(addprefix -I, $(INCLUDES))

CFILES := $(wildcard *.c)
BINS := $(CFILES:.c=.o)

all: $(BINS)
	$(foreach bin, $(BINS), ./$(bin);)

darray: darray_tests.o
	./darray_tests.o

matrix: matrix_tests.o
	./matrix_tests.o

%.o:%.c
	$(CC) $(CFLAGS) $^ -o $@ $(LFLAGS)

dynamic_array:
