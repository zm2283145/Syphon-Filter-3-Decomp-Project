#include "sf3/recovered.h"

extern SfAddress sf3_static_chunk_current;
extern void *sf3_sdk_memset(void *output, int32_t value, uint32_t size);

SfAddress EGSMemMalloc(int32_t request)
{
    uint32_t size = (uint32_t)request;
    register SfAddress current __asm__("$2") = sf3_static_chunk_current;
    uint8_t clear = 1;
    SfAddress cursor;
    if (request < 0) {
        clear = 0;
        size = 0u - size;
    }
    if (size == 0)
        return 0;
    cursor = current - size;
    cursor -= cursor & 3u;
    sf3_static_chunk_current = cursor;
    if (clear)
        sf3_sdk_memset((void *)(uintptr_t)cursor, 0, size);
    return cursor;
}

void EGSMemFree(SfAddress cursor)
{
    sf3_static_chunk_current = cursor;
}
