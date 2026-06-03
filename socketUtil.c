#include "socketUtil.h"

#include <arpa/inet.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int tcp_socket(void) {
    return socket(AF_INET, SOCK_STREAM, 0);
}

struct sockaddr_in ipv4_addr(const char *ip, int port) {
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons((uint16_t)port);
    if (ip == NULL || ip[0] == '\0') {
        address.sin_addr.s_addr = INADDR_ANY;
    } else {
        inet_pton(AF_INET, ip, &address.sin_addr);
    }
    return address;
}

int set_reuse_addr(int fd) {
    int yes = 1;
    return setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
}
