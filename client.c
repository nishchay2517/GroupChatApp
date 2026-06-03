#include "socketUtil.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int sockfd;
static volatile int running = 1;

static void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

static void *receive_loop(void *arg) {
    (void)arg;
    char buf[MAX_MSG_LEN];

    while (running) {
        ssize_t n = recv(sockfd, buf, sizeof(buf) - 1, 0);
        if (n <= 0) {
            if (running) {
                printf("\nDisconnected from server.\n");
            }
            running = 0;
            break;
        }
        buf[n] = '\0';
        fputs(buf, stdout);
        fflush(stdout);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    const char *host = "127.0.0.1";
    if (argc > 1) {
        host = argv[1];
    }

    sockfd = tcp_socket();
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr = ipv4_addr(host, CHAT_PORT);
    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    printf("Connected to %s:%d\n", host, CHAT_PORT);

    pthread_t recv_thread;
    if (pthread_create(&recv_thread, NULL, receive_loop, NULL) != 0) {
        perror("pthread_create");
        close(sockfd);
        return 1;
    }

    char line[MAX_MSG_LEN];
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }

        strncat(line, "\n", sizeof(line) - strlen(line) - 1);
        if (send(sockfd, line, strlen(line), 0) < 0) {
            perror("send");
            running = 0;
            break;
        }

        if (strncmp(line, "/quit\n", 6) == 0) {
            running = 0;
            break;
        }
    }

    shutdown(sockfd, SHUT_RDWR);
    pthread_join(recv_thread, NULL);
    close(sockfd);
    return 0;
}
