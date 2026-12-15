#include "rudp.h"
#include <string.h>
#include <arpa/inet.h>

int rudp_encode(const rudp_header *h, uint8_t out[32]){
    out[0] = h->version;
    out[1] = h->type;
    out[2] = h->flags;
    out[3] = h->reserved;
     
    memcpy(out + 4, h->session_id, sizeof(h->session_id));

    uint16_t sender = htons(h->sender);
    memcpy(out + 20, &sender, sizeof(sender));

    uint16_t payload_len = htons(h->payload_len);
    memcpy(out + 22, &payload_len, sizeof(payload_len));

    uint32_t seq = htonl(h->seq);
    memcpy(out + 24, &seq, sizeof(seq));

    uint32_t ack = htonl(h->ack);
    memcpy(out + 28, &ack, sizeof(ack));

    return 0;
}

int rudp_decode(const uint8_t *buf, size_t len, rudp_header *h){
    if(len < HEADER_SIZE){
        return -1;
    }

    h->version = buf[0];
    if(h->version != VERSION){
            return -2;
    }

    h->type = buf[1];
    if (h->type < LOBBY_PRESENCE || h->type > GROUP_MESSAGE){
        return -3;
    }

    h->flags = buf[2];
    h->reserved = buf[3];

    memcpy(h->session_id, buf + 4, sizeof(h->session_id));

    uint16_t sender = ((uint16_t)buf[20] << 8) | buf[21];
    h->sender = sender;

    uint16_t payload_len = ((uint16_t)buf[22] << 8) | buf[23];
    h->payload_len = payload_len;

    //less arrived of what was expected
    if(HEADER_SIZE + payload_len > len){
        return -4;
    }

    //more arrived of what was expected
    if (HEADER_SIZE + payload_len < len){
        return -5;
    }

    uint16_t first_seq = ((uint16_t)buf[24] << 8) | buf[25];
    uint16_t second_seq = ((uint16_t)buf[26] << 8) | buf[27];
    h->seq = ((uint32_t)first_seq << 16) | second_seq;

    uint16_t first_ack = ((uint16_t)buf[28] << 8) | buf[29];
    uint16_t second_ack = ((uint16_t)buf[30] << 8) | buf[31];
    h->ack = ((uint32_t)first_ack << 16) | second_ack;

    return 0;
}