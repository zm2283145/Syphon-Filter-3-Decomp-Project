#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_wrappers.c, SF2 retail 0x8008EBD8); names from the SF2 SYPHON.MAP. */

void SoundStopAmbientsBeforeEOLM(void)
{
    extern int32_t gLevelEOLMSounds[];
    extern void SysStopSong(uint32_t bank, int32_t song);
    int32_t count = gLevelEOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        SysStopSong(((uint8_t *)gLevelEOLMSounds)[0x14 + i], ((int16_t *)&gLevelEOLMSounds[1])[i]);
    }
}
