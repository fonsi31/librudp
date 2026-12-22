#include "rudp.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

//encoded data from python peer
static const uint8_t PY_VECTOR[] = {0x01, 0x01, 0x01, 0x00, 0x9f, 0x86, 0xd0,
     0x81, 0x88, 0x4c, 0x7d, 0x65, 0x9a, 0x2f, 0xea, 0xa0, 0xc5, 0x5a, 0xd0,
      0x15, 0x12, 0x34, 0x00, 0x02, 0x01, 0x02, 0x03, 0x04, 0xa1, 0xb2, 0xc3, 0xd4, 0x7b, 0x7d};

static const uint8_t SID[] = {0x9f, 0x86, 0xd0, 0x81, 0x88, 0x4c, 0x7d,
     0x65, 0x9a, 0x2f, 0xea, 0xa0, 0xc5, 0x5a, 0xd0, 0x15};

void test_roundtrip(rudp_header original){
    uint8_t out[64]; //encoded data will be written here
    //encoding original will leave the struct and payload untouched
    const uint8_t *payload = (const uint8_t*)"{}";
    assert(original.payload_len == strlen((const char*) payload));
    int rce = rudp_encode(&original, payload, out, sizeof out); //rce -> packet size
    assert(rce > 0);
    assert(rce == (int)(RUDP_HEADER_SIZE + original.payload_len));

    //decode original
    rudp_header header_copy;  
    const uint8_t *payload_copy = NULL;
    memset(&header_copy, 0xA5, sizeof header_copy);
    int rcd = rudp_decode(out, rce, &header_copy, &payload_copy); 

    assert(rcd == SUCCESS); //assert that decode is successful
    assert(payload_copy ==  out + RUDP_HEADER_SIZE);
    assert(memcmp(payload_copy, payload, original.payload_len) == 0);

    assert(original.version == header_copy.version);
    assert(original.type == header_copy.type);      
    assert(original.flags == header_copy.flags);
    assert(original.reserved == header_copy.reserved);

    assert(memcmp(original.session_id, header_copy.session_id, sizeof original.session_id) == 0);

    assert(original.sender == header_copy.sender);
    assert(original.payload_len == header_copy.payload_len);
    assert(original.seq == header_copy.seq);
    assert(original.ack == header_copy.ack);
}

void test_python_peer_decode(){
    rudp_header h; //decoded data will be written here
    memset(&h, 0xA5, sizeof h);
    const uint8_t *payload;
    int rc = rudp_decode(PY_VECTOR, sizeof PY_VECTOR, &h, &payload);

    assert(rc == SUCCESS);

    assert(h.type == 0x01);
    assert(h.reserved == 0);

    assert(h.version == 0x01);

    assert(memcmp(h.session_id, SID, sizeof(SID)) == 0);
    assert(h.sender == 0x1234);
    assert(h.payload_len == strlen((const char*)"{}"));
    assert(h.seq == 0x01020304);
    assert(h.ack == 0xA1B2C3D4);
    assert(h.flags == 0x01);
    assert(payload == PY_VECTOR + RUDP_HEADER_SIZE);
    assert(memcmp(payload, (const uint8_t*)"{}", h.payload_len) == 0);
}

void test_python_peer_encode(){
    rudp_header h = {
        .version     = 1,
        .type        = 0x01,
        .flags       = 0x01,           /* ACK */
        .reserved    = 0,
        .sender      = 0x1234,
        .payload_len = 2,
        .seq         = 0x01020304,
        .ack         = 0xA1B2C3D4,
    };

    memcpy(h.session_id, SID, sizeof(SID));

    //out is where the encoded message is written
    uint8_t out[64];

    //write to out
    int rc = rudp_encode(&h, (const uint8_t *)"{}", out, sizeof out);
    assert(rc > 0);
    assert(rc == (int)(RUDP_HEADER_SIZE + h.payload_len));
    assert(memcmp(out, PY_VECTOR, sizeof(PY_VECTOR)) == 0);
}

int main(){
    uint8_t session_id[16];
    uint8_t dig = 0x00;
    for (u_int i = 0; i < sizeof(session_id) / sizeof(uint8_t); i++){
        session_id[i] =  dig;
        dig += 0x01;
    }
    rudp_header orig_header;
    orig_header.version = 0x01;
    orig_header.type = 0x01;
    orig_header.flags = 0x84;
    orig_header.reserved = 0x07;
    memcpy(orig_header.session_id, session_id, sizeof(session_id));
    orig_header.sender = 0x0123;
    orig_header.payload_len = 0x0002;
    orig_header.seq = 0x00000127;
    orig_header.ack = 0x00000128;
    
    test_roundtrip(orig_header);

    test_python_peer_decode();
    test_python_peer_encode();
    
    return 0;
}