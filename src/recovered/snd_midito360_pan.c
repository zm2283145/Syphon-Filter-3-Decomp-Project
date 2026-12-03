#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FC0A8); names from the SF2 SYPHON.MAP. */

int16_t snd_MIDITo360Pan(uint8_t pan)
{
    if (pan < 64)
        return pan * 90 / 64 + 270;
    return (pan - 64) * 90 / 63;
}
