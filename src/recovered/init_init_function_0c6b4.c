/* SF3 retail BIN/INIT.OVL +0xC920: InitFunction_0C6B4. Ported from the SF2 recovered
 * src/recovered/overlay_init_round67.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_0C6B4(uint8_t *object)
{
    extern int32_t initAllocLength_80121F78;
    extern int32_t initAllocBytes_80121F7C;
    int32_t bytes = initAllocLength_80121F78;
    if (bytes) {
        SfAddress first;
        SfAddress second;
        initAllocBytes_80121F7C = ((bytes + 31) / 32) * 4;
        first = EGSMemMalloc(initAllocBytes_80121F7C);
        *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x578) = first;
        EGSMiscMemset((uint32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x578), 0, initAllocBytes_80121F7C);
        second = EGSMemMalloc(initAllocBytes_80121F7C);
        *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x57C) = second;
        EGSMiscMemset((uint32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x57C), 0, initAllocBytes_80121F7C);
    }
}
