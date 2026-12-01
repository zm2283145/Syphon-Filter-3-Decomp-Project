#include "sf3/recovered.h"

void iUseUpdateStringData(uint8_t *data, int32_t index)
{
    int32_t count;
    uint32_t next = (uint32_t)index + 1u;
    register uint32_t sentinel __asm__("$3");
    register uint8_t *tail __asm__("$2");
    *(uint32_t *)data -= 1u;
    count = *(const int32_t *)data;
    for (; index < count; ++index, ++next) {
        ((uint32_t *)(data + 4))[index] = ((const uint32_t *)(data + 4))[next];
        ((int16_t *)(data + 0x54))[index] =
            ((const int16_t *)(data + 0x54))[next];
        ((int16_t *)(data + 0x24))[index] =
            ((const int16_t *)(data + 0x24))[next];
    }
    tail = (uint8_t *)((uintptr_t)((uint32_t)count * 4) + (uintptr_t)data);
    __asm__ volatile ("" : "=r"(tail) : "0"(tail) : "$3");
    sentinel = 0xffffffffu;
    *(uint32_t *)(tail + 4) = sentinel;
    /* Keep the distinct halfword sentinel materialization. */
    __asm__ volatile ("" : "=r"(sentinel) : "0"(sentinel));
    ((int16_t *)(data + 0x54))[count] = -1;
    ((int16_t *)(data + 0x24))[count] = -1;
}
