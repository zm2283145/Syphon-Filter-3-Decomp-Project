#include "sf3/recovered.h"

uint32_t ReadVarLen(const uint8_t *data, uint32_t *length)
{
    uint32_t value = *data;
    uint32_t count = 1;
    if (value & 0x80u) {
        value &= 0x7fu;
        do {
            uint32_t byte;
            ++data;
            ++count;
            byte = *data;
            value = (value << 7) + (byte & 0x7fu);
            if (!(byte & 0x80u))
                break;
        } while (1);
    }
    *length = count;
    return value;
}
