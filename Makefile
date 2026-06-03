CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS_CLIENT = -pthread

all: client server

client: client.c socketUtil.c socketUtil.h
	$(CC) $(CFLAGS) client.c socketUtil.c -o client $(LDFLAGS_CLIENT)

server: server.c socketUtil.c socketUtil.h
	$(CC) $(CFLAGS) server.c socketUtil.c -o server

clean:
	rm -f client server *.o

.PHONY: all clean
