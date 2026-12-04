#include "sf3/recovered.h"

/* UseRemoveUseString: SYPHON.MAP name by position (SF2 0x800A8EFC, same 448-byte size, between UseAddUseString and the pickup code). Finds the player-1/player-2 use-string list, removes the entry for the object (TextRemoveString on its text id, then iUseUpdateStringData), and when the object is a pickup (type 72) also drops it from the player use-item list via iPickupUpdateData. */

extern void TextRemoveString(int32_t string);
extern void iUseUpdateStringData(uint8_t *list, int32_t index);
extern void iPickupUpdateData(uint8_t *list, int32_t index);

void UseRemoveUseString(int32_t id, int32_t obj)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t gPlayerUseStringList[] __asm__("gPlayerInfo+0x3D8");
    extern uint8_t gPlayerUseItemList[] __asm__("gPlayerInfo+0x43C");
    extern uint8_t gameObjectsInfo_far[] __asm__("gameObjectsInfo");
    int32_t player;
    int32_t i;
    uint8_t *list;
    int32_t count;

    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x165] + 2))
                player = 1;
            else
                player = -1;
        } else {
            player = -1;
        }
    } else {
        player = 0;
    }
    list = (uint8_t *)(player * 0x594 + (uint32_t)gPlayerUseStringList);
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 0x24))[i] == obj) {
            if (((int32_t *)(list + 4))[i] != -1)
                TextRemoveString(((int32_t *)(list + 4))[i]);
            iUseUpdateStringData(list, i);
            break;
        }
    }
    if (*(uint8_t *)(*(uint8_t **)gameObjectsInfo_far + obj * 76 + 42) == 72) {
        uint8_t *items = (uint8_t *)(player * 0x594 + (uint32_t)gPlayerUseItemList);
        count = *(int32_t *)items;
        for (i = 0; i < count; i++) {
            if (obj == ((int16_t *)(items + 4))[i])
                iPickupUpdateData(items, i);
        }
    }
}

