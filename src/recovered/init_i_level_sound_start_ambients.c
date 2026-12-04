/* SF3 retail BIN/INIT.OVL +0x5400. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla.c (MIT). */
#include "sf2/recovered.h"

void iLevelSoundStartAmbients(void)
{
    typedef struct {
        int32_t count;
        int16_t song[8];
        uint8_t channel[8];
        uint8_t periodic[8];
    } SfLevelInitSounds;
    extern SfLevelInitSounds mLevelInitSounds;
    extern void SysPlaySong(int32_t channel, int32_t song, int32_t a, int32_t b);
    extern void SysSoundPlayPeriodicSong(int32_t channel, int32_t song, int32_t a, int32_t b);
    int32_t count = mLevelInitSounds.count;
    int32_t i;
    for (i = 0; i < count; i++) {
        if (mLevelInitSounds.periodic[i] == 0) {
            SysPlaySong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        }
    }
}
