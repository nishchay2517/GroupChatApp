#include "socketUtil.h"

int createTCPipv4socket(){
    return socket(AF_INET, SOCK_STREAM, 0);
}

struct sockaddr_in createipv4Address(char *ip , int port){
    struct sockaddr_in *address = malloc(sizeof(struct sockaddr_in));

    address->sin_family = AF_INET;
    address->sin_port = htons(port);
    
    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, ip, &address->sin_addr.s_addr) <= 0) {
        perror("inet_pton");
        return *address;
    }
    return *address;
}