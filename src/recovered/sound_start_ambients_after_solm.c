#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_wrappers.c, SF2 retail 0x8008EB2C); names from the SF2 SYPHON.MAP. */

void SoundStartAmbientsAfterSOLM(void)
{
    extern int32_t gLevelSOLMSounds[];
    extern void SysPlaySong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    extern void SysSoundPlayPeriodicSong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    int32_t count = gLevelSOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        if (((uint8_t *)gLevelSOLMSounds)[0x1C + i] == 0) {
            SysPlaySong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        }
    }
}
