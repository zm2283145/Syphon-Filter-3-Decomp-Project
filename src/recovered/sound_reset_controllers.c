#include "sf3/recovered.h"

void snd_ResetControllers(uint8_t *state)
{
    int32_t i;
    *(uint16_t *)(state + 0x40) = 0;
    for (i = 0; i < 16; ++i) {
        (state + i)[0x44] = 0;
        (state + i)[0x54] = 127;
        *(uint16_t *)(state + 0x64 + i * 2) = 0;
        *(uint16_t *)(state + 0x84 + i * 2) = 0x2000;
    }
    *(uint16_t *)(state + 0x42) = 0;
}
