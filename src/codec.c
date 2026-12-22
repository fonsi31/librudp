#include "rudp.h"
#include <string.h>
#include <arpa/inet.h>

int rudp_encode(const rudp_header *h, const uint8_t *payload,
    uint8_t *out, size_t out_len){

    if(h == NULL || out == NULL || payload == NULL){
        return NULL_ARG;
    }

    //buffer is too small
    if(RUDP_HEADER_SIZE + h->payload_len > out_len){
        return UNDERSIZED_BUF;
    }

    //invalid message type
    if(h->type < LOBBY_PRESENCE || h->type > GROUP_MESSAGE){
        return INVALID_TYPE;
    }

    //empty payload
    if(h->payload_len == 0){
        return EMPTY_PAYLOAD;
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

    return RUDP_HEADER_SIZE + h->payload_len;
}

int rudp_decode(const uint8_t *buf, size_t len, rudp_header *h, const uint8_t **payload){
    rudp_header temp;
    if(buf == NULL || h == NULL || payload == NULL){
        return NULL_ARG;
    }

    if(len < RUDP_HEADER_SIZE){
        return MALFORMED_PKT;
    }

    temp.version = buf[0];
    if(temp.version != RUDP_VERSION){
        return BAD_VERSION;
    }

    temp.type = buf[1];
    if (temp.type < LOBBY_PRESENCE || temp.type > GROUP_MESSAGE){
        return INVALID_TYPE;
    }

    temp.flags = buf[2];
    temp.reserved = buf[3];

    memcpy(temp.session_id, buf + 4, sizeof(temp.session_id));

    uint16_t sender = ((uint16_t)buf[20] << 8) | buf[21];
    temp.sender = sender;

    uint16_t payload_len = ((uint16_t)buf[22] << 8) | buf[23];
    if(payload_len == 0){
        return EMPTY_PAYLOAD;
    }
    temp.payload_len = payload_len;

    //less arrived of what was expected
    if(RUDP_HEADER_SIZE + payload_len > len){
        return TRUNCATED;
    }

    //more arrived of what was expected
    if (RUDP_HEADER_SIZE + payload_len < len){
        return OVERSIZED_PKT;
    }

    uint16_t first_seq = ((uint16_t)buf[24] << 8) | buf[25];
    uint16_t second_seq = ((uint16_t)buf[26] << 8) | buf[27];
    temp.seq = ((uint32_t)first_seq << 16) | second_seq;

    uint16_t first_ack = ((uint16_t)buf[28] << 8) | buf[29];
    uint16_t second_ack = ((uint16_t)buf[30] << 8) | buf[31];
    temp.ack = ((uint32_t)first_ack << 16) | second_ack;

    *h = temp;
    *payload = buf + RUDP_HEADER_SIZE;

    return SUCCESS;
}