#include "sf3/recovered.h"

void EGSDisplayPointSourceInit(uint8_t *light)
{
    *(uint32_t *)light = 0;
    *(uint32_t *)(light + 8) = 0;
    *(uint32_t *)(light + 12) = 0;
    *(uint16_t *)(light + 22) = 0;
}
