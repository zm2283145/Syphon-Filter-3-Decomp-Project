/* SF3 retail BIN/INIT.OVL +0x5F70: UseObjectTeleportCameraSetup. Ported from the SF2 recovered
 * src/recovered/overlay_init_round58.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void UseObjectTeleportCameraSetup(uint8_t *object)
{
    extern int32_t InitCallee_80046A18(int16_t id, int32_t mode);
    extern SfAddress initTable_80121BFC;
    int16_t candidate = InitCallee_80046A18(*(int16_t *)(object + 2), 0x1E);
    int16_t next;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(object + 2) == candidate || object[0x26] == 2) {
        return;
    }
    next = InitCallee_80046A18(candidate, 0x5B);
    if (next == candidate) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_80121BFC);
    *(int16_t *)(entry + 0x48) = next;
}
