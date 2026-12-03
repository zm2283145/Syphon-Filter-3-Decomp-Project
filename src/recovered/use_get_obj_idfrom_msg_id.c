#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AA364); names from the SF2 SYPHON.MAP. */

int32_t UseGetObjIDFromMsgID(int32_t id, int32_t *obj, int32_t msg)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_item_list_npc[];
    uint8_t *list;
    int32_t count, i;
    if (obj != 0 && msg != 0) {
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
            if (((uint16_t *)(list + 0x14))[i] == msg) {
                *obj = ((int16_t *)(list + 4))[i];
                return 1;
            }
        }
        *obj = -1;
    }
    return 0;
}
