#include "sf3/recovered.h"

/* SF3 MAIN 0x800FFC3C (376 bytes). snd_StartVoiceAllocation: SF2 prototype SYPHON.MAP name (989snd, the studio sound
 * driver; game code, gcc-2.8.1-psx). Port of SF2 claude/sf2-match-main 10ddc48 snd_StartVoiceAllocation
 * (src/recovered/sf2_claude_main_r16.c, SF2 0x800FCEA8, 376 bytes), unchanged; SF3 symbol addresses only. 989snd voice
 * allocator: the first free voice of gChannelStatus (24 records of 72 bytes) is taken; otherwise the lowest-priority
 * voice (oldest tick on ties) is stolen when the new priority is at least its priority and it is not locked (127),
 * calling its owner proc with event 1. The voice is marked 2, stamped with snd_GetTick() and given priority, owner and
 * owner proc; returns the voice or -1. The free-voice path is a goto target after the steal path (retail block order).
 * Fresh C */
int32_t snd_StartVoiceAllocation(int32_t priority, uint32_t owner, SfAddress proc)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t tick_04;
        uint8_t opaque_08[0x20];
        int32_t priority_28;
        uint8_t opaque_2c[0x14];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 alloc_channels[] __asm__("gChannelStatus");
    extern uint32_t snd_GetTick(void);
    int32_t voice;
    int32_t best;

    for (voice = 0; voice < 24; voice++) {
        if (alloc_channels[voice].status_00 == 0)
            goto found;
    }
    best = 0;
    for (voice = 1; voice < 24; voice++) {
        if (alloc_channels[voice].priority_28 < alloc_channels[best].priority_28 ||
            (alloc_channels[voice].priority_28 == alloc_channels[best].priority_28 &&
             alloc_channels[voice].tick_04 < alloc_channels[best].tick_04))
            best = voice;
    }
    if (priority < alloc_channels[best].priority_28 || alloc_channels[best].priority_28 == 127)
        return -1;
    if (alloc_channels[best].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)alloc_channels[best].owner_proc_44)(best, alloc_channels[best].owner_40, 1);
    alloc_channels[best].status_00 = 2;
    alloc_channels[best].tick_04 = snd_GetTick();
    alloc_channels[best].priority_28 = priority;
    alloc_channels[best].owner_40 = owner;
    alloc_channels[best].owner_proc_44 = proc;
    return best;
found:
    alloc_channels[voice].status_00 = 2;
    alloc_channels[voice].tick_04 = snd_GetTick();
    alloc_channels[voice].priority_28 = priority;
    alloc_channels[voice].owner_40 = owner;
    alloc_channels[voice].owner_proc_44 = proc;
    return voice;
}
