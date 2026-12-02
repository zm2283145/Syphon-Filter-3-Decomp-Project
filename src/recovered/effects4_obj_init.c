#include "sf3/recovered.h"

void EFFECTS4ObjInit(uint8_t *obj)
{
    uint8_t flags = obj[0x24];
    obj[0x27] = 0;
    obj[0x24] = flags & 0xDF;
}
