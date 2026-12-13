#include "sf3/recovered.h"

extern SfAddress sf3_fog_arena1_interfaces[2];
extern SfAddress sf3_fog_arena1_actor_0;
extern SfAddress sf3_fog_arena1_actor_1;
extern uint8_t sf3_fog_arena1_done_entry[];
extern void Arena1EndLevel(int32_t request) __asm__("GameSysEOL");

void SF3FOG_Arena1Done(void)
{
    int32_t changed = 0;
    int32_t index;
    register uint32_t done_mode;
    SfAddress *cursor;

    for (index = 0, done_mode = 12, cursor = sf3_fog_arena1_interfaces;
         index < 2; ++index, ++cursor) {
        SfAddress iface = *cursor;
        if (*(const uint32_t *)(uintptr_t)(iface + 104) != done_mode) {
            ++changed;
            InterfaceSetMode(iface, 12);
            InterfaceSetDoneCallback(iface, (SfAddress)(uintptr_t)sf3_fog_arena1_done_entry);
        }
    }

    if (changed == 0) {
        SfAddress work = *(const SfAddress *)(uintptr_t)(sf3_fog_arena1_actor_0 + 32);
        SfAddress node = *(const SfAddress *)(uintptr_t)(work + 244);
        *(uint8_t *)(uintptr_t)(node + 20) = 0;
        work = *(const SfAddress *)(uintptr_t)(sf3_fog_arena1_actor_1 + 32);
        node = *(const SfAddress *)(uintptr_t)(work + 244);
        *(uint8_t *)(uintptr_t)(node + 20) = 0;
        Arena1EndLevel(0);
    }
}
