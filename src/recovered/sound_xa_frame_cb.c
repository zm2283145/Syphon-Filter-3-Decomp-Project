#include "sf3/recovered.h"

void iSndXAFrameCB(uint16_t frame)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, frame | 0x240000, 0, 0, 0);
}
