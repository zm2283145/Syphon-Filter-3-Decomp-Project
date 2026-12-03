#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AB104); names from the SF2 SYPHON.MAP. */

/* The bit test is written as a GNU statement expression (the original probably used an inline bit-array helper). */
void UseReAddUseStringsAfterScriptCamEnd(int32_t index)
{
    extern SfAddress *gGobjArray_far[];
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    uint8_t *list;
    int32_t hb;
    uint32_t bits, tag, mask;
    int32_t word;
    int32_t i;
    if (index != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (index == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                list += 0xB28;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3D8;
    for (i = 0; i < 8; i++) {
        if (((int16_t *)(list + 0x34))[i] == -1)
            return;
        hb = ((int16_t *)(list + 0x44))[i];
        SysPostMessage(hb == -1 || ({
            bits = *(uint32_t *)(*(uint8_t **)(gobj + 0x20) + 0x578);
            tag = bits & 3;
            if (tag) {
                hb += tag * 8;
                bits &= ~3u;
            }
            word = hb >> 5;
            mask = 1u << (hb & 0x1f);
            ((uint32_t *)bits)[word] & mask;
        }) ? 16 : 17, 5, index, ((int16_t *)(list + 0x34))[i], index, 0, 0, 0);        ((int16_t *)(list + 0x34))[i] = -1;
        ((int16_t *)(list + 0x44))[i] = -1;
    }
}
