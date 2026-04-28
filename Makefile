CFLAGS=-Wall -Wextra -pedantic -std=c99 -ggdb

.PHONY: all

all: demo.c bin
	$(CC) $(CFLAGS) $< -o bin/demo

bin:
	mkdir -p $@
