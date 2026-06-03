# Group Chat Application

A simple TCP group chat in C. One server broadcasts messages to every connected client; each client runs a background thread for incoming messages while you type on stdin.

## Build

```bash
make
```

## Run

Terminal 1 — start the server:

```bash
./server
```

Terminal 2+ — start clients (default host `127.0.0.1`):

```bash
./client
./client 192.168.1.10   # remote server
```

1. Pick a username when prompted.
2. Type messages; everyone else sees `[username] message`.
3. Type `/quit` to leave.

## Limits

- Up to 32 clients
- Messages and usernames up to 512 / 32 characters
- Port **8080** (change `CHAT_PORT` in `socketUtil.h`)
