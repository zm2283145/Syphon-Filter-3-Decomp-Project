/* SF3 retail BIN/INIT.OVL +0xDED8: InitMasters. Ported from the SF2 recovered
 * src/recovered/overlay_init_round69.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitMasters(void)
{
    extern int16_t initObjectCount_801219E0;
    extern int16_t initObjectIndex_801219E2;
    extern SfAddress initObjectArray_80122204;
    extern SfAddress initObjectArray2_80122220;
    int16_t index;
    initObjectArray_80122204 = EGSMemMalloc(initObjectCount_801219E0 * 4);
    initObjectArray2_80122220 = EGSMemMalloc(initObjectCount_801219E0 * 4);
    initObjectIndex_801219E2 = 0;
    for (index = 0; index < initObjectCount_801219E0; index++) {
        ((uint32_t *)(uintptr_t)initObjectArray_80122204)[index] = 0;
    }
}
