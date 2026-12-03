#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice_done.c, SF2 retail 0x800FD804); names from the SF2 SYPHON.MAP. */

void snd_UnpauseAllMIDIVoices(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x0c];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 snd_unpauseallmidivoices_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if ((snd_unpauseallmidivoices_channels[voice].flags_20 & 2) && snd_unpauseallmidivoices_channels[voice].half_10 < 16) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(snd_unpauseallmidivoices_channels[voice].left_0c, snd_unpauseallmidivoices_channels[voice].group_30),
                snd_AdjustVolToGroup(snd_unpauseallmidivoices_channels[voice].right_0e, snd_unpauseallmidivoices_channels[voice].group_30));
            snd_unpauseallmidivoices_channels[voice].flags_20 &= ~2;
        }
    }
    snd_UnlockVoiceAllocator();
}
