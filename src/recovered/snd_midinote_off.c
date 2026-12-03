#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FE8E4); names from the SF2 SYPHON.MAP. */

void snd_MIDINoteOff(uint8_t *stream)
{
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_KeyOffVoice(int32_t voice);
    uint8_t *status;
    int32_t voice, channel;
    uint8_t note;
    note = *(uint8_t *)(uintptr_t)*(SfAddress *)(stream + 0x1c);
    channel = stream[7] & 0x0f;
    if (snd_LockVoiceAllocator(0)) {
        for (voice = 0; voice < 24; voice++) {
            status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(voice);
            if (*(int32_t *)status == 1 && *(uint8_t **)(status + 0x40) == stream &&
                *(int16_t *)(status + 0x10) == channel && *(int16_t *)(status + 0x12) == note) {
                if (!((*(int16_t *)(stream + 0x42) >> channel) & 1))
                    snd_KeyOffVoice(voice);
                else
                    *(int32_t *)(status + 0x14) = 1;
            }
        }
        snd_UnlockVoiceAllocator();
    }
}
