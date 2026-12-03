#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_bank.c, SF2 retail 0x800FC9C4); names from the SF2 SYPHON.MAP. */
extern SfAddress gBankListHead;

void snd_MIDIStreamGone(uint8_t *stream)
{
    void snd_StopSound(uint8_t *bank, int32_t sound);
    uint8_t *bank, *tone;
    int32_t sound;
    for (bank = (uint8_t *)(uintptr_t)gBankListHead; bank; bank = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x14)) {
        for (sound = 0; sound < *(int16_t *)(bank + 0x18); sound++) {
            tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
            if (*(SfAddress *)(tone + 0x1c) == (SfAddress)(uintptr_t)stream) {
                snd_StopSound(bank, sound);
                *(SfAddress *)(tone + 0x1c) = 0;
            }
        }
    }
}
