#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include<malloc.h>

int createTCPipv4socket(){
    return socket(AF_INET, SOCK_STREAM, 0);
}

struct sockaddr_in createipv4Address(char *ip , int port){
    struct sockaddr_in *address = malloc(sizeof(struct sockaddr_in));

    address->sin_family = AF_INET;
    address->sin_port = htons(8080);
    
    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, ip, &address->sin_addr.s_addr) <= 0) {
        perror("inet_pton");
        return *address;
    }
    return *address;
}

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