#include <stdint.h>

extern uint32_t sf3ObjParaModeTable[];

void SF3ObjParaUpdateMode(uint8_t *object, uint32_t mode)
{
    uint32_t bits = mode & 0x7f;
    uint32_t high = object[1] & 0x80;
    object[1] = high | bits;
    object[0] = sf3ObjParaModeTable[mode];
}
