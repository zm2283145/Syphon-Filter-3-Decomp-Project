#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round95.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void NPCDispatchInit(uint8_t *npc)
{
    extern void Sf3InitLookupObjectRole(int16_t id, void *destination);
    extern SfAddress Sf3InitAllocateRole(int32_t size);
    extern void Sf3InitNpcDataRole(int16_t id, void *out);
    extern void Sf3InitNpcOptionsRole(SfAddress data, int32_t option, void *out);
    extern void Sf3InitNpcFinishRole(uint8_t *npc);
    extern uint8_t Sf3InitNpcGlobalRole;
    uint8_t local[0x1C];
    if (!*(SfAddress *)(npc + 0x1C)) {
        Sf3InitLookupObjectRole(*(int16_t *)(npc + 2), &Sf3InitNpcGlobalRole);
        *(SfAddress *)(npc + 0x1C) = Sf3InitAllocateRole(0x1C);
        Sf3InitNpcDataRole(*(int16_t *)(npc + 2), local);
        Sf3InitNpcOptionsRole(*(SfAddress *)(uintptr_t)(*(SfAddress *)(npc + 8) + 0xC), 0, local);
        npc[0x24] |= 0x40;
        Sf3InitNpcFinishRole(npc);
        npc[0x25] = 0;
    }
    *(int32_t *)(npc + 4) = -1;
}
