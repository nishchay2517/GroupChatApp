#include "socketUtil.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

typedef struct {
    int fd;
    char name[MAX_NAME_LEN];
    int named;
    char line_buf[MAX_MSG_LEN];
    size_t line_len;
} Client;

static Client clients[MAX_CLIENTS];
static int client_count;

static void remove_client(int index) {
    close(clients[index].fd);
    if (index < client_count - 1) {
        clients[index] = clients[client_count - 1];
    }
    client_count--;
}

static void broadcast(int except_fd, const char *message) {
    size_t len = strlen(message);
    for (int i = 0; i < client_count; i++) {
        if (clients[i].fd == except_fd || !clients[i].named) {
            continue;
        }
        if (send(clients[i].fd, message, len, 0) < 0) {
            perror("send");
        }
    }
}

static void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

static int add_client(int fd) {
    if (client_count >= MAX_CLIENTS) {
        const char *full = "Server is full. Try again later.\n";
        send(fd, full, strlen(full), 0);
        close(fd);
        return -1;
    }
    Client *c = &clients[client_count++];
    c->fd = fd;
    c->name[0] = '\0';
    c->named = 0;
    c->line_buf[0] = '\0';
    c->line_len = 0;
    const char *prompt = "Enter your username: ";
    send(fd, prompt, strlen(prompt), 0);
    return 0;
}

static void handle_line(Client *c, char *line) {
    trim_newline(line);
    if (line[0] == '\0') {
        return;
    }

    if (!c->named) {
        strncpy(c->name, line, MAX_NAME_LEN - 1);
        c->name[MAX_NAME_LEN - 1] = '\0';
        c->named = 1;

        char welcome[MAX_MSG_LEN + 64];
        snprintf(welcome, sizeof(welcome),
                 "Welcome, %s! Type messages to chat. Others use /quit to leave.\n",
                 c->name);
        send(c->fd, welcome, strlen(welcome), 0);

        char notice[MAX_MSG_LEN + 64];
        snprintf(notice, sizeof(notice), "*** %s joined the chat ***\n", c->name);
        broadcast(c->fd, notice);
        printf("%s joined (%d clients)\n", c->name, client_count);
        return;
    }

    if (strcmp(line, "/quit") == 0) {
        char notice[MAX_MSG_LEN + 64];
        snprintf(notice, sizeof(notice), "*** %s left the chat ***\n", c->name);
        broadcast(c->fd, notice);
        printf("%s left\n", c->name);
        for (int i = 0; i < client_count; i++) {
            if (&clients[i] == c) {
                remove_client(i);
                break;
            }
        }
        return;
    }

    char outgoing[MAX_MSG_LEN + MAX_NAME_LEN + 8];
    snprintf(outgoing, sizeof(outgoing), "[%s] %s\n", c->name, line);
    broadcast(-1, outgoing);
    printf("%s", outgoing);
}

static void consume_data(Client *c) {
    char buf[256];
    ssize_t n = recv(c->fd, buf, sizeof(buf), 0);
    if (n <= 0) {
        if (c->named) {
            char notice[MAX_MSG_LEN + 64];
            snprintf(notice, sizeof(notice), "*** %s disconnected ***\n", c->name);
            broadcast(c->fd, notice);
            printf("%s disconnected\n", c->name);
        }
        for (int i = 0; i < client_count; i++) {
            if (&clients[i] == c) {
                remove_client(i);
                break;
            }
        }
        return;
    }

    for (ssize_t i = 0; i < n; i++) {
        char ch = buf[i];
        if (ch == '\n') {
            c->line_buf[c->line_len] = '\0';
            handle_line(c, c->line_buf);
            c->line_len = 0;
            c->line_buf[0] = '\0';
        } else if (c->line_len < MAX_MSG_LEN - 1) {
            c->line_buf[c->line_len++] = ch;
        }
    }
}

int main(void) {
    int server_fd = tcp_socket();
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    if (set_reuse_addr(server_fd) < 0) {
        perror("setsockopt");
    }

    struct sockaddr_in addr = ipv4_addr(NULL, CHAT_PORT);
    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 10) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Group chat server listening on port %d\n", CHAT_PORT);

    fd_set read_fds;
    int max_fd = server_fd;

    for (;;) {
        FD_ZERO(&read_fds);
        FD_SET(server_fd, &read_fds);
        max_fd = server_fd;

        for (int i = 0; i < client_count; i++) {
            FD_SET(clients[i].fd, &read_fds);
            if (clients[i].fd > max_fd) {
                max_fd = clients[i].fd;
            }
        }

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("select");
            break;
        }

        if (FD_ISSET(server_fd, &read_fds)) {
            int client_fd = accept(server_fd, NULL, NULL);
            if (client_fd < 0) {
                perror("accept");
                continue;
            }
            if (add_client(client_fd) == 0) {
                printf("New connection (fd %d)\n", client_fd);
            }
        }

        for (int i = client_count - 1; i >= 0; i--) {
            if (FD_ISSET(clients[i].fd, &read_fds)) {
                consume_data(&clients[i]);
            }
        }
    }

    for (int i = client_count - 1; i >= 0; i--) {
        remove_client(i);
    }
    close(server_fd);
    return 0;
}
