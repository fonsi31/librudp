#include "rudp.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    rudp_header h;
    const uint8_t* payload = NULL;
    memset(&h, 0xA5, sizeof h);
    int rc = rudp_decode(data, size, &h, &payload);
    if(rc == SUCCESS){
        assert(size == RUDP_HEADER_SIZE + h.payload_len);
        assert(payload == data + RUDP_HEADER_SIZE);
    }
    return 0;
}