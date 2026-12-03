/* SF3 retail BIN/INIT.OVL +0x94F0: iFinishVehicleSubPartInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round78.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iFinishVehicleSubPartInit(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    extern SfAddress initObjects_80121C00;
    extern void InitCallee_8002DA48(uint8_t *frame, SfAddress other);
    int32_t id = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(id * 76 + initTable_80121BFC);
    int32_t parentIndex = *(int32_t *)(entry + 0x30);
    uint8_t kind = entry[0x2A];
    uint8_t *parent;
    if (parentIndex == -1) {
        return;
    }
    parent = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(initObjects_80121C00 + parentIndex * 4);
    if (parent[0x26] != 7) {
        return;
    }
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        *(SfAddress *)(uintptr_t)(*(SfAddress *)(parent + 8) + 0xC));
    if (kind == 0x24) {
        SfAddress frame = *(SfAddress *)(object + 8);
        SfAddress linked = *(SfAddress *)(uintptr_t)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(linked + 0x28) |= 0x100000;
    }
}
