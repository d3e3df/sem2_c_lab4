CC = gcc
CFLAGS = -Wall -Wextra -g

all: main test

main: main.o btree.o
	$(CC) $(CFLAGS) -o main main.o btree.o

test: test.o btree.o
	$(CC) $(CFLAGS) -o test test.o btree.o
	./test

main.o: main.c btree.h
	$(CC) $(CFLAGS) -c main.c

btree.o: btree.c btree.h
	$(CC) $(CFLAGS) -c btree.c

test.o: test.c btree.h
	$(CC) $(CFLAGS) -c test.c

clean:
	rm -f *.o main test

run: main
	./main

file: main
	./main input.txt output.txt
	cat output.txt

.PHONY: clean test run file