#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice_done.c, SF2 retail 0x800FD38C); names from the SF2 SYPHON.MAP. */

void snd_CheckStop(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t word_04;
        int32_t countdown_08;
        uint8_t opaque_0c[0x34];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOff;
    uint32_t stopped = 0;
    int32_t voice;
    for (voice = 0; voice < 24; voice++) {
        if (channels[voice].status_00 == 1 && channels[voice].countdown_08) {
            if (--channels[voice].countdown_08 == 0) {
                stopped |= 1 << voice;
                if (channels[voice].owner_proc_44)
                    ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)channels[voice].owner_proc_44)(voice, channels[voice].owner_40, 3);
            }
        }
    }
    gAwaitingKeyOff |= stopped;
}
