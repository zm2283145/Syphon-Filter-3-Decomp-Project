#include "sf3/recovered.h"

/* PickupObjectSet: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800AB7E8); symbols relocated to SF3 addresses. */

void PickupObjectSet(int32_t object, int16_t id, int32_t value_36, int32_t value_2c, int32_t value_18, uint8_t value_40)
{
    typedef struct SfPickupList {
        int32_t count;
        int16_t id_04[10];
        int16_t value_18[10];
        uint8_t value_2c[10];
        uint8_t value_36[10];
        uint8_t value_40[10];
    } SfPickupList;
    extern int32_t mScriptedCamInUse;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
    extern SfPickupList gPlayer1Pickups[] __asm__("gPlayerInfo+0x43C");
    extern SfPickupList gOtherPickups[] __asm__("gPlayerCameraArray+0x3974");
    SfPickupList *list;
    int32_t n;

    if (mScriptedCamInUse == 0 && *(int16_t *)(*(uint8_t **)(((uint8_t **)gGobjArray)[object] + 24) + 8) > 0) {
        if (object != *(int16_t *)(gPlayerInfo + 2)) {
            if (gMultiPlayerFlag) {
                list = gOtherPickups;
                if (object == *(int16_t *)(gPlayer2Gobj[0] + 2))
                    list = (SfPickupList *)((uint8_t *)gOtherPickups + 2856);
            } else {
                list = gOtherPickups;
            }
        } else {
            list = gPlayer1Pickups;
        }
        n = list->count;
        if (n < 10) {
            list->id_04[n] = id;
            list->value_36[n] = value_36;
            list->value_2c[n] = value_2c;
            list->value_18[n] = value_18;
            list->value_40[n] = value_40;
            list->count++;
        }
    }
}
