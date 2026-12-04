#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AAFC0); names from the SF2 SYPHON.MAP. */

void UseRemoveUseStringsForScriptCamBegin(int32_t id)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    extern void HotboxIDMatchToObjectID(int32_t, int16_t *);
    uint8_t *list;
    int32_t count, i;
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
        ((int16_t *)(list + 0x34))[i] = ((int16_t *)(list + 0x24))[i];
        HotboxIDMatchToObjectID(((int16_t *)(list + 0x24))[i], (int16_t *)(list + 0x44) + i);
        SysPostMessage(17, 5, id, ((int16_t *)(list + 0x24))[i], id, 0, 0, 0);
    }
    for (; i < 8; i++)
        ((int16_t *)(list + 0x34))[i] = -1;
}
