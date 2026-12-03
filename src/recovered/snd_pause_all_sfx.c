#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice.c, SF2 retail 0x800FD610); names from the SF2 SYPHON.MAP. */

void snd_PauseAllSFX(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x0c];
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x24];
    } SfChannelStatus72;
    extern SfChannelStatus72 sfx_pause_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_PauseAllSoundEvents();
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (sfx_pause_channels[voice].status_00 == 1 && sfx_pause_channels[voice].half_10 >= 16) {
            SpuSetVoiceVolume(voice, 0, 0);
            sfx_pause_channels[voice].flags_20 |= 2;
        }
    }
    snd_UnlockVoiceAllocator();
}
