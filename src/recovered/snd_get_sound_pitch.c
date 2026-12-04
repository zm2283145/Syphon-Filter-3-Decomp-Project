#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FB824); names from the SF2 SYPHON.MAP. */

int32_t snd_GetSoundPitch(uint8_t *bank, int32_t sound, int32_t which)
{
    typedef struct SfSoundTone36 {
        int32_t type_00;
        uint8_t opaque_04[0x0a];
        uint8_t note_0e;
        uint8_t note_0f;
        uint8_t fine_10;
        uint8_t fine_11;
        uint8_t opaque_12[0x12];
    } SfSoundTone36;
    SfSoundTone36 *first, *tone;
    uint8_t *base;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return -1;
    base = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20);
    first = (SfSoundTone36 *)((uintptr_t)(sound * 36) + (uintptr_t)base);
    if (first->type_00 == 4 || first->type_00 == 5)
        return -1;
    if (first->type_00 == 14) {
        tone = &((SfSoundTone36 *)base)[sound + 1];
        which = -1;
    } else tone = first;
    if (which == -1)
        return tone->note_0f * 127 + tone->fine_11;
    return tone->note_0e * 127 + tone->fine_10;
}
