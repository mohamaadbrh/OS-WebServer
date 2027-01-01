CC = gcc
CFLAGS = -std=gnu11 -Wall -pthread

SRC = main.c queue.c cache.c http.c file.c special.c server.c pool.c

wserver: $(SRC) $(wildcard *.h)
	$(CC) $(CFLAGS) $(SRC) -o wserver

clean:
	rm -f wserver

.PHONY: clean