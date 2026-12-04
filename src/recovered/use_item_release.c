#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AA23C); names from the SF2 SYPHON.MAP. */

void UseItemRelease(int32_t id, int32_t obj)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_item_list_npc[];
    uint8_t *list;
    uint8_t found = 0;
    int32_t count, i, j, k;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_item_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                list += 0xB28;
        } else
            list = sf_use_item_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3B4;
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 4))[i] == obj) {
            found = 1;
            break;
        }
    }
    if (found) {
        count = --*(int32_t *)list;
        for (j = i, k = i + 1; j < count; j++, k++) {
            ((uint16_t *)(list + 0x14))[j] = ((uint16_t *)(list + 0x14))[k];
            ((uint16_t *)(list + 4))[j] = ((uint16_t *)(list + 4))[k];
        }
        ((uint16_t *)(list + 0x14))[count] = 0;
        ((int16_t *)(list + 4))[count] = -1;
    }
}
