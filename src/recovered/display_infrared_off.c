#include "sf3/recovered.h"

void EGSDisplayInfraredOff(uint8_t *display)
{
    if (sf3_infrared_active) {
        uint16_t flags = *(const uint16_t *)(display + 6);

        sf3_infrared_active = 0;
        *(uint16_t *)(display + 6) = flags & 0xffefu;
        EGSDisplayPacketAreaFree();
    }
}
