#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AB278); names from the SF2 SYPHON.MAP. */

void UseObject(int32_t id, uint8_t *gobj)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void ObjectRadarRemove(int16_t);
    uint8_t *list;
    int32_t obj = *(int16_t *)(gobj + 2);
    uint8_t found = 0;
    int32_t i;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                list += 0xB28;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3D8;
    for (i = *(int32_t *)list - 1; i >= 0; i--) {
        if (obj == ((int16_t *)(list + 0x24))[i]) {
            found = 1;
            break;
        }
    }
    if (found) {
        UseRemoveUseString(id, obj);
        SysPostMessage(0x17, 3, obj, id, 0, 0, 0, 0);
    }
    if (gobj[0x27] & 0x20)
        ObjectRadarRemove(obj);
}
