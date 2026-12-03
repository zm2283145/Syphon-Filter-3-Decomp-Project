#include "sf3/script.h"

uint32_t evgobjCheck(uint32_t gobj, int32_t data)
{
    int32_t unused[2];
    uint32_t first = data & 0xff;
    int32_t count = (data >> 8) & 0x7f;
    uint32_t i = 0;
    uint16_t *list;

    if (count != 0) {
        list = (uint16_t *)(first * 2 + (uint32_t)ssCurrentScript->vars_0c);
        do {
            if (gobj == *list++) {
                return 1;
            }
            i++;
        } while (i < count);
    }
    return 0;
}