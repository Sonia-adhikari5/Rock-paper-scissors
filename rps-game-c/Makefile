CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic

all: rps test_rps

rps: main.c rps.c rps.h
	$(CC) $(CFLAGS) -o rps main.c rps.c

test_rps: test_rps.c rps.c rps.h
	$(CC) $(CFLAGS) -o test_rps test_rps.c rps.c

test: test_rps
	./test_rps

run: rps
	./rps

clean:
	rm -f rps test_rps

.PHONY: all test run clean
