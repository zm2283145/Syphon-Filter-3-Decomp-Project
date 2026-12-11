#include "sf3/recovered.h"

void SF3ObjSnkfFailSlot(int32_t id, int16_t slot)
{
    extern uint32_t D_8012F634[];
    extern uint8_t gLevelAlerted;
    extern void SF3ObjSnkfRaiseAlert(uint8_t delayed);
    if (!((D_8012F634[slot * 9] >> 6) & 1)) {
        if (!gLevelAlerted)
            SF3ObjSnkfRaiseAlert(1);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)id | 0x160000, 0, 0, 0);
    }
}
