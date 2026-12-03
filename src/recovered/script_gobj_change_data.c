#include "sf3/script.h"

void ssGobjChangeData(uint16_t index, int16_t data)
{
    *(int16_t *)(gameObjectsInfo + index * 76 + 0x4a) = data;
}
