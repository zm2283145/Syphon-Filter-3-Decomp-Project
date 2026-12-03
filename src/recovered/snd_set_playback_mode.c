#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800FBBDC); names from the SF2 SYPHON.MAP. */

void snd_SetPlaybackMode(int32_t mode)
{
    extern int16_t gStereoOrMono;
    int32_t CdMix(uint8_t *volume);
    uint8_t volume[4];
    gStereoOrMono = mode;
    if (mode == 0) {
        volume[0] = 0x7f;
        volume[2] = 0x7f;
        volume[1] = 0;
        volume[3] = 0;
    } else {
        volume[0] = 0x40;
        volume[2] = 0x40;
        volume[1] = 0x40;
        volume[3] = 0x40;
    }
    CdMix(volume);
}
