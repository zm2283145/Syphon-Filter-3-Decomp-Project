/* SF3 retail BIN/INIT.OVL +0x5EF4: iObjMultiStateInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round51.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iObjMultiStateInit(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    extern void InitCallee_8004780C(uint8_t *object, int32_t mode);
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    if (*(int32_t *)(entry + 0x30) != -1) {
        InitCallee_8004780C(object, 0);
    } else {
        SfAddress linked = *(SfAddress *)(object + 0x18);
        *(int16_t *)(uintptr_t)(linked + 8) = -1;
        object[0x27] |= 2;
    }
}
