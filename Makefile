CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -D_POSIX_C_SOURCE=200809L
AR=ar
ARFLAGS=rcs
SRC=$(shell find src -name '*.c' | sort)
OBJ=$(patsubst src/%.c,build/%.o,$(SRC))
LIB=build/libfalcon.a
all: $(LIB) build/hello build/users
$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^
build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
build/hello: examples/hello.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@
build/users: examples/users.c $(LIB)
	$(CC) $(CFLAGS) $< $(LIB) -o $@
clean:
	rm -rf build
.PHONY: all clean
