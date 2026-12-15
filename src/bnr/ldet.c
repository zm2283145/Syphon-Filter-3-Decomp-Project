/* SF3 unit: obj_ldet_dispatch | SF3ObjLdetDispatch */
#include "sf3/recovered.h"

void SF3ObjLdetDispatch(uint8_t *msg)
{
    extern uint8_t ldetArmed;
    extern int16_t ldetObjectID;
    extern int32_t ldetThreshold;
    extern void SF3ObjLdetTrigger(uint8_t *info);
    extern void VIRTUALObjInit(uint8_t *info, int32_t value, int32_t kind);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    int32_t type = *(uint16_t *)msg;
    if (type == 9) {
        if (info[0x24] & 4) {
            if (--info[0x25])
                SF3ObjLdetTrigger(info);
            SysPostMessage(9, 3, value, value, 0, 0, 0, 0);
        }
    } else if (type == 0x10) {
        if (!(info[0x24] & 4)) {
            info[0x24] |= 4;
            ldetArmed = 0;
            info[0x25] = 5;
            SysPostMessage(9, 3, value, value, 0, 0, 0, 0);
        }
    } else if (type == 0x11) {
        if (info[0x24] & 4)
            info[0x24] &= ~4;
    } else if (type == 0x27) {
        **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        int32_t v = **(int32_t **)(msg + 0xC);
        info[0x24] = v;
        if (v & 4) {
            info[0x24] = v & ~4;
            SysPostMessage(0x10, 5, value, value, 0, 0, 0, 0);
        }
    } else if (type == 2) {
        int32_t dist = *(int16_t *)(gameObjectsInfo + value * 76 + 0x4A);
        VIRTUALObjInit(info, value, gameObjectsInfo[value * 76 + 0x2A]);
        ldetObjectID = value;
        if ((uint32_t)(dist - 1) < 0x2FFF)
            ldetThreshold = dist;
        else
            ldetThreshold = 4000;
    }
}

/* SF3 unit: obj_ldet_trigger | SF3ObjLdetTrigger */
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

