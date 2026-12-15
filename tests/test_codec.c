#include "rudp.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void test_roundtrip(rudp_header original){
    rudp_header copy = original;

    uint8_t *out = malloc(32 * sizeof(uint8_t)); //out for encode
    //encode original
    int flag = rudp_encode(&copy,  out);
    assert(flag == 0);

    //decode original
    flag = rudp_decode(out, 32, &copy);

    free(out);
    out = NULL;

    assert(flag == 0);

    assert(original.version == copy.version);
    assert(original.type == copy.type);
    assert(original.flags == copy.flags);
    assert(original.reserved == copy.reserved);

    for (uint i = 0; i < sizeof(original.session_id) / sizeof(uint8_t); i++){
        assert(original.session_id[i] == copy.session_id[i]);
    }

    assert(original.sender == copy.sender);
    assert(original.payload_len == copy.payload_len);
    assert(original.seq == copy.seq);
    assert(original.ack = copy.ack);
}

int main(){
    uint8_t session_id[16];
    uint8_t dig = 0x00;
    for (u_int i = 0; i < sizeof(session_id) / sizeof(uint8_t); i++){
        session_id[i] =  dig;
        dig += 0x01;
    }
    rudp_header orig_header = {1, HELLO, 0x01, 0x04, session_id,
                                0x0123, 0x00, 0x01231234, 0x01231234};
    
    return 0;
}