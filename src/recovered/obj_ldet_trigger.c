#include "sf3/recovered.h"

void SF3ObjLdetTrigger(uint8_t *obj)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t ldetThreshold;
    extern uint8_t ldetArmed;
    extern int16_t ldetObjectID;
    extern int16_t gSneakFailObjID;
    int16_t *level;
    level = *(int16_t **)(*(uint8_t **)(gPlayerInfo + 8) + 0x1C);
    if (ldetThreshold < level[2] + level[3] + level[4]) {
        if (ldetArmed) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x1A0000, 0, 0, 0);
            if (gSneakFailObjID != -1)
                SysPostMessage(18, 5, ldetObjectID, gSneakFailObjID, 0, 0, 0, 0);
            obj[0x24] &= ~4;
            obj[0x26] |= 2;
            return;
        }
        ldetArmed = 1;
        obj[0x25] = 2;
    } else {
        ldetArmed = 0;
        obj[0x25] = 5;
    }
}
