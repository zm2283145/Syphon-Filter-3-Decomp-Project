#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FA8D8); names from the SF2 SYPHON.MAP. */

void snd_SetSoundVolPan(uint8_t *bank, int32_t sound, int32_t vol, int32_t pan)
{
    extern SfAddress g_sndproc_GetRealMIDIStream;
    extern SfAddress g_sndproc_SetMIDIStreamVolumePan;
    int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound);
    int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfAddress *out);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    SfAddress tones[16];
    int16_t level[2];
    uint8_t *snd;
    uint8_t *sbank;
    uint8_t *voice;
    uint8_t *prog;
    uint8_t **tone;
    uint8_t *stream;
    int32_t i, count;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return;
    snd = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(SfAddress *)(snd + 4) == 0)
        return;
    if (*(int32_t *)snd == 14)
        return;
    if (vol == -1)
        snd[0x12] = snd[0x13];
    else if (vol != -2)
        snd[0x12] = vol;
    if (pan == -1) {
        uint8_t *p = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
        *(int16_t *)(p + 0x14) = *(int16_t *)(p + 0x16);
    } else if (pan != -2)
        *(int16_t *)((uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)) + 0x14) = pan;
    if (!snd_IsSoundPlaying(bank, sound))
        return;
    switch (*(int32_t *)snd) {
    case 1:
    case 2:
    case 3:
        sbank = (uint8_t *)(uintptr_t)*(SfAddress *)(snd + 4);
        {
            uint8_t *again = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
            count = snd_CollectTones(sbank, again[0x0d], again[0x0e], tones);
        }
        snd_LockVoiceAllocator(0);
        for (i = 0; i < count; i++) {
            tone = (uint8_t **)&tones[i];
            if (*(uint32_t *)(snd + 0x1c) & (1 << (*tone)[0x10])) {
                voice = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr((*tone)[0x10]);
                prog = (uint8_t *)((uintptr_t)(snd[0x0d] * 8) + (uintptr_t)*(SfAddress *)(sbank + 0x24));
                snd_MakeVolumes(*(int16_t *)(sbank + 0x12), snd[0x12], *(int16_t *)(snd + 0x14), prog[1], *(int16_t *)(prog + 2),
                                (*tone)[1], *(int16_t *)(*tone + 4), (int16_t *)(voice + 12));
                level[0] = snd_AdjustVolToGroup(*(int16_t *)(voice + 12), snd[0x18]);
                level[1] = snd_AdjustVolToGroup(*(int16_t *)(voice + 14), snd[0x18]);
                SpuSetVoiceVolume((*tone)[0x10], level[0], level[1]);
            }
        }
        snd_UnlockVoiceAllocator();
        break;
    case 4:
        if (g_sndproc_GetRealMIDIStream && g_sndproc_SetMIDIStreamVolumePan)
            ((void (*)(int32_t, int32_t, int32_t))(uintptr_t)g_sndproc_SetMIDIStreamVolumePan)(
                ((int32_t (*)(uint8_t *))(uintptr_t)g_sndproc_GetRealMIDIStream)(snd), snd[0x12], *(int16_t *)(snd + 0x14));
        break;
    case 5:
        if (g_sndproc_SetMIDIStreamVolumePan) {
            stream = (uint8_t *)(uintptr_t)*(SfAddress *)(snd + 0x1c);
            for (i = 0; i < stream[7]; i++)
                ((void (*)(int32_t, int32_t, int32_t))(uintptr_t)g_sndproc_SetMIDIStreamVolumePan)(
                    ((int32_t *)(stream + 0x10))[i], snd[0x12], *(int16_t *)(snd + 0x14));
        }
        break;
    }
}
