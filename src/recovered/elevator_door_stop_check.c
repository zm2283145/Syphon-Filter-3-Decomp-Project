#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/elevator_door_info.c, SF2 retail 0x800AC7C4); names from the SF2 SYPHON.MAP. */

void ElevatorDoorStopCheck(int32_t id, int32_t door)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_elevator_door_info_npc[];
    extern void ElevatorDoorSetInfo(int32_t, int32_t, int32_t);
    int16_t *info;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            info = (int16_t *)sf_elevator_door_info_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                info = (int16_t *)(sf_elevator_door_info_npc + 0xB28);
        } else
            info = (int16_t *)sf_elevator_door_info_npc;
    } else
        info = (int16_t *)((uint8_t *)gPlayerInfo + 0x560);
    if (info[0] == door) {
        SysPostMessage(0x16, 3, id, info[1], 0, 0, 0, 0);
        ElevatorDoorSetInfo(id, -1, -1);
    }
}
