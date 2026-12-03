#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FABF0); names from the SF2 SYPHON.MAP. */

int32_t snd_GetSoundVol(uint8_t *bank, int32_t sound, int32_t which)
{
    typedef struct SfSoundTone36 {
        uint32_t type_00;
        uint8_t opaque_04[0x0e];
        uint8_t volume_12;
        uint8_t volume_13;
        uint8_t opaque_14[0x10];
    } SfSoundTone36;
    SfSoundTone36 *first, *tone;
    uint8_t *base;

    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return -1;
    base = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20);
    first = (SfSoundTone36 *)((uintptr_t)(sound * 36) + (uintptr_t)base);
    if (first->type_00 == 14) {
        tone = &((SfSoundTone36 *)base)[sound + 1];
        which = -1;
    } else tone = first;
    if (which == -1)
        return tone->volume_13;
    return tone->volume_12;
}
