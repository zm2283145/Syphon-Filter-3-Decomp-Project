#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FB8C8); names from the SF2 SYPHON.MAP. */

void snd_SetSoundPitchBend(uint8_t *bank, int32_t sound, int16_t bend)
{
    int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfAddress *out);
    int32_t snd_GetSoundPitch(uint8_t *bank, int32_t sound, int32_t which);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceNote(int32_t voice, uint16_t note);
    SfAddress tones[18];
    uint8_t *snd;
    int32_t i, count, pitch, scaled, value, b;
    uint16_t note;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return;
    if ((uint32_t)(*(int32_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)) - 4) < 2)
        return;
    snd = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
    if (*(SfAddress *)(snd + 4) == 0)
        return;
    if (*(int16_t *)(snd + 0x1a) == bend)
        return;
    *(int16_t *)(snd + 0x1a) = bend;
    if (*(uint32_t *)(snd + 0x1c) == 0)
        return;
    {
        uint8_t *again = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
        count = snd_CollectTones((uint8_t *)(uintptr_t)*(SfAddress *)(again + 4), again[0x0d], again[0x0e], tones);
    }
    pitch = snd_GetSoundPitch(bank, sound, -2);
    snd_LockVoiceAllocator(0);
    for (i = 0; i < count; i++) {
        b = bend;
        scaled = b * 127;
        if (*(uint32_t *)(snd + 0x1c) & (1 << ((uint8_t *)(uintptr_t)tones[i])[0x10])) {
            if (b < 0)
                value = pitch + ((uint8_t *)(uintptr_t)tones[i])[8] * scaled / 32768;
            else
                value = pitch + ((uint8_t *)(uintptr_t)tones[i])[9] * scaled / 32767;
            note = ((value / 127) << 8) | (value % 127);
            *(int16_t *)((uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(((uint8_t *)(uintptr_t)tones[i])[0x10]) + 0x18) = note;
            SpuSetVoiceNote(((uint8_t *)(uintptr_t)tones[i])[0x10], note);
        }
    }
    snd_UnlockVoiceAllocator();
}
