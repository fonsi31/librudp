#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <rudp.h>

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

    rudp_header h;
    memset(&h, 0xA5, sizeof h);
    const uint8_t* payload;
    int rc = rudp_decode(buffer, n, &h, &payload);
    printf("received %d bytes\n", n);
    if(rc != SUCCESS){
        printf("error code: %d\n", rc);
    }
    else{
        printf("type: %u\n", h.type);
        printf("sender: %u\n", h.sender);
        printf("payload length: %u\n", h.payload_len);
        printf("seq: %u\n", h.seq);
        printf("ack: %u\n", h.ack);
        printf("payload: %.*s\n", h.payload_len, (const char*)payload);
    }
    

    return 0;
}   