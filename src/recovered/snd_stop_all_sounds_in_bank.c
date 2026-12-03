#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FA7DC); names from the SF2 SYPHON.MAP. */

void snd_StopAllSoundsInBank(uint8_t *bank)
{
    typedef struct SfSoundTone36 { uint32_t word[9]; } SfSoundTone36;
    void snd_StopSound(uint8_t *bank, int32_t sound);
    void snd_StopAndFreeVoice(int32_t voice);
    uint8_t *status;
    SfSoundTone36 *owner, *tones;
    int32_t i;
    if (bank) {
        for (i = 0; i < *(int16_t *)(bank + 0x18); i++)
            snd_StopSound(bank, i);
        for (i = 0; i < 24; i++) {
            status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(i);
            if (*(SfAddress *)(status + 0x44) == (SfAddress)(uintptr_t)snd_ToneOwnerProc) {
                owner = (SfSoundTone36 *)(uintptr_t)*(SfAddress *)(status + 0x40);
                tones = (SfSoundTone36 *)(uintptr_t)*(SfAddress *)(bank + 0x20);
                if (owner >= tones && &tones[*(int16_t *)(bank + 0x18) - 1] >= owner)
                    snd_StopAndFreeVoice(i);
            }
        }
    }
}
