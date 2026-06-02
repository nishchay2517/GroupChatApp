#include "socketUtil.h"

int main() {

    int sockfd = createTCPipv4socket();

    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in address = createipv4Address("1.1.1.1" , 8080);

    int result = connect(sockfd , (struct sockaddr*) &address , sizeof(address));

    if (result == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    } else {
        printf("Connection was successful\n");
    }

    // FIXED: Corrected the HTTP request format
    char *message = "GET / HTTP/1.1\r\nHost: one.one.one.one\r\n\r\n";
    send(sockfd, message, strlen(message), 0);
    
    char buffer[1024];
    // FIXED: Read up to 1023 bytes to leave room for the null-terminator
    ssize_t bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);

    if (bytes_received < 0) {
        perror("recv");
    } else if (bytes_received == 0) {
        printf("Connection closed by peer.\n");
    } else {
        // FIXED: Manually null-terminate the string
        buffer[bytes_received] = '\0';
        printf("Response Was :\n%s\n", buffer);
    }

    close(sockfd);
    return 0;
}