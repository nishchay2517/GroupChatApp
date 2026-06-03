#ifndef SOCKET_UTIL_H
#define SOCKET_UTIL_H

#include <netinet/in.h>

#define CHAT_PORT 8080
#define MAX_MSG_LEN 512
#define MAX_NAME_LEN 32
#define MAX_CLIENTS 32

int tcp_socket(void);
struct sockaddr_in ipv4_addr(const char *ip, int port);
int set_reuse_addr(int fd);

#endif
