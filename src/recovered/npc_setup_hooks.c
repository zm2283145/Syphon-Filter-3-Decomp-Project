#include "sf3/recovered.h"

extern SfAddress sf3_npc_hook_first;
extern SfAddress sf3_npc_hook_second;
extern SfAddress sf3_npc_hook_third;

void npcSetupHooks(int32_t index, SfAddress first, SfAddress second,
                   SfAddress third)
{
    const uint8_t *object = (const uint8_t *)(uintptr_t)gGobjArray[index];
    uint8_t *state;

    sf3_npc_hook_first = first;
    sf3_npc_hook_second = second;
    sf3_npc_hook_third = third;
    state = (uint8_t *)(uintptr_t)*(const SfAddress *)(object + 28);
    *(uint32_t *)(state + 4) |= 0x40000u;
}
