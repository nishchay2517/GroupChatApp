
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include<malloc.h>

int createTCPipv4socket();
struct sockaddr_in createipv4Address(char *ip , int port);