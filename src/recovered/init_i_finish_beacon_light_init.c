/* SF3 retail BIN/INIT.OVL +0x7BB0: iFinishBeaconLightInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round77.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iFinishBeaconLightInit(uint8_t *object)
{
    extern SfAddress initTable_80121BFC;
    extern SfAddress initObjects_80121C00;
    extern void InitCallee_8002DA48(uint8_t *frame, SfAddress other);
    int32_t id = *(int16_t *)(object + 2);
    uint8_t *table = (uint8_t *)(uintptr_t)initTable_80121BFC;
    int16_t linkedId = *(int16_t *)(table + id * 76 + 0x48);
    uint8_t *linked;
    uint8_t *entry;
    SfAddress frame;
    if (linkedId == -1) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(linkedId * 76 + (SfAddress)(uintptr_t)table);
    if (entry[0x2A] != 0x72) {
        return;
    }
    linked = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(initObjects_80121C00 + linkedId * 4);
    frame = *(SfAddress *)(linked + 8);
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(frame + 0xC), 0);
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        *(SfAddress *)(uintptr_t)(*(SfAddress *)(linked + 8) + 0xC));
}
