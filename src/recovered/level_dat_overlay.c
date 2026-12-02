#include "sf3/recovered.h"

void iLevelDatGetShort(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 2;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}

void iLevelDatGetLong(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 4;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}
