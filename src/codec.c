#include "rudp.h"
#include <string.h>
#include <arpa/inet.h>

int rudp_encode(const rudp_header *h, const uint8_t *payload,
    uint8_t *out, size_t out_len){

    if(h == NULL || out == NULL || payload == NULL){
        return -1;
    }

    //buffer is too small
    if(HEADER_SIZE + h->payload_len > out_len){
        return -2;
    }

    //invalid message type
    if(h->type < 0x01 || h->type > 0x19){
        return -3;
    }

    //empty payload
    if(h->payload_len == 0){
        return -4;
    }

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

    memcpy(out + 32, payload, h->payload_len);

    return HEADER_SIZE + h->payload_len;
}

int rudp_decode(const uint8_t *buf, size_t len, rudp_header *h, const uint8_t **payload){
    if(buf == NULL || h == NULL || payload == NULL){
        return -1;
    }

    if(len < HEADER_SIZE){
        return -2;
    }

    h->version = buf[0];
    if(h->version != VERSION){
            return -3;
    }

    h->type = buf[1];
    //invalid type
    if (h->type < LOBBY_PRESENCE || h->type > GROUP_MESSAGE){
        return -4;
    }

    h->flags = buf[2];
    h->reserved = buf[3];

    memcpy(h->session_id, buf + 4, sizeof(h->session_id));

    uint16_t sender = ((uint16_t)buf[20] << 8) | buf[21];
    h->sender = sender;

    uint16_t payload_len = ((uint16_t)buf[22] << 8) | buf[23];
    if(payload_len == 0){
        return -5;
    }
    h->payload_len = payload_len;

    //less arrived of what was expected
    if(HEADER_SIZE + payload_len > len){
        return -6;
    }

    //more arrived of what was expected
    if (HEADER_SIZE + payload_len < len){
        return -7;
    }

    uint16_t first_seq = ((uint16_t)buf[24] << 8) | buf[25];
    uint16_t second_seq = ((uint16_t)buf[26] << 8) | buf[27];
    h->seq = ((uint32_t)first_seq << 16) | second_seq;

    uint16_t first_ack = ((uint16_t)buf[28] << 8) | buf[29];
    uint16_t second_ack = ((uint16_t)buf[30] << 8) | buf[31];
    h->ack = ((uint32_t)first_ack << 16) | second_ack;

    *payload = buf + 32;

    return 0;
}