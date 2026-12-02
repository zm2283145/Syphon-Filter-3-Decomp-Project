#include "sf3/recovered.h"

void VIRTUALObjInit(uint8_t *obj)
{
    uint8_t flags = obj[0x24];
    obj[0x27] = 0;
    obj[0x24] = flags & 0xD3;
}
