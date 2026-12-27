#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 7777

int main(){
    uint8_t buffer[1024];
    int listenfd;
    struct sockaddr_in servaddr, cliaddr;
    memset(&servaddr, 0x00, sizeof(servaddr));

    //create a udp socket
    listenfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(listenfd < 0){
        perror("socket");
        exit(1);
    }

    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    servaddr.sin_family = AF_INET;

    if(bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0){
        perror("bind");
        exit(1);
    }

    //receive the datagram
    socklen_t len = sizeof(cliaddr);
    int n = recvfrom(listenfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&cliaddr, &len);
    if(n < 0){
        perror("recvfrom");
        exit(1);
    }

    printf("received %d bytes\n", n);

    return 0;
}