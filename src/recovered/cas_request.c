#include "sf3/recovered.h"

uint32_t iCASRequest(uint8_t *queue, uint32_t request)
{
    uint32_t current = queue[0];
    uint32_t slot = (uint8_t)current;
    if (slot < queue[1]) {
        uint32_t next = current + 1;
        uint32_t base = *(uint32_t *)(queue + 4);
        queue[0] = (uint8_t)next;
        *(uint32_t *)(uintptr_t)(base + slot * 4) = request;
    }
    return 1;
}
