#include "sf3/script.h"

/* SF3 version of the SF2 prototype ssGobjMessage. */
void ssGobjMessage(int16_t index, uint32_t message)
{
    int32_t from = *(int16_t *)(uintptr_t)(gPlayerInfo + 2u);
    SfAddress gobj = SS_GOBJ(index);
    uint8_t type = *(uint8_t *)(uintptr_t)(gobj + 0x26u);

    if (type == 8 || type == 18) {
        from = (uint16_t)index;
    }
    SysPostMessage((uint8_t)message, 2, from, (uint16_t)index, 0, 0, 0, 0);
}

