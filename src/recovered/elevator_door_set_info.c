#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/elevator_door_info.c, SF2 retail 0x800AC708); names from the SF2 SYPHON.MAP. */

void ElevatorDoorSetInfo(int32_t id, int32_t door, int32_t elevator)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_elevator_door_info_npc[];
    extern void ObjectRefMultiSYSPOSTMSG4Ex(int16_t, int16_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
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
    info[0] = door;
    info[1] = elevator;
    if (elevator != -1)
        ObjectRefMultiSYSPOSTMSG4Ex(elevator, id, 18, 3, 0, 0, 0, 0);
}
