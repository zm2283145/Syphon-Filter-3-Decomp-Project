#include "sf3/recovered.h"

void ssGobjSetActivationDist(int16_t index, uint32_t distance)
{
    *(uint8_t *)(uintptr_t)(gGobjArray[index] + 0x25u) = (uint8_t)distance;
}
