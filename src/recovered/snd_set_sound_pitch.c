#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sound.c, SF2 retail 0x800FB730); names from the SF2 SYPHON.MAP. */

void snd_SetSoundPitch(uint32_t handle, uint32_t bank, int32_t pitch)
{
    void snd_SetSoundNoteFine(uint32_t handle, uint32_t bank, int32_t note, int32_t fine);
    if (handle) {
        if (pitch == -1)
            snd_SetSoundNoteFine(handle, bank, -1, -1);
        else
            snd_SetSoundNoteFine(handle, bank, pitch / 127, pitch % 127);
    }
}
