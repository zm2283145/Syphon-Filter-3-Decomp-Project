#include "sf3/recovered.h"

uint8_t *EGSDisplayHAGetHipMotionArray(const uint8_t *owner)
{
    SfAddress animation = *(const SfAddress *)(owner + 0x0c);
    uint32_t marker = *(const uint32_t *)(uintptr_t)(animation - 4);
    uint32_t distance;
    uint8_t *header;
    if ((marker & 0xffffu) != 0xefefu)
        return NULL;
    distance = ((int32_t)marker >> 8 & 0xff00) + (marker >> 24);
    header = (uint8_t *)(uintptr_t)(animation - distance);
    if (*header != 0xeau)
        return NULL;
    return header + 4;
}
