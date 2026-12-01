#include "sf3/recovered.h"

void EGSDisplayPointSourceParams(uint8_t *light, int16_t scale, uint32_t color)
{
    *(uint16_t *)(light + 22) = scale;
    *(uint32_t *)(light + 12) = color;
}
