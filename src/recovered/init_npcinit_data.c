/* SF3 retail BIN/INIT.OVL +0xBFFC: NPCInitData. Ported from the SF2 recovered
 * src/recovered/overlay_init_round62.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void NPCInitData(void)
{
    extern uint8_t npcData_80138490[];
    extern uint32_t npcSlots_80137C58[];
    extern uint8_t npcFlag_80122620;
    extern int16_t npcIndex_801225FC;
    extern SfAddress InitCallee_80089C54(SfAddress callback);
    extern SfAddress InitCallee_80089C64(SfAddress callback);
    int16_t *first;
    int16_t *second;
    uint32_t *third;
    uint8_t *base;
    int32_t i;
    int16_t sentinel;
    uint8_t active;
    int32_t slotSentinel;
    i = 0;
    sentinel = -1;
    active = 2;
    base = npcData_80138490;
    third = (uint32_t *)(base + 0x20);
    second = (int16_t *)(base + 0xC);
    first = (int16_t *)base;
    for (; i < 6; i++) {
        *first = sentinel;
        *second = 0;
        npcData_80138490[0x18 + i] = active;
        *third = 0;
        ++third;
        ++second;
        ++first;
    }
    InitCallee_80089C54(0);
    InitCallee_80089C64(0);
    npcFlag_80122620 = 0;
    npcIndex_801225FC = -1;
    slotSentinel = -1;
    for (i = 4; i >= 0; --i) {
        npcSlots_80137C58[i] = slotSentinel;
    }
}
