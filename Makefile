CC = gcc
CFLAGS = -Wall -Wextra

all: client server

client: client.c socketUtil.c
	$(CC) $(CFLAGS) client.c socketUtil.c -o client

server: server.c socketUtil.c
	$(CC) $(CFLAGS) server.c socketUtil.c -o server

clean:
	rm -f client server *.o