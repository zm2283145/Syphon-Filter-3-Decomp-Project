#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice.c, SF2 retail 0x800FCE58); names from the SF2 SYPHON.MAP. */

void snd_UnlockVoiceAllocator(void)
{
    extern uint32_t gVoiceAllocatorInUse;
    extern SfAddress gNeedsAllocator;
    extern uint32_t gTickAttentionNeeded;
    void snd_SoundTickHandler(void);
    SfAddress needs = gNeedsAllocator;
    gVoiceAllocatorInUse = 0;
    if (needs) {
        gNeedsAllocator = 0;
        ((void (*)(void))(uintptr_t)needs)();
    }
    if (gTickAttentionNeeded) {
        snd_SoundTickHandler();
        gTickAttentionNeeded = 0;
    }
}
