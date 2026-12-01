#include "sf3/recovered.h"

void iPickupUpdateData(uint8_t *data, int32_t index)
{
    register int32_t previous __asm__("$2") = *(const int32_t *)data;
    int32_t count;
    *(uint32_t *)data = (uint32_t)previous - 1u;
    /* Retain the old count separately from its updated storage. */
    __asm__("" : "=r"(previous) : "0"(previous));
    count = previous;
    if (index < count) {
        uint32_t next = (uint32_t)index + 1u;
        do {
            uint8_t *destination = data + index;
            const uint8_t *source = data + next;
            ((int16_t *)(data + 4))[index] = ((const int16_t *)(data + 4))[next];
            destination[0x36] = source[0x36];
            destination[0x2c] = source[0x2c];
            ((int16_t *)(data + 0x18))[index] =
                ((const int16_t *)(data + 0x18))[next];
            destination[0x40] = source[0x40];
            ++index;
            ++next;
        } while (index < count);
    }
    ((int16_t *)(data + 4))[count] = -1;
    (data + count)[0x36] = 0;
    (data + count)[0x2c] = 0;
    *(uint16_t *)(data + 0x18 + (uint32_t)count * 2) = 0;
    (data + count)[0x40] = 0;
}
