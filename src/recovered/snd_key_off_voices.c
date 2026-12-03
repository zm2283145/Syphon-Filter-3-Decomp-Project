#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice_done.c, SF2 retail 0x800FD4C0); names from the SF2 SYPHON.MAP. */

void snd_KeyOffVoices(uint32_t voices)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 key_off_channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gAwaitingKeyOff;
    uint32_t mask;
    int32_t voice;
    for (voice = 0; voice < 24; voice++) {
        mask = 1 << voice;
        if ((voices & mask) && key_off_channels[voice].status_00 == 1) {
            if (key_off_channels[voice].owner_proc_44)
                ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)key_off_channels[voice].owner_proc_44)(voice, key_off_channels[voice].owner_40, 3);
            if (gAwaitingKeyOn & mask)
                gAwaitingKeyOn &= ~mask;
        }
    }
    gAwaitingKeyOff |= voices;
}
