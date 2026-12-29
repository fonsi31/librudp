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
    uint8_t buffer[2048];
    int listenfd;
    struct sockaddr_in servaddr;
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

    int value = 1;

    if(setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &value, sizeof value) < 0){
        perror("setsockopt");
        exit(1);  
    }

    if(bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0){
        perror("bind");
        exit(1);
    }

    // //receive the datagram 
    // socklen_t len = sizeof(cliaddr);
    // int n = recvfrom(listenfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&cliaddr, &len);
    // if(n < 0){
    //     perror("recvfrom");
    //     exit(1);
    // }

    // rudp_header h;
    // memset(&h, 0xA5, sizeof h);
    // const uint8_t* payload;
    // int rc = rudp_decode(buffer, n, &h, &payload);
    // printf("received %d bytes\n", n);
    // if(rc != SUCCESS){
    //     printf("error code: %d\n", rc);
    // }
    // else{
    //     printf("type: %u\n", h.type);
    //     printf("sender: %u\n", h.sender);
    //     printf("payload length: %u\n", h.payload_len);
    //     printf("seq: %u\n", h.seq);
    //     printf("ack: %u\n", h.ack);
    //     printf("payload: %.*s\n", h.payload_len, (const char*)payload);
    // }

    rudp_header h = {0};
    h.version = 0x01;
    h.type = LOBBY_PRESENCE;
    uint8_t session_id[] = {0x9f, 0x86, 0xd0, 0x81, 0x88,
         0x4c, 0x7d, 0x65, 0x9a, 0x2f, 0xea, 0xa0, 0xc5, 0x5a, 0xd0, 0x15};

    memcpy(h.session_id, session_id, sizeof(h.session_id));
    h.sender = 0xFFFF;
    const char* payload = "{\"lobby_peer_id\":\"cccccccccccccccccccccccccccccccc\",\"display_name\":\"C\",\"host\":\"localhost\",\"port\":7777}";
    h.payload_len = strlen(payload);
    
    if(setsockopt(listenfd, SOL_SOCKET, SO_BROADCAST, &value, sizeof value) < 0){
        perror("setsockopt");
        exit(1);
    }

    struct sockaddr_in dest_addr = {0};
   
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(PORT);
    dest_addr.sin_addr.s_addr = htonl(INADDR_BROADCAST);

    int rc = rudp_encode(&h, (const uint8_t*)payload, buffer, sizeof buffer);
    if(rc == (int)(RUDP_HEADER_SIZE + h.payload_len)){
        if(sendto(listenfd, buffer, RUDP_HEADER_SIZE + h.payload_len, 0,
        (struct sockaddr*)&dest_addr, sizeof dest_addr) < 0){
            perror("sendto");
            exit(1);
        }
    }

    return 0;
}   