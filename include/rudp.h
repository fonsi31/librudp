#ifndef RUDP_H
#define RUDP_H
#include <stdint.h>
#include <stddef.h>

#define RUDP_HEADER_SIZE 32u
#define RUDP_VERSION 1

typedef enum{
    LOBBY_PRESENCE = 0x01,
    LOBBY_LEAVE,
    LOBBY_START_VOTE,
    LOBBY_START_ACK,
    RUDP_HELLO,
    HELLO_ACK,
    SEED_COMMIT,
    SEED_REVEAL,
    RING_CONFIRM,
    CARD_COMMIT,
    CARD_REVEAL,
    ACTION_ANNOUNCE = 0x0C,
    HAND_PASS = 0x0D,
    RESOURCE_QUERY = 0x0E,
    RESOURCE_OFFER = 0x0F,
    RESOURCE_BUY = 0x10,
    AGE_END = 0x11,
    SCORE_REPORT = 0x12,
    GAME_END = 0x13,
    RUDP_ERROR = 0x14,
    PING = 0x15,
    PONG = 0x16,
    DISCONNECT = 0X17,
    DIRECT_MESSAGE = 0x18,
    GROUP_MESSAGE = 0x19
} MSG_TYPES;

typedef enum{
    SUCCESS = 0,
    NULL_ARG = -1,
    MALFORMED_PKT = -2,
    BAD_VERSION = -3,
    INVALID_TYPE = -4,
    TRUNCATED = -5,
    OVERSIZED_PKT = -6,
    EMPTY_PAYLOAD = -7,
    UNDERSIZED_BUF = -8
} ERRORS;

typedef struct{
    uint8_t version;
    uint8_t type;
    uint8_t flags;
    uint8_t reserved;
    uint8_t session_id[16];
    uint16_t sender;
    uint16_t payload_len;
    uint32_t seq;
    uint32_t ack;
} rudp_header;

int rudp_encode(const rudp_header *h, const uint8_t *payload, uint8_t *out, size_t out_len);
int rudp_decode(const uint8_t *buf, size_t len, rudp_header *h, const uint8_t **payload);

#endif