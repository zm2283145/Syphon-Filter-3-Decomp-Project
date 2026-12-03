/* SF3 retail BIN/INIT.OVL +0x7C6C: InitFunction_07D24. Ported from the SF2 recovered
 * src/recovered/overlay_init_round26.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_07D24(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry;
    int32_t value;
    object[0] |= 0x21;
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    value = *(int16_t *)(entry + 0x4A);
    if (value != 0) {
        object[1] = (object[1] & 0x80) | (value & 0x7F);
    } else {
        *(int16_t *)(entry + 0x4A) = 0x14;
        object[1] = (object[1] & 0x80) | 0x14;
    }
}
