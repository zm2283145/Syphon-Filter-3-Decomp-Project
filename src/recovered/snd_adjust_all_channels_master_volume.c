#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice_done.c, SF2 retail 0x800FBFF0); names from the SF2 SYPHON.MAP. */

void snd_AdjustAllChannelsMasterVolume(int32_t volume, int32_t group)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        uint8_t opaque_10[0x20];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 volume_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (volume_channels[voice].status_00 == 1 && volume_channels[voice].group_30 == group) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(volume_channels[voice].left_0c, volume_channels[voice].group_30),
                snd_AdjustVolToGroup(volume_channels[voice].right_0e, volume_channels[voice].group_30));
        }
    }
    snd_UnlockVoiceAllocator();
}
