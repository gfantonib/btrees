CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LDFLAGS = -lm

btree: main.o bst.o traverse.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

main.o: main.c bst.h traverse.h
	$(CC) $(CFLAGS) -c main.c

bst.o: bst.c bst.h
	$(CC) $(CFLAGS) -c bst.c

traverse.o: traverse.c traverse.h bst.h
	$(CC) $(CFLAGS) -c traverse.c

leaks: btree
	MallocStackLogging=1 leaks --atExit -- ./btree 10

clean:
	rm -f *.o btree

.PHONY: clean leaks
