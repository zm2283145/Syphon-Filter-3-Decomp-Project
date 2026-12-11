#include "sf3/recovered.h"

void SF3ObjSnkfDispatch(uint8_t *msg)
{
    extern uint8_t gLevelAlerted;
    extern int16_t gSneakFailObjID;
    extern void SNEAKFAILObjInit(uint8_t *info, int32_t value);
    extern void SF3ObjSnkfRaiseAlert(int32_t a);
    extern void SF3ObjSnkfHitObject(int32_t a, int32_t b);
    extern void SF3ObjSnkfFailSlot(int32_t a, int32_t b);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    if (type == 0x10) {
        if (!(info[0x24] & 2))
            info[0x24] |= 2;
    } else if (type == 0x11) {
        if (info[0x24] & 2)
            info[0x24] &= ~2;
    } else if (type == 6) {
        if (info[0x24] & 2)
            SF3ObjSnkfFailSlot(*(int16_t *)(msg + 4), *(int16_t *)(msg + 0xC));
    } else if (type == 0xC) {
        if (info[0x24] & 2)
            SF3ObjSnkfHitObject(*(int16_t *)(msg + 0xC), *(int16_t *)(msg + 4));
    } else if (type == 0x12) {
        if (!gLevelAlerted && (info[0x24] & 2))
            SF3ObjSnkfRaiseAlert(0);
    } else if (type == 0x27) {
        **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        info[0x24] = **(int32_t **)(msg + 0xC) ^ 2;
        SysPostMessage(!(info[0x24] & 2) ? 0x10 : 0x11, 5, gSneakFailObjID, gSneakFailObjID, 0, 0, 0, 0);
    } else if (type == 2)
        SNEAKFAILObjInit(info, value);
}
