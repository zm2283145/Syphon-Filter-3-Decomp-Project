#include "sf3/script.h"

uint32_t ssDistGobjToGobj(int16_t first, int16_t second);

uint32_t ssGabeIsNear(int16_t gobj, uint32_t distance)
{
    return ssDistGobjToGobj(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), gobj) <= distance << 5;
}
