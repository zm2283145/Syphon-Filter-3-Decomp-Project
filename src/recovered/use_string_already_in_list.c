#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AA594); names from the SF2 SYPHON.MAP. */

int32_t UseStringAlreadyInList(int32_t id, int32_t string)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    uint8_t *list;
    int32_t count, i;
    if (string != -1) {
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                list += 0xB28;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3D8;
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 0x24))[i] == string)
            return 1;
    }
    }
    return 0;
}
