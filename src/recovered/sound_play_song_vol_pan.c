#include "sf3/recovered.h"

/* mSndBankList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress mSndBankList[];

void snd_PlaySoundVolPan(SfAddress bank, uint32_t sound, int16_t volume, int16_t pan);

void SysSoundPlaySongVolPan(uint32_t bank, uint32_t sound, int16_t volume, int16_t pan)
{
    if (volume >= 0) {
        snd_PlaySoundVolPan(mSndBankList[bank], sound, volume, pan);
    }
}
