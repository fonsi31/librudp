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
#include <poll.h>
#include <time.h>

#define PORT 7777

int main(){
    uint8_t buffer[2048];
    int listenfd, gamefd;
    struct sockaddr_in gen_sock_addr, game_sock_addr, destaddr;
    memset(&gen_sock_addr, 0x00, sizeof(gen_sock_addr));
    memset(&game_sock_addr, 0x00, sizeof(game_sock_addr));

    //general socket
    listenfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(listenfd < 0){
        perror("socket");
        exit(1);
    }

    //game socket
    gamefd = socket(AF_INET, SOCK_DGRAM, 0);
    if(gamefd < 0){
        perror("socket");
        exit(1);
    }

    //initialize socket address for listenfd
    gen_sock_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    gen_sock_addr.sin_port = htons(PORT);
    gen_sock_addr.sin_family = AF_INET;

    //initialize socket address for gamefd
    game_sock_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    game_sock_addr.sin_port = htons(0);
    game_sock_addr.sin_family = AF_INET;

    //initialize the broadcast address
    destaddr.sin_family = AF_INET;
    destaddr.sin_port = htons(PORT);
    destaddr.sin_addr.s_addr = htonl(INADDR_BROADCAST);

    int value = 1;

    //make the general socket address reusable
    if(setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &value, sizeof value) < 0){
        perror("setsockopt");
        exit(1);  
    }

    //make the general socket broadcast-able
    if(setsockopt(listenfd, SOL_SOCKET, SO_BROADCAST, &value, sizeof value) < 0){
        perror("setsockopt");
        exit(1);
    }

    //bind the general socket to its address
    if(bind(listenfd, (struct sockaddr*)&gen_sock_addr, sizeof(gen_sock_addr)) < 0){
        perror("bind");
        exit(1);
    }

    //make the game socket broadcast-able
    if(setsockopt(gamefd, SOL_SOCKET, SO_BROADCAST, &value, sizeof value) < 0){
        perror("setsockopt");
        exit(1);
    }

    //bind the game socket to its address
    if(bind(gamefd, (struct sockaddr*)&game_sock_addr, sizeof(game_sock_addr)) < 0){
        perror("bind");
        exit(1);
    }

    struct pollfd pfd = {0};
    pfd.fd = listenfd;
    pfd.events = POLLIN;

    //retrieve the port assigned by the os by writing to this struct
    struct sockaddr_in game_sock_bound_addr;
    socklen_t bound_len = sizeof(game_sock_bound_addr);
    memset(&game_sock_bound_addr, 0x00, sizeof game_sock_bound_addr);
    if(getsockname(gamefd, (struct sockaddr*)&game_sock_bound_addr, &bound_len) < 0){
        perror("getsockname");
        exit(1);
    }

    char msg[256];
    int n = snprintf(msg, sizeof msg,
            "{\"lobby_peer_id\":\"cccccccccccccccccccccccccccccccc\",\"display_name\":\"C\",\"host\":\"localhost\",\"port\":%u}",
            ntohs(game_sock_bound_addr.sin_port));

    if(n < 0){
        perror("snprintf");
        exit(1);
    }

    if((size_t)n >= sizeof msg){
        printf("text was cut off\n");
        exit(1);
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    while(1){
        clock_gettime(CLOCK_MONOTONIC, &end);
        if(end.tv_sec - start.tv_sec >= 2){
            rudp_header h = (rudp_header){0};
            h.version = 0x01;
            h.type = LOBBY_PRESENCE;
            uint8_t session_id[] = {0x9f, 0x86, 0xd0, 0x81, 0x88,
                0x4c, 0x7d, 0x65, 0x9a, 0x2f, 0xea, 0xa0, 0xc5, 0x5a, 0xd0, 0x15};

            memcpy(h.session_id, session_id, sizeof(h.session_id));
            h.sender = 0xFFFF;
            h.payload_len = n;

            int rc = rudp_encode(&h, (uint8_t*)msg, buffer, sizeof buffer);
            if(rc == (int)(RUDP_HEADER_SIZE + h.payload_len)){
                if(sendto(gamefd, buffer, RUDP_HEADER_SIZE + h.payload_len, 0,
                (struct sockaddr*)&destaddr, sizeof destaddr) < 0){
                    perror("sendto");
                    exit(1);  
                }
            }
            else{
                printf("error code: %d\n", rc);
            }
            clock_gettime(CLOCK_MONOTONIC, &start);
        }
        //50 ms max
        int p = poll(&pfd, 1, 50);
        if(p > 0){ //receive the packet
            if(POLLIN & pfd.revents){ //if pollin bit is on in revents 
                struct sockaddr_in sender_addr;
                memset(&sender_addr, 0x00, sizeof sender_addr);
                socklen_t len = sizeof(sender_addr);
                int n = recvfrom(listenfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&sender_addr, &len);
                if(n < 0){
                    perror("recvfrom");
                    exit(1);
                }

                rudp_header h;
                memset(&h, 0xA5, sizeof h);
                const uint8_t* payload;
                int rc = rudp_decode(buffer, n, &h, &payload);
                printf("received %d bytes from %s:%u\n", n, inet_ntoa(sender_addr.sin_addr), ntohs(sender_addr.sin_port));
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
            }
            else{
                fprintf(stderr, "socket problem, revents = 0x%x\n", (unsigned)pfd.revents);
                exit(1);
            } 
        }
        else if(p < 0){
            perror("poll");
            exit(1);
        }
        else{
            continue;
        }
    }
    
    return 0;
}   