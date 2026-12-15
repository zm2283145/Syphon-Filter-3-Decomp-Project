/* SF3 retail BIN/INIT.OVL +0x95C0: iFinishVehicleInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round60.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iFinishVehicleInit(uint8_t *object)
{
    extern uint8_t *InitCallee_80046BCC(int16_t id, int16_t category);
    extern void InitCallee_80167E68(uint8_t *other);
    extern SfAddress initTable_80121BFC;
    uint8_t *other;
    int16_t otherId;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) == 0x7FFF) {
        return;
    }
    other = InitCallee_80046BCC(*(int16_t *)(object + 2), 5);
    otherId = *(int16_t *)(other + 2);
    if (otherId == *(int16_t *)(object + 2)) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    *(int16_t *)(entry + 0x48) = otherId;
    InitCallee_80167E68(other);
}
