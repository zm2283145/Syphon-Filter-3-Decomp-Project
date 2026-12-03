#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FA404); names from the SF2 SYPHON.MAP. */

void snd_StopSound(uint8_t *bank, int32_t sound)
{
    typedef struct SfMultiMIDIBlock {
        uint32_t id_00;
        uint8_t opaque_04[3];
        uint8_t count_07;
        uint32_t word_08;
        SfAddress next_0c;
        SfAddress blocks_10[1];
    } SfMultiMIDIBlock;
    extern SfAddress g_sndproc_StopMIDISound;
    extern SfAddress g_sndproc_StopMIDI;
    void snd_RemoveAllEventsForSound(uint32_t handle, uint32_t sound);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_KeyOffVoices(uint32_t voices);
    SfMultiMIDIBlock *multi;
    uint8_t *tone;
    int32_t i;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return;
    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(uint32_t *)(tone + 4) == 0)
        return;
    snd_RemoveAllEventsForSound((uint32_t)(uintptr_t)bank, sound);
    switch (*(int32_t *)tone) {
    case 1:
    case 2:
    case 3:
        if (*(SfAddress *)(tone + 0x1c)) {
            snd_LockVoiceAllocator(0);
            snd_KeyOffVoices(*(SfAddress *)(tone + 0x1c));
            snd_UnlockVoiceAllocator();
        }
        break;
    case 4:
        if (g_sndproc_StopMIDISound)
            ((void (*)(uint8_t *))(uintptr_t)g_sndproc_StopMIDISound)((uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36);
        break;
    case 5:
        if (g_sndproc_StopMIDI) {
            multi = (SfMultiMIDIBlock *)(uintptr_t)*(SfAddress *)(tone + 0x1c);
            if (multi) {
                for (i = 0; i < multi->count_07; i++)
                    ((void (*)(uint8_t *))(uintptr_t)g_sndproc_StopMIDI)((uint8_t *)(uintptr_t)multi->blocks_10[i]);
            }
        }
        break;
    }
}
