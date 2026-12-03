#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FA680); names from the SF2 SYPHON.MAP. */

int32_t snd_IsSoundALooper(uint8_t *bank, int32_t sound)
{
    uint8_t *tone;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return 0;
    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(uint32_t *)(tone + 4) == 0)
        return 0;
    switch (*(int32_t *)tone) {
    case 3:
    case 5:
        return 1;
    case 4:
        return *(int16_t *)(tone + 0x10) == 0;
    }
    return 0;
}
